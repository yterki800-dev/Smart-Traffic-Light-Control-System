// ==========================================
//   Web part: WiFi + Web Server + API
//   Keep in the same folder as Smart_Traffic_Light.ino
//   (the page design itself is in web_page.h)
// ==========================================
#include <WiFi.h>
#include <WebServer.h>
#include "web_page.h"   // Web page (HTML, CSS, JavaScript)

// ==================== WiFi Settings ====================
const char *WIFI_SSID = "YOUR_WIFI_SSID";   // Must be 2.4GHz
const char *WIFI_PASS = "YOUR_WIFI_PASSWORD";

// ==================== API Names ====================
const char *const COLOR_NAME[3] = {"red", "yellow", "green"};
const char ROAD_LETTER[] = "lr";     // Time keys in the API
const char COLOR_LETTER[] = "ryg";

WebServer server(80);

// ==================== API Helpers ====================
// Time key e.g.: lgf (left green from), rrt (right red to)
String timeKey(uint8_t road, uint8_t c, bool to) {
  return String(ROAD_LETTER[road]) + COLOR_LETTER[c] + (to ? 't' : 'f');
}

void reply(int code, const char *msg) {
  server.send(code, "text/plain", msg);
}

bool readTime(const String &name, int &out) {
  if (!server.hasArg(name)) return false;
  out = server.arg(name).toInt();
  return out >= 0 && out <= 9;
}

// GET /api/state
String stateJson() {
  String j = "{\"mode\":\"";
  j += mode == WM_SYNC ? "sync" : "independent";
  j += "\"";

  for (uint8_t i = 0; i < 2; i++) {
    j += ",\"" + String(ROAD_NAME[i]) + "\":\"" + COLOR_NAME[roads[i].color] + "\"";
    j += ",\"" + String(ROAD_NAME[i]) + "Value\":" + String(roads[i].value);
    for (uint8_t c = 0; c < 3; c++) {
      j += ",\"" + timeKey(i, c, false) + "\":" + String(timing[i][c].from);
      j += ",\"" + timeKey(i, c, true)  + "\":" + String(timing[i][c].to);
    }
  }
  return j + "}";
}

// GET /api/signal?road=left|right&color=red|yellow|green
void handleSignal() {
  String r = server.arg("road"), c = server.arg("color");
  int road = r == "left" ? 0 : (r == "right" ? 1 : -1);
  int col  = c == "red" ? C_RED : (c == "yellow" ? C_YELLOW : (c == "green" ? C_GREEN : -1));

  if (road < 0 || col < 0) { reply(400, "Bad request"); return; }
  applyCommand(road, (Color)col);
  reply(200, "OK");
}

// GET /api/mode?m=sync|independent
void handleMode() {
  String m = server.arg("m");
  if (m != "sync" && m != "independent") { reply(400, "Bad mode"); return; }
  setMode(m == "sync" ? WM_SYNC : WM_INDEPENDENT);
  reply(200, "OK");
}

// GET /api/times?lgf=9&lgt=3&...  (12 values: 3 colors × from/to × 2 roads)
void handleTimes() {
  Range t[2][3];

  for (uint8_t i = 0; i < 2; i++)
    for (uint8_t c = 0; c < 3; c++) {
      if (!readTime(timeKey(i, c, false), t[i][c].from) ||
          !readTime(timeKey(i, c, true),  t[i][c].to)) {
        reply(400, "Bad time");
        return;
      }
      if (t[i][c].from < t[i][c].to) {          // "From" must be >= "To"
        reply(400, "From must be >= To");
        return;
      }
    }

  for (uint8_t i = 0; i < 2; i++)
    for (uint8_t c = 0; c < 3; c++)
      timing[i][c] = t[i][c];

  resetCycle();
  reply(200, "OK");
}

// ==================== WiFi Monitoring ====================
void checkWiFi() {
  static bool wasConnected = false;
  static uint32_t lastMsg = 0;
  bool connected = WiFi.status() == WL_CONNECTED;

  if (connected && !wasConnected) {
    Serial.printf("Open in browser: http://%s\n", WiFi.localIP().toString().c_str());
  } else if (!connected && millis() - lastMsg > 3000) {
    lastMsg = millis();
    Serial.printf("WiFi status: %d  SSID: %s\n", (int)WiFi.status(), WIFI_SSID);
  }
  wasConnected = connected;
}

// ==================== Web Setup & Loop ====================
void setupWeb() {
  // WiFi connection does not stop the signal
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  server.on("/",           [] { server.send(200, "text/html; charset=utf-8", INDEX_HTML); });
  server.on("/api/state",  [] { server.send(200, "application/json", stateJson()); });
  server.on("/api/signal", handleSignal);
  server.on("/api/mode",   handleMode);
  server.on("/api/times",  handleTimes);
  server.begin();

  Serial.println("Web server started");
}

void handleWeb() {
  server.handleClient();
  checkWiFi();
}

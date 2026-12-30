// ==========================================
//   Traffic Light - Web Page Control
//   Sync mode + Independent mode + Adjustable durations
//   This file: traffic light logic and buttons
//   Web code: web_server.ino   |   Web page: web_page.h
// ==========================================

// ==================== Settings ====================
const uint32_t STEP_MS     = 1000;   // Duration of one count step (ms)
const uint32_t DEBOUNCE_MS = 50;     // Button bounce removal (ms)

// ==================== Pins ====================
// Left/right 7-segment pins A..G (DP not used) - [0] left, [1] right
const uint8_t SEG_PINS[2][7] = {
  {38, 39, 41, 42, 2, 48, 47},
  {18,  8,  6,  7, 15, 17, 16},
};

// Lights - [0] left, [1] right - in order [red, yellow, green]
const uint8_t LIGHT_PINS[2][3] = {
  {21, 20, 19},
  {12, 13, 14},
};

// Buttons - [0] left (RX), [1] right
const uint8_t BTN_PINS[2] = {1, 4};

// ==================== Digit Patterns ====================
// bit0=A ... bit6=G (Common Anode: 0 = ON)
const uint8_t DIGITS[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

// ==================== Types ====================
// Color order matches first appearance in IND_SEQ (red=0, yellow=1, green=2)
enum Color : uint8_t { C_RED, C_YELLOW, C_GREEN };
enum Mode  : uint8_t { WM_SYNC, WM_INDEPENDENT };

struct Range     { int from, to; };          // Counter starts at "from" and goes down to "to"
struct Road      { Color color; int value, end; uint8_t step; };
struct SyncPhase { Color left, right, lead; uint8_t src; };
struct Button    { uint8_t pin; bool stable, last; uint32_t changedAt; };

// Independent mode sequence: red -> yellow -> green -> yellow
const Color IND_SEQ[4] = {C_RED, C_YELLOW, C_GREEN, C_YELLOW};
const uint8_t IND_LEN = 4;

// Sync mode phases: left road color, right road color, and the duration taken from either road
const SyncPhase SYNC_SEQ[4] = {
  {C_GREEN,  C_RED,    C_GREEN,  0},   // Left green, right red
  {C_YELLOW, C_YELLOW, C_YELLOW, 0},   // Yellow for both roads
  {C_RED,    C_GREEN,  C_GREEN,  1},   // Right green, left red
  {C_YELLOW, C_YELLOW, C_YELLOW, 1},   // Yellow for both roads
};

const char *const ROAD_NAME[2]  = {"left", "right"};

// ==================== State ====================
// Light durations [road][color] - editable from the website
Range timing[2][3] = {
  {{9, 0}, {2, 0}, {9, 3}},   // Left:  red, yellow, green
  {{9, 0}, {2, 0}, {9, 3}},   // Right
};

Road roads[2];
uint8_t syncStep = 0;
Mode mode = WM_SYNC;
uint32_t lastStep = 0;

Button buttons[2] = {{BTN_PINS[0]}, {BTN_PINS[1]}};

// ==================== Outputs ====================
void applyOutputs() {
  for (uint8_t i = 0; i < 2; i++) {
    const Road &r = roads[i];
    uint8_t pattern = DIGITS[r.value];
    for (uint8_t s = 0; s < 7; s++)
      digitalWrite(SEG_PINS[i][s], !((pattern >> s) & 1));   // LOW = ON
    for (uint8_t c = 0; c < 3; c++)
      digitalWrite(LIGHT_PINS[i][c], c == r.color);
  }
}

void commit() {                  // Apply change immediately and reset the 1-second timer
  lastStep = millis();
  applyOutputs();
}

// ==================== Signal Logic ====================
void setPhase(uint8_t i, Color c, Range rg) {
  roads[i].color = c;
  roads[i].value = rg.from;
  roads[i].end   = rg.to;
}

void setSyncStep(uint8_t s) {
  syncStep = s % 4;
  const SyncPhase &p = SYNC_SEQ[syncStep];
  setPhase(0, p.left,  timing[p.src][p.lead]);
  setPhase(1, p.right, timing[p.src][p.lead]);
}

void setIndStep(uint8_t i, uint8_t s) {
  roads[i].step = s % IND_LEN;
  Color c = IND_SEQ[roads[i].step];
  setPhase(i, c, timing[i][c]);
}

void tick() {
  if (mode == WM_SYNC) {
    // Both roads share the same counter
    if (roads[0].value > roads[0].end) {
      roads[0].value--;
      roads[1].value--;
    } else {
      setSyncStep(syncStep + 1);
    }
    return;
  }

  for (uint8_t i = 0; i < 2; i++) {
    if (roads[i].value > roads[i].end) roads[i].value--;
    else setIndStep(i, roads[i].step + 1);
  }
}

// ==================== Modes and Commands ====================
void setMode(Mode m) {
  mode = m;
  if (m == WM_SYNC) {
    setSyncStep(0);
  } else {
    // Each road continues from its current color without resetting the counter
    for (Road &r : roads) r.step = r.color;
  }
  commit();
}

void resetCycle() {
  if (mode == WM_SYNC) setSyncStep(0);
  else { setIndStep(0, 2); setIndStep(1, 0); }   // Left green, right red
  commit();
}

// road: 0 = left, 1 = right
void applyCommand(uint8_t road, Color c) {
  if (mode == WM_SYNC) {
    uint8_t s;
    if (c == C_GREEN)     s = (road == 0) ? 0 : 2;   // This one green, the other red
    else if (c == C_RED)  s = (road == 0) ? 2 : 0;   // The other one green
    else                  s = (road == 0) ? 1 : 3;   // Yellow for both roads
    setSyncStep(s);
  } else {
    setIndStep(road, c);                              // The other road is not affected
  }
  commit();
}

// Returns true only once at the moment of press after removing bounce
bool pressed(Button &b) {
  bool reading = digitalRead(b.pin);
  if (reading != b.last) { b.last = reading; b.changedAt = millis(); }
  if (reading != b.stable && millis() - b.changedAt >= DEBOUNCE_MS) {
    b.stable = reading;
    return reading;
  }
  return false;
}

// ==================== setup & loop ====================
void setup() {
  Serial.begin(115200);

  for (uint8_t i = 0; i < 2; i++) {
    for (uint8_t p : SEG_PINS[i])   pinMode(p, OUTPUT);
    for (uint8_t p : LIGHT_PINS[i]) pinMode(p, OUTPUT);
    pinMode(buttons[i].pin, INPUT_PULLDOWN);
  }

  setMode(WM_SYNC);   // Initial state
  setupWeb();         // WiFi + web server (web_server.ino)
}

void loop() {
  handleWeb();        // web_server.ino

  // Emergency buttons: act as green for the selected road
  for (uint8_t i = 0; i < 2; i++) {
    if (pressed(buttons[i])) {
      Serial.printf("Emergency: %s\n", ROAD_NAME[i]);
      applyCommand(i, C_GREEN);
    }
  }

  // Advance the count every second
  if (millis() - lastStep >= STEP_MS) {
    lastStep = millis();
    tick();
    applyOutputs();
    Serial.printf("Left: %d  Right: %d\n", roads[0].value, roads[1].value);
  }
}

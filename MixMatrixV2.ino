
// MIDI Mixer v4
// Zane Cochran
// 7 MAR 2024

// Rekordbox-Compatible MIXI

int curMode = 0;        // 0 - Track Select || 1 - Crossfader

void setup() {
  Serial.begin(115200);
  initEncoder();                    // Initialize Encoder
  initButtons();                    // Initialize Buttons
  initLED();                        // Initialize LEDs
  initKeyboard();                   // Initialize Keyboard
}

void loop() {
  checkKeyboard();
  showLED();
}

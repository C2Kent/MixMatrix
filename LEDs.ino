// LED Controls
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel strip(16, 4, NEO_GRB + NEO_KHZ800);

// UPDATE THIS FUNCTION WITH A CUSTOM ANIMATION
void animateLED(){
strip.clear();
  strip.show();

  // --- Phase 1: Travelling sweep (~5 seconds) ---
  // We'll do 3 full laps around the 16-pixel ring.
  // Each lap = 16 steps. Delay per step = 5000ms / (3 * 16) ≈ 104ms
  const int LAPS        = 3;
  const int STEP_DELAY  = 104; // ms  →  3 × 16 × 104 ≈ 4992 ms ≈ 5 s
  const int TAIL        = 3;   // how many pixels trail behind the head

  for (int lap = 0; lap < LAPS; lap++) {
    for (int i = 0; i < 16; i++) {
      strip.clear();

      for (int t = 0; t < TAIL; t++) {
        int pos = (i - t + 16) % 16;
        // Alternate red / white per tail segment
        if (t % 2 == 0) {
          // Bright red head, dimming with each tail step
          uint8_t brightness = 255 - (t * 60);
          strip.setPixelColor(pos, strip.Color(brightness, 0, 0));
        } else {
          // White tail
          uint8_t brightness = 200 - (t * 60);
          strip.setPixelColor(pos, strip.Color(brightness, brightness, brightness));
        }
      }

      strip.show();
      delay(STEP_DELAY);
    }
  }

  // --- Phase 2: Flash full board red → white → solid white ---
  // Quick red flash
  for (int i = 0; i < 16; i++) strip.setPixelColor(i, strip.Color(255, 0, 0));
  strip.show();
  delay(200);

  // Quick white flash
  for (int i = 0; i < 16; i++) strip.setPixelColor(i, strip.Color(255, 255, 255));
  strip.show();
  delay(200);

  // Settle: alternating red & white on the full ring
  for (int i = 0; i < 16; i++) {
    if (i % 2 == 0) {
      strip.setPixelColor(i, strip.Color(255, 0, 0));   // red
    } else {
      strip.setPixelColor(i, strip.Color(255, 255, 255)); // white
    }
  }
  strip.show();
}

// UPDATE THIS FUNCTION WITH CUSTOM COLORS FOR EACH MODE
void showLED(){
  if(curMode == 0){for (int i = 0; i < 16; i++){strip.setPixelColor(i, 255, 0, 0);}}
  if(curMode == 1){for (int i = 0; i < 16; i++){strip.setPixelColor(i, 255, 255, 255);}}
  strip.show();
}

void initLED(){
  strip.begin();
  strip.show();
  strip.setBrightness(100);
  animateLED();
}

uint32_t Wheel(byte WheelPos) {
  WheelPos = 255 - WheelPos;
  if(WheelPos < 85) {
    return strip.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if(WheelPos < 170) {
    WheelPos -= 85;
    return strip.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  }
  WheelPos -= 170;
  return strip.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}
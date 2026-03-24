// Encoder Functions
#include "AiEsp32RotaryEncoder.h"

#define ROTARY_ENCODER_A_PIN 32
#define ROTARY_ENCODER_B_PIN 21
#define ROTARY_ENCODER_BUTTON_PIN 25
#define ROTARY_ENCODER_STEPS 4

AiEsp32RotaryEncoder rotaryEncoder = AiEsp32RotaryEncoder(ROTARY_ENCODER_A_PIN, ROTARY_ENCODER_B_PIN, ROTARY_ENCODER_BUTTON_PIN, -1, ROTARY_ENCODER_STEPS);

void IRAM_ATTR readEncoderISR(){rotaryEncoder.readEncoder_ISR();}

void initEncoder(){
    rotaryEncoder.areEncoderPinsPulldownforEsp32=false;
    rotaryEncoder.begin();
    rotaryEncoder.setup(readEncoderISR);
    rotaryEncoder.setAcceleration(250);
}

int prevVal = 0;  // Store Previous Value
void checkEncoder(){
  if (rotaryEncoder.encoderChanged()){
    int dir = 0;
    int curVal = rotaryEncoder.readEncoder();
    if(curVal < prevVal){prevVal = curVal; dir = -1;}
    if(curVal > prevVal){prevVal = curVal; dir = 1;}
    switch(curMode){
      case 0: updateTrack(dir); break; // Track Select
      case 1: updateFader(dir); break; // Fader Select
    }
  }
}

void updateTrack(int dir){
  if(dir == -1){sendShortcut(1, 100);}
  if(dir == 1){sendShortcut(0, 100);}
}

void updateFader(int dir){
  if(dir == -1){sendShortcut(3, 100);}
  if(dir == 1){sendShortcut(2, 100);}
}
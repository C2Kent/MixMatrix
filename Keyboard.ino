// Keyboard Commands
#include <Bounce2.h>
#include <BleKeyboard.h>
BleKeyboard bleKeyboard("MMX", "DjRoyaltiess", 100);  // UPDATE THIS WITH YOUR OWN INFO

const uint8_t BUTTON_PINS[9] = {13, 14, 27, 33, 26, 18, 19, 22, 23};
Bounce * buttons = new Bounce[9];
int numButtons = 9;

void initButtons(){
  for (int i = 0; i < numButtons; i++){
    buttons[i].attach(BUTTON_PINS[i], INPUT_PULLUP);
    buttons[i].interval(25);
  }
}

void initKeyboard(){bleKeyboard.begin();}

void checkKeyboard(){
  if(bleKeyboard.isConnected()){    // Check for Keyboard Connection
    checkButtons();                 // Check Buttons for Updates
    checkEncoder();                 // Check Encoder for Updates
  }
}

void checkButtons() {
  for (int i = 0; i < numButtons; i++) {
    buttons[i].update();
    if (buttons[i].rose()) {
      switch (i) {
        case 0: sendShortcut(4, 100); break;  // A - LOAD DECK 1
        case 1: sendShortcut(5, 100); break;  // S - CUE DECK 1
        case 2: sendShortcut(6, 100); break;  // D - PLAY DECK 1
        case 3: sendShortcut(7, 100); break;  // J - LOAD DECK 2
        case 4: sendShortcut(8, 100); break;  // K - CUE DECK 2
        case 5: sendShortcut(9, 100); break;  // L - PLAY DECK 2
        case 6: sendShortcut(10, 100); break; // F - RELEASE DECK 1
        case 7:                               // (blank) - Toggle MIX/DECK Mode
          curMode = (curMode == 0) ? 1 : 0;
          break;
        case 8: sendShortcut(11, 100); break; // ; - RELEASE DECK 2
      }
    }
  }
}

void sendShortcut(int key, int d) {
  switch (key) {
    case 0:  bleKeyboard.press(KEY_UP_ARROW);   delay(d); bleKeyboard.release(KEY_UP_ARROW);   bleKeyboard.releaseAll(); Serial.println("Send: Scroll Up");      break;
    case 1:  bleKeyboard.press(KEY_DOWN_ARROW); delay(d); bleKeyboard.release(KEY_DOWN_ARROW); bleKeyboard.releaseAll(); Serial.println("Send: Scroll Down");    break;
    case 2:  bleKeyboard.press('g');            delay(d); bleKeyboard.release('g');            bleKeyboard.releaseAll(); Serial.println("Send: Fader L");        break;
    case 3:  bleKeyboard.press('h');            delay(d); bleKeyboard.release('h');            bleKeyboard.releaseAll(); Serial.println("Send: Fader R");        break;
    case 4:  bleKeyboard.press('a');            delay(d); bleKeyboard.release('a');            bleKeyboard.releaseAll(); Serial.println("Send: Load Deck 1");    break;
    case 5:  bleKeyboard.press('s');            delay(d); bleKeyboard.release('s');            bleKeyboard.releaseAll(); Serial.println("Send: Cue Deck 1");     break;
    case 6:  bleKeyboard.press('d');            delay(d); bleKeyboard.release('d');            bleKeyboard.releaseAll(); Serial.println("Send: Play Deck 1");    break;
    case 7:  bleKeyboard.press('j');            delay(d); bleKeyboard.release('j');            bleKeyboard.releaseAll(); Serial.println("Send: Load Deck 2");    break;
    case 8:  bleKeyboard.press('k');            delay(d); bleKeyboard.release('k');            bleKeyboard.releaseAll(); Serial.println("Send: Cue Deck 2");     break;
    case 9:  bleKeyboard.press('l');            delay(d); bleKeyboard.release('l');            bleKeyboard.releaseAll(); Serial.println("Send: Play Deck 2");    break;
    case 10: bleKeyboard.press('f');            delay(d); bleKeyboard.release('f');            bleKeyboard.releaseAll(); Serial.println("Send: Release Deck 1"); break;
    case 11: bleKeyboard.press(';');            delay(d); bleKeyboard.release(';');            bleKeyboard.releaseAll(); Serial.println("Send: Release Deck 2"); break;
  }
}



/*
 * use: https://lang-ship.com/tools/image2data/
 * 16Bit RGB565 Dump (big endian)
 * 
 * Export JPG with no optimization, and turn progressive off 
 */

// Modified from HID Keyboard Multiple Button Sketch for the M5 AtomS3  June 10, 2026 LeRoy Miller

//#if ARDUINO_USB_MODE
#warning This sketch should be used when USB is in OTG mode
//void setup(){}
//void loop(){}
//#else

 #define S3USBSerial USBSerial //????????

#include "camera.c"         
#include "fingerTouch.c"
#include "gMail.c"
#include "journal.c"
#include "noTouch.c"
#include "print.c"
#include "share.c"
#include "calc.c"

#include <M5Dial.h>        // Hardware-specific library
#include "USB.h"
#include "USBHIDKeyboard.h"
USBHIDKeyboard Keyboard;

char ctrlKey = KEY_LEFT_CTRL;
int rotate = 0;
//uint8_t actions[8] = {JOURNAL, CAMERA, FINGERTOUCH, GMAIL, NOTOUCH, PRINT, SHARE, CALC};
//uint32_t actions[8] = {KEY_F10, KEY_F11, KEY_F12, KEY_F13, KEY_F14, KEY_F15, KEY_F16, KEY_F17};
char actions[8] = {'J', 'C', 'F', 'M', 'N', 'P', 'S', 'L'};
long oldPosition = -999;
int prev_x = -1;
int prev_y = -1;

static m5::touch_state_t prev_state;

void rotateIcon(int s);

void setup() {

 auto cfg = M5.config();
 M5Dial.begin(cfg, true, false);
 M5Dial.Display.clear();
 M5Dial.Display.setTextColor(GREEN);
 M5Dial.Display.setTextDatum(middle_center);
 //M5Dial.Display.setTextFont(&fonts::Orbitron_Light_32);
 M5Dial.Display.setTextSize(2);
 rotateIcon(rotate);
 Keyboard.begin();
 USB.begin();
}

void loop() {
 
M5.update();
  auto t = M5Dial.Touch.getDetail();
    if (prev_state != t.state) {
        prev_state                                  = t.state;
        static constexpr const char* tstate_name[16] = {
            "none", "touch", "touch_end", "touch_begin",
            "___",  "hold",  "hold_end",  "hold_begin",
            "___",  "flick", "flick_end", "flick_begin",
            "___",  "drag",  "drag_end",  "drag_begin"};
        M5_LOGI("%s", tstate_name[t.state]); 
   if (tstate_name[t.state] != "none") {
  //if (M5.Btn.lastChange() > 2000 && M5.Btn.wasReleased() /*M5.Btn.wasReleased()*/) { 
    Keyboard.press(ctrlKey);
    Keyboard.press(actions[rotate-1]);
    delay(100);
    Keyboard.releaseAll();} //do button push
  }  

M5Dial.update();  
long newPosition = M5Dial.Encoder.read();

if (newPosition > oldPosition + 2) {
 //if (M5.Btn.pressedFor(1000) && M5.Btn.wasReleased() == false) {
    rotate++;
    if (rotate > 8) {rotate = 1;}
    rotateIcon(rotate);
    delay(500);
    oldPosition = newPosition;
    M5Dial.update();
    goto bailout;
  }  else if (newPosition < oldPosition -2) {
    rotate--;
    if (rotate< 1) {rotate = 8;}
    rotateIcon(rotate);
    delay(500);
    oldPosition = newPosition;
    M5Dial.update();
    goto bailout;
  } 
  


  bailout:
    delay(10);
    M5Dial.update();
}

void rotateIcon(int s) {
int16_t x = 96/2; //M5Dial.Display.width()/2;
int16_t y = 96/2; //M5Dial.Display.height()/2;

  switch (s) {
    case 1:
    M5Dial.Display.drawBitmap(x, y, journalWidth, journalHeight, journal);
  break;
    case 2:
    M5Dial.Display.drawBitmap(x, y, cameraWidth, cameraHeight, camera);
  break;
    case 3:
  M5Dial.Display.drawBitmap(x, y, fingerTouchWidth, fingerTouchHeight, fingerTouch);
  break;
    case 4:
  M5Dial.Display.drawBitmap(x, y, gMailWidth, gMailHeight, gMail);
  break;
    case 5:
  M5Dial.Display.drawBitmap(x, y, noTouchWidth, noTouchHeight, noTouch);
  break;
    case 6:
  M5Dial.Display.drawBitmap(x, y, printerWidth, printerHeight, printer);
  break;
    case 7:
  M5Dial.Display.drawBitmap(x, y, shareWidth, shareHeight, share);
  break;
    case 8:
  M5Dial.Display.drawBitmap(x, y, calcWidth, calcHeight, calc);
  break;
    default:
    M5Dial.Display.drawBitmap(x, y, journalWidth, journalHeight, journal);
  break;
 }
}

//#endif /* ARDUINO_USB_MODE */

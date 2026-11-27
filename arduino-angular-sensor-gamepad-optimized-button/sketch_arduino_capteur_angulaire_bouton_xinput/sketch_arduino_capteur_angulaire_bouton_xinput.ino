/*
  Angular sensor + XInput (Gamepad)
  Language: Wiring/Arduino
  Board: Leonardo
  Author : Lou Aimé
*/

#include <XInput.h>

float clamp01(float v) {
  if (v < 0.0f) return 0.0f;
  if (v > 1.0f) return 1.0f;
  return v;
}

int clamp(int v, int mini, int maxi) {
  if (v < mini) return mini;
  if (v > maxi) return maxi;
  return v;
}

int16_t remap01ToInt16(float x) {
  x = clamp01(x);
  int32_t v = (int32_t)(x * 65535.0f - 32768.0f);
  v = clamp(v, -32768, 32767);
  return (int16_t)v;
}

float normalizeADC(int raw, int inMin, int inMax) {
  float t = (float)(raw - inMin) / (float)(inMax - inMin);
  t = clamp01(t);
  return t;
}

int deviceValueMin = 102; /* 99 */
int deviceValueMax = 920;

int readADC12bit(int pin) {
  int deg360 = deviceValueMax - deviceValueMin;
  int deg180 = deg360 / 2;

  int analogValue;

  uint32_t sum = 0;

  for (int i = 0; i < 16; i++) {
    
    analogValue = analogRead(pin);
    if (analogValue < 800) {
      analogValue = analogValue + deg360;
    }
  
    analogValue -= deg180;

    sum += analogValue;
  }

  return sum >> 2; // 0–4095
}

int buttonPin = 7;
int buttonValue;
int gamepadButtonId = BUTTON_Y;

void setup() {
  XInput.setAutoSend(false);
  XInput.begin();

  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {

  /* without oversampling
  int raw = analogRead(A1);
  float t = normalizeADC(raw, deviceValueMin, deviceValueMax);
  //*/

  // Angular sensor :

  //* with oversampling
  int raw = readADC12bit(A1);

  float t = normalizeADC(raw, deviceValueMin * 4, deviceValueMax * 4); // 10bit to 12bit -> *4
  //*/


  XInput.setJoystick(JOY_RIGHT, remap01ToInt16(t), 0);

  // Button :
  buttonValue = digitalRead(buttonPin); // Integer
  if (buttonValue == LOW) {
    XInput.press(gamepadButtonId);
  } else {
    XInput.release(gamepadButtonId);
  }

  XInput.send();
}
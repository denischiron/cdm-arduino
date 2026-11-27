/*
  Sensopad capacitive analog input as gamepadButton
  Language: Wiring/Arduino
  Board: Leonardo
*/

#include <XInput.h>
#include "Sensor.h"

Sensor sensor1(5, BUTTON_Y);
Sensor sensor2(6, BUTTON_B);
Sensor sensor3(7, BUTTON_A);

/*
Sensor sensor4(2, BUTTON_X);
Sensor sensor5(3, DPAD_UP);
Sensor sensor6(4, DPAD_RIGHT);
*/

void setup() {
  XInput.begin();
}


void loop() {
  
  sensor1.update();  
  sensor2.update();
  sensor3.update();

  /*
  sensor4.update();
  sensor5.update();
  sensor6.update();
  */

  delay(100);
          
}

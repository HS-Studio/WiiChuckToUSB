#include "main.h"

Accessory accessory;

Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID,JOYSTICK_TYPE_GAMEPAD,
  11, 1,                 // Button Count, Hat Switch Count
  true, true, false,     // X and Y, but no Z Axis
  true, true, false,     // Rx, Ry, but no Rz
  true, true,            // rudder and throttle
  false, false, false);  // No accelerator, brake, or steering

void setup() {
  Serial.begin(115200);
  accessory.begin();

  Joystick.begin();
  Joystick.setXAxisRange(0, 64);
  Joystick.setYAxisRange(64, 0);
  Joystick.setRxAxisRange(0, 32);
  Joystick.setRyAxisRange(32, 0);
  Joystick.setRudderRange(0, 32);
  Joystick.setThrottleRange(0, 32);

  if (accessory.type == UnknownChuck) {
  /* If the device isn't auto-detected, set the type explicatly */
	accessory.type = WIICLASSIC;
	}
}

void loop() {
	accessory.readData();    // Read inputs and update maps

  // AXIS
  Joystick.setXAxis(accessory.getJoyXLeft());
  Joystick.setYAxis(accessory.getJoyYLeft());
  Joystick.setRxAxis(accessory.getJoyXRight());
  Joystick.setRyAxis(accessory.getJoyYRight());

  if (analogLR) {
    Joystick.setRudder(accessory.getTriggerLeft());
    Joystick.setThrottle(accessory.getTriggerRight());
  }

  if (accessory.getButtonZLeft() && accessory.getButtonZRight() && accessory.getButtonPlus()) {analogLR = !analogLR; delay(250);}  //Toggle Analog LR
  if (accessory.getButtonZLeft() && accessory.getButtonZRight() && accessory.getButtonMinus()) {digitalLR = !digitalLR; delay(250);}  //Toggle Digital LR

  // DPAD
  up    = accessory.getPadUp();
  right = accessory.getPadRight();
  down  = accessory.getPadDown();
  left  = accessory.getPadLeft();

  if (up && right)         dpad = 45;
  else if (down && right)  dpad = 135;
  else if (down && left)   dpad = 225;
  else if (up && left)     dpad = 315;
  else if (up)             dpad = 0;
  else if (right)          dpad = 90;
  else if (down)           dpad = 180;
  else if (left)           dpad = 270;
  else                     dpad = -1;

  Joystick.setHatSwitch(0, dpad);

  // BUTTONS
  Joystick.setButton(0, accessory.getButtonB());
  Joystick.setButton(1, accessory.getButtonA());
  Joystick.setButton(2, accessory.getButtonY());
  Joystick.setButton(3, accessory.getButtonX());

  if (digitalLR) {
    Joystick.setButton(4, accessory.getTriggerLeft() >= 25 ? 1 : 0);
    Joystick.setButton(5, accessory.getTriggerRight() >= 25 ? 1 : 0);
  }

  Joystick.setButton(6, accessory.getButtonMinus());
  Joystick.setButton(7, accessory.getButtonPlus());

  Joystick.setButton(8, accessory.getButtonZLeft());
  Joystick.setButton(9, accessory.getButtonZRight());
  
  Joystick.setButton(10, accessory.getButtonHome());
  
  //accessory.printInputs();

  //Serial.println(dpad);

  /*
  debug_str = "-------------------------------------------\n";

	for (int i = 0; i < WII_VALUES_ARRAY_SIZE; i++) {
		debug_str += 
				"Controller Val " + String(i) + " = "
						+ String((uint8_t) accessory.values[i]) + "\n";
	}
  
  Serial.println(debug_str);
  */
}

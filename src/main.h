#include <Arduino.h>
#include <WiiChuck.h>
#include <Joystick.h>

String debug_str;

int dpad = -1;

bool up;
bool right;
bool down;
bool left;

bool analogLR = false;
bool digitalLR = true;
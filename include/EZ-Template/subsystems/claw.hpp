#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

extern Drive chassis;

// Your motors, sensors, etc. should go here.  Below are examples
inline pros::Motor claw_arm(1);
// inline pros::adi::DigitalIn limit_switch('A');

void move_claw_arm(int speed);
void claw_opcontrol();
#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

extern Drive chassis;

// TODO: Fix ports
inline pros::MotorGroup mg({1,-2});

class Lever {
    public:
        Lever();
        void move_to_position(int pos);
        void opcontrol();

    private:
        int current_pos;
        void increment_pos();
        void decrement_pos();
        void move_absolute(double pos);
};
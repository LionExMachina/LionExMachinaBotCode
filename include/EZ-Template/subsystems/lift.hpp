#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

extern Drive chassis;

// TODO: Fix ports
inline pros::MotorGroup mg({1,-2});

class Lift {
    public:
        Lift();
        void move(int32_t power);
        void move_absolute(double pos);
        void move_to_bottom();
        void move_to_intake();
        void opcontrol();

    private:
        bool is_moving;
        int error;
        double target_pos;
};
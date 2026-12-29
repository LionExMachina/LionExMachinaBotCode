#include "main.h"

class Lever {
    public:
        Lever() {
            mg.set_brake_mode_all(MOTOR_BRAKE_HOLD);
        }

        // TODO: Maybe make the lever position customizable with move()? Do we need to? Probably not.

        // TODO: Maybe make pos into an enum?
        void move_to_position(int pos) {
            switch(pos) {
                case 0: // bottom
                    move_absolute(0);
                case 1: // intake height?
                    move_absolute(20);
                case 2: // top
                    move_absolute(40);
            }
        }

        void opcontrol() {
            if (master.get_digital_new_press(DIGITAL_UP)) {
                increment_pos();
            } else if (master.get_digital_new_press(DIGITAL_DOWN)) {
                decrement_pos(); 
            }
        }

    private:
        int current_pos = 0;
        void increment_pos() {
            if (current_pos < 2) {
                current_pos++;
            }
            move_to_position(current_pos);
        }
        void decrement_pos() {
            if (current_pos > 0) {
                current_pos--;
            }
            move_to_position(current_pos);
        }
        void move_absolute(double pos) {
            // lowballing the velocity at first so we don't break the claw
            mg.move_absolute(pos, 30); // pretty sure this can't be >127 bc it's a 32-bit integer (max 127, min -127)
        }
};
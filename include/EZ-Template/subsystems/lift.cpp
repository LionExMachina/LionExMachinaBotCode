#include "main.h"

class Lift {
    public:
        Lift() {
            mg.set_brake_mode_all(MOTOR_BRAKE_HOLD);
        }

        void move(int32_t power) {
            mg.move(power);
        }

        void move_absolute(double pos) {
            is_moving = true;
            target_pos = pos;
            mg.move_absolute(pos, 127); // pretty sure this can't be >127 bc it's a 32-bit integer (max 127, min -127)
        }

        void move_to_bottom() {
            move_absolute(0);
        }

        void move_to_intake() {
            move_absolute(180);
        }

        void opcontrol() {
            if (target_pos-5 < mg.get_position() && mg.get_position() < target_pos+5) {
                is_moving = false;
            }

            if (master.get_digital_new_press(DIGITAL_B)) {
                move_to_bottom();
            } else if (master.get_digital_new_press(DIGITAL_A)) {
                move_to_intake(); 
            
            // if we specify an up/down command, cancel the absolute movement
            // TODO: Check whether the above works on its own, or if we need to manually cancel it
            } else if (master.get_digital(DIGITAL_R1)) { // up
                is_moving = false;
                move(127);
            } else if (master.get_digital(DIGITAL_R2)) { // down
                is_moving = false;
                move(-127);
            } else if (!is_moving) { // still
                move(0);
            }
        }
    
    private:
        bool is_moving = false;
        int error = 5;
        double target_pos = -1;
};

void autonomous() {                                                                    
  pros::MotorGroup mg ({1,3});                                                         
  mg.move_absolute(100, 100); // Moves 100 units forward                               
  while (!((mg.get_position() < 105) && (mg.get_position() > 95))) {                   
    // Continue running this loop as long as the mg is not within +-5 units of its goal
    pros::delay(2);                                                                    
  }                                                                                    
  mg.move_absolute(100, 100); // This does not cause a movement                        
  while (!((mg.get_position() < 105) && (mg.get_position() > 95))) {                   
    pros::delay(2);                                                                    
  }                                                                                    
  mg.tare_position();                                                                  
  mg.move_absolute(100, 100); // Moves 100 units forward                               
  while (!((mg.get_position() < 105) && (mg.get_position() > 95))) {                   
    pros::delay(2);                                                                    
  }                                                                                    
}                                                                                      
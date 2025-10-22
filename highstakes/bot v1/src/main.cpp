#include "main.h"
/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

#define INTAKE_FRONT_PORT 15

// start extended, 
pros::adi::Pneumatics grab_piston('a', true);
pros::adi::Pneumatics intake_piston('b', false);

// Chassis constructor
ez::Drive chassis(
    // These are your drive motors, the first motor is used for sensing!
    {-16, -17, -18},     // Left Chassis Ports (negative port will reverse it!)
    {13, 14, 15},  // Right Chassis Ports (negative port will reverse it!)

    19,      // IMU Port
    2.75,  // Wheel Diameter (Remember, 4" wheels without screw holes are actually 4.125!)
    360);   // Wheel RPM


pros::MotorGroup left_mtrs({-2,4,6});
pros::MotorGroup right_mtrs({-1,-3,-5});

// pros::DigitalOu1

// define custom object for bot during op control
// Bot op_bot(
//     // Left motor ports
//     {-11, -12, -13},
//     // Right motor ports
//     {18, 19, 20}
// );

// pros::MotorGroup intake({-11, -15});
pros::Motor intake(-11);
pros::Motor conveyor(-20);
/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {


//   pros::delay(500);  // Stop the user from doing anything while legacy ports configure

  // Configure your chassis controls
//   chassis.opcontrol_curve_buttons_toggle(true);  // Enables modifying the controller curve with buttons on the joysticks
  chassis.opcontrol_drive_activebrake_set(0);    // Sets the active brake kP. We recommend ~2.  0 will disable.
//   chassis.opcontrol_curve_default_set(0, 0);     // Defaults for curve. If using tank, only the first parameter is used. (Comment this line out if you have an SD card!)

  // Set the drive to your own constants from autons.cpp!
  default_constants();

  // These are already defaulted to these buttons, but you can change the left/right curve buttons here!
  // chassis.opcontrol_curve_buttons_left_set(pros::E_CONTROLLER_DIGITAL_LEFT, pros::E_CONTROLLER_DIGITAL_RIGHT);  // If using tank, only the left side is used.
  // chassis.opcontrol_curve_buttons_right_set(pros::E_CONTROLLER_DIGITAL_Y, pros::E_CONTROLLER_DIGITAL_A);

  // Autonomous Selector using LLEMU
    ez::as::auton_selector.autons_add({
        Auton("Off line\n\nDon't block AWP", move_off_line),
        Auton("Skills auton\n\n10 points, 2 mogos", grab_mogo),
  });

  // Initialize chassis and auton selector
  chassis.initialize();
  ez::as::initialize();

  master.rumble(".");
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {   
  // . . .
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
  // . . .
}

/**
    * Runs the user autonomous code. This function will be started in its own task
    * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
    chassis.pid_targets_reset();                    // Resets PID targets to 0
    chassis.drive_imu_reset();                  // Reset gyro position to 0
    chassis.drive_sensor_reset();               // Reset drive sensors to 0
    chassis.drive_brake_set(MOTOR_BRAKE_HOLD);  // Set motors to hold.  This helps autonomous consistency

    ez::as::auton_selector.selected_auton_call();  // Calls selected auton from autonomous selector
}

// state disabled
bool intake_state = false;
// pros already has master defined as controller
void opcontrol() {
    
  // This is preference to what you like to drive on
  pros::motor_brake_mode_e_t driver_preference_brake = MOTOR_BRAKE_COAST;

//   chassis.drive_brake_set(driver_preference_brake);
    // default fwd drive
    bool reverse_state = false;
// printf("entered opcontrol\n");
    intake_piston.toggle();
  while (true) {
    // PID Tuner
    // After you find values that you're happy with, you'll have to set them in auton.cpp
    // if (!pros::competition::is_connected()) {
    //   // Enable / Disable PID Tuner
    //   //  When enabled:
    //   //  * use A and Y to increment / decrement the constants
    //   //  * use the arrow keys to navigate the constants
    //   if (master.get_digital_new_press(DIGITAL_X)){
    //     chassis.pid_tuner_toggle();
    //     }

    //   // Trigger the selected autonomous routine
    //   if (master.get_digital(DIGITAL_B) && master.get_digital(DIGITAL_DOWN)) {
    //     autonomous();
    //     chassis.drive_brake_set(driver_preference_brake);
    //   }  

    //   chassis.pid_tuner_iterate();  // Allow PID Tuner to iterate
    // }

    chassis.opcontrol_arcade_standard(ez::e_type::SPLIT);


    // drive

    // float power = master.get_analog(ANALOG_LEFT_Y);
    // // float power = master.get_analog(ANALOG_RIGHT_Y);
    // // float turn = master.get_analog(ANALOG_RIGHT_X);
    // left_mtrs.move_velocity(power);
    // right_mtrs.move_velocity(power);


    // if (reverse_state) {
    //     power = -power;
    // }

    // power = power * 600/127;
    // turn = turn * 600/127;
    
    // // calculate the power that should be given to the left and right motors using the turn and power from the controller
    // float final_left_velo = turn + power;
    // float final_right_velo = power - turn;

    // printf("left %f", final_left_velo);
    // printf("right %f", final_right_velo);

    // left_mtrs.move_velocity(final_left_velo);
    // left_mtrs.move_velocity(final_right_velo);






    if (master.get_digital_new_press(DIGITAL_A)){
        // op_bot.toggleReverse();
        reverse_state = !reverse_state;
    }

    if (master.get_digital_new_press(DIGITAL_L1)) {
        grab_piston.toggle();
    }

    if (master.get_digital_new_press(DIGITAL_R1)) {
        // if (intake_state == true) {
        //     intake_state = false;
        //     intake.move_velocity(0);
        // }
        // intake.move_velocity(200);
        // intake_state = true;


        // cool trick for intake
        // the intake_state is a boolean (a 1 or a zero)

        // we invert the state here, running -> stopped, or stopped -> running
        intake_state = !intake_state;

        // we can multiply 200 (the speed of the intake) by the boolean, intake_state
        // if the intake should not be running, intake_state is 0, and 200*0 = 0 (moving at 0 rpm)
        // if the intake should be running, intake_state is 1, and 200*1 = 200 (moving at 200 rpm) 
        intake.move_velocity(-200 * intake_state);
        conveyor.move_velocity(600 * intake_state);
    }
    if (master.get_digital_new_press(DIGITAL_R2)) {
        intake.move_velocity(200);
        conveyor.move_velocity(-600);
    }
    if (master.get_digital_new_press(DIGITAL_L2)) {
        intake_piston.toggle();
    }
    // if (master.get_digital_new_press)

    // if (master.get_digital_new_press(DIGITAL_B)) {
    //     // chassis.pid_drive_set(24_in, 200);
    //     // chassis.pid_wait();
    //     ez::as::auton_selector.selected_auton_call();
    // }
    
    pros::delay(ez::util::DELAY_TIME);  // This is used for timer calculations!  Keep this ez::util::DELAY_TIME
  }
}

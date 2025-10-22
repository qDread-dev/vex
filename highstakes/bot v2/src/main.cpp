#include "main.h"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

ez::Drive chassis(
    // These are your drive motors, the first motor is used for sensing!
    {-1, 2, -3},     // Left Chassis Ports (negative port will reverse it!)
    {5, -6, 7},  // Right Chassis Ports (negative port will reverse it!)

    4,      // IMU Port
    3.25,  // Wheel Diameter (Remember, 4" wheels without screw holes are actually 4.125!)
    360);   // Wheel RPM = cartridge * (motor gear / wheel gear)


/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
  // Print our branding over your terminal :D
  ez::ez_template_print();

  pros::delay(500);  // Stop the user from doing anything while legacy ports configure

  // Look at your horizontal tracking wheel and decide if it's in front of the midline of your robot or behind it
  //  - change `back` to `front` if the tracking wheel is in front of the midline
  //  - ignore this if you aren't using a horizontal tracker
  // chassis.odom_tracker_back_set(&horiz_tracker);
  // Look at your vertical tracking wheel and decide if it's to the left or right of the center of the robot
  //  - change `left` to `right` if the tracking wheel is to the right of the centerline
  //  - ignore this if you aren't using a vertical tracker
  // chassis.odom_tracker_left_set(&vert_tracker);

  // Configure your chassis controls

  // Set the drive to your own constants from autons.cpp!

  // These are already defaulted to these buttons, but you can change the left/right curve buttons here!
  // chassis.opcontrol_curve_buttons_left_set(pros::E_CONTROLLER_DIGITAL_LEFT, pros::E_CONTROLLER_DIGITAL_RIGHT);  // If using tank, only the left side is used.
  // chassis.opcontrol_curve_buttons_right_set(pros::E_CONTROLLER_DIGITAL_Y, pros::E_CONTROLLER_DIGITAL_A);

  // Autonomous Selector using LLEMU
  ez::as::auton_selector.autons_add({
    
  });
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
void autonomous() {


  ez::as::auton_selector.selected_auton_call();  // Calls selected auton from autonomous selector
}


pros::Controller controller(CONTROLLER_MASTER);


pros::MotorGroup left_mtr_group({-1, 2, -3});
pros::MotorGroup right_mtr_group({5, -6, 7});

pros::MotorGroup intake({9, 10}); 

pros::adi::Pneumatics mogo_clamp('A', true);


// bool reversed = false;

struct BotInfo{
    bool drive_reversed;
    bool intake_reversed;
    bool intake_enabled;
};

void opcontrol() {
  // This is preference to what you like to drive on
//   chassis.drive_brake_set(MOTOR_BRAKE_COAST);

    BotInfo bot_state = {
        .drive_reversed = false,
        .intake_reversed = false,
        .intake_enabled = false,
    };

  while (true) {
    // Gives you some extras to make EZ-Template ezier
    // ez_template_extras();

    // chassis.opcontrol_arcade_standard(ez::SPLIT);   // Standard split arcade
    
    
    // drive code

    float left_velo = controller.get_analog(ANALOG_LEFT_Y);
    float right_velo = controller.get_analog(ANALOG_RIGHT_X);

    if (bot_state.drive_reversed) {
        right_velo = -right_velo;
    }
    // needed later, makes it more readable
    float final_left_velo = left_velo;
    float final_right_velo = right_velo;
    
    // Convert from -127 to 127 to -200 to 200
    left_velo *= 200/127;
    right_velo *= 200/127;
    final_left_velo = left_velo + right_velo;
    final_right_velo = left_velo - right_velo;
    left_mtr_group.move_velocity(final_left_velo);
    right_mtr_group.move_velocity(final_right_velo);

    // intake controll logic
    if (bot_state.intake_enabled) {

        if (!bot_state.intake_reversed) {
            intake.move_velocity(200);
        } else {
            intake.move_velocity(-200);
        }

    } else {
        intake.move_velocity(0);
    }

    // buttons

    // clamp
    if (controller.get_digital_new_press(DIGITAL_L1)) {
        mogo_clamp.toggle();
    }

    // reverse drive
    if (controller.get_digital_new_press(DIGITAL_L2)) {
        bot_state.drive_reversed = !bot_state.drive_reversed;

    }


    // intake toggle
    if (controller.get_digital_new_press(DIGITAL_R1)) {

        bot_state.intake_enabled = !bot_state.intake_enabled;
        
        // if we were disabling intake
        if (!bot_state.intake_enabled) {
            bot_state.intake_reversed = false;
        }

    }
    // reverse intake
    if (controller.get_digital_new_press(DIGITAL_R2)) {

    }


	pros::delay(20);


    // pros::delay(ez::util::DELAY_TIME);  // This is used for timer calculations!  Keep this ez::util::DELAY_TIME
  }
}

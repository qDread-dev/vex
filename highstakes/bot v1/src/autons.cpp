#include "main.h"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

// These are out of 127
const int DRIVE_SPEED = 127;
const int TURN_SPEED = 90;
const int SWING_SPEED = 90;

pros::adi::Pneumatics mogo_grab('a', true);
pros::adi::Pneumatics drop_intake('b', false);
pros::Motor conveyor_a(-20);
///
// Constants
///
void default_constants() {
    chassis.pid_heading_constants_set(11, 0, 20);
    chassis.pid_drive_constants_set(20, 0, 100);
    chassis.pid_turn_constants_set(3, 0.05, 20, 15);
    chassis.pid_swing_constants_set(6, 0, 65);
    
    chassis.pid_turn_exit_condition_set(80_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
    chassis.pid_swing_exit_condition_set(80_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
    chassis.pid_drive_exit_condition_set(80_ms, 1_in, 250_ms, 3_in, 500_ms, 500_ms);
    
    chassis.pid_turn_chain_constant_set(3_deg);
    chassis.pid_swing_chain_constant_set(5_deg);
    chassis.pid_drive_chain_constant_set(3_in);
    
    chassis.slew_drive_constants_set(7_in, 80);
}

void move_off_line() {
    
    drop_intake.toggle();
    chassis.pid_drive_set(-34_in, DRIVE_SPEED);
    chassis.pid_wait();
    conveyor_a.move_velocity(600);
    pros::delay(750);
    
}

void grab_mogo() {

    chassis.pid_drive_set(-8_in, DRIVE_SPEED);
    chassis.pid_wait();
    mogo_grab.toggle();
    pros::delay(100);
    conveyor_a.move_velocity(600);
    pros::delay(750);
    conveyor_a.move_velocity(0);

    // wait for it to actually grab
    pros::delay(250);

    chassis.pid_turn_set(105_deg, TURN_SPEED);
    chassis.pid_wait();
    

    chassis.pid_drive_set(-36_in, DRIVE_SPEED, true);
    chassis.pid_wait();
    mogo_grab.toggle();

    chassis.pid_drive_set(48_in, DRIVE_SPEED, true);
    chassis.pid_wait();
    chassis.pid_turn_set(270_deg, TURN_SPEED);

    chassis.pid_wait();

    chassis.pid_drive_set(-24_in, DRIVE_SPEED);
    chassis.pid_wait();
    mogo_grab.toggle();

    chassis.pid_turn_set(250_deg, TURN_SPEED);
    chassis.pid_wait();

    chassis.pid_drive_set(-60_in, DRIVE_SPEED, true);
    chassis.pid_wait();

    mogo_grab.toggle();
    chassis.pid_drive_set(20_in, DRIVE_SPEED); 
    chassis.pid_wait();


    // chassis.pid_drive_set(-12_in, DRIVE_SPEED);
    // chassis.pid_wait();
    // printf("did two\n");
}



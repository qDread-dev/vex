// readable 
// negative = reversed
//cant read temp
#define CATA_PORT_LEFT -11
#define CATA_PORT_RIGHT 20
#define DRIVE_PORT_LEFT_FRONT 1
#define DRIVE_PORT_LEFT_BACK 12
#define DRIVE_PORT_RIGHT_FRONT 10
// cant read temp
#define DRIVE_PORT_RIGHT_BACK 19
#define IMU_PORT 8
#define WING_PORT_LEFT 'C'
#define WING_PORT_RIGHT 'D'
#define PISTON_PORT_RIGHT 'H'
// sizes in inches
#define OMNI_WHEEL_SIZE 3.25
#define OMNI_WHEEL_CIRCUMFERENCE 10.21

#include "main.h"
#include <string>
#include <numeric>

/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
*/



pros::Controller master(pros::E_CONTROLLER_MASTER);
// green gearset
pros::Motor left_mtr_front(DRIVE_PORT_LEFT_FRONT);
pros::Motor left_mtr_back(DRIVE_PORT_LEFT_BACK);
pros::Motor right_mtr_front(DRIVE_PORT_RIGHT_FRONT);
pros::Motor right_mtr_back(DRIVE_PORT_RIGHT_BACK);
// groups the drive motors together
// green gearset
pros::Motor_Group left_mtr_group({left_mtr_front, left_mtr_back});
// green gearset
pros::Motor_Group right_mtr_group({right_mtr_front, right_mtr_back});
// red gearset
pros::Motor cata_mtr_right = pros::Motor(CATA_PORT_RIGHT);
pros::Motor cata_mtr_left = pros::Motor(CATA_PORT_LEFT);
pros::ADIDigitalIn cata_limit_switch(1);
pros::Motor_Group cata_mtr_group({cata_mtr_right, cata_mtr_left});
pros::ADIDigitalOut piston_left('C');
pros::ADIDigitalOut piston_right('D');
pros::ADIDigitalOut piston_rear('H');
pros::IMU imu(IMU_PORT);
pros::Motor_Group all_mtr_group ({left_mtr_front, left_mtr_back, right_mtr_back, right_mtr_front, cata_mtr_right, cata_mtr_left});

static bool tempAlerted = false;
void check_motor_temp(){
	// groups the drive motors together
	std::vector<int32_t> over_temp = all_mtr_group.are_over_temp();
	std::vector<double> motor_temps = all_mtr_group.get_temperatures();
	bool isOverTemp = false;
	double average_temp = 0.00;
	int excludedMtrs = 0;
	// check for over temp
	for (int i = 0; i < all_mtr_group.size(); i++) {
		double temp = all_mtr_group[i].get_temperature();
		if (temp != PROS_ERR_F) {
			average_temp += temp;
			
		} else {
			pros::lcd::set_text(1, std::to_string(all_mtr_group[i].get_port()));
			excludedMtrs++;
		}
	}
	for (int i = 0; i < over_temp.size(); i++){
		if (over_temp[i] == 1){
			pros::lcd::set_background_color(255,0,0);
			pros::lcd::clear();
			pros::lcd::set_text(3, "Motor(s) are over temp, preformance will be affected");
			isOverTemp = true;
		}
	}
	average_temp = average_temp / (all_mtr_group.size() - excludedMtrs);
	if (isOverTemp) {
		master.print(0,0, "M - TW (M%i E%i)", all_mtr_group.size() - excludedMtrs, excludedMtrs);
		master.print(1,0, "Avg T: %d", average_temp);
		if (!tempAlerted) {
			master.rumble(".-.");
			tempAlerted = true;
		}
	}
	pros::lcd::set_text(4, std::to_string(excludedMtrs)+" motors unable to be read");
	pros::lcd::set_text(5, "Average Temp: "+std::to_string(std::floor(average_temp)));
	
}
// Distance in feet, probably works idfk
void move_disance(float distance, float speed) {
	// convert distance to inches
	float distance_inches = distance * 12;
	// convert inches to degrees
	float move_degrees = distance_inches / OMNI_WHEEL_CIRCUMFERENCE * 360;
	left_mtr_group.move_relative(move_degrees, speed);
	right_mtr_group.move_relative(move_degrees, speed);
}
// Degrees to rotate, direction (L or R) to rotate towards
void rotate(float degrees, char direction) {
}
void cata_hold_down() {
	while (!cata_limit_switch.get_value()) {
		cata_mtr_group.move_velocity(100);
		if (master.get_digital_new_press(DIGITAL_X)) {
			cata_mtr_group.move_velocity(0);
			return;
		}
		pros::delay(5);
	}
	cata_mtr_group.move_velocity(0);
	cata_mtr_group.set_brake_modes(pros::E_MOTOR_BRAKE_HOLD);
	cata_mtr_group.brake();
}

// 0 = far side, 1 = near side, 2 = skills
static int autonSelection = 0;
/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
	// add avg motor temps
	pros::lcd::register_btn2_cb(check_motor_temp);
	printf("%d",cata_mtr_right.get_temperature());
    left_mtr_group.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
	right_mtr_group.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
	uint32_t now = pros::millis();
	pros::Task task{[=] () mutable{
		while (true) {
			pros::Task::delay_until(&now, 6000);
			check_motor_temp();
		}
	}};
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}


void updateRoutine(int selectionNumber) {
	autonSelection = selectionNumber;
	if (selectionNumber == 0) {
		pros::lcd::set_text(4, "Selected auton: Far side");
	} else if (selectionNumber == 1) {
		pros::lcd::set_text(4, "Selected auton: Near side");
	} else if (selectionNumber == 2) {
		pros::lcd::set_text(4, "Selected auton: Skills");
	}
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
	pros::Motor cata_right(DRIVE_PORT_LEFT_BACK);
	pros::lcd::initialize();
	pros::lcd::set_text(0, "Select Auton");
	pros::lcd::set_text(1, "Left - Match (Far side)");
	pros::lcd::set_text(2, "Center - Match (Near side)");
	pros::lcd::set_text(3, "Right - Skills");
	pros::lcd::set_text(4, "Selected auton: None");
    pros::lcd::register_btn0_cb([]() { updateRoutine(0); });
    pros::lcd::register_btn1_cb([]() { updateRoutine(1); });
    pros::lcd::register_btn2_cb([]() { updateRoutine(2); });
}
// woo
/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.IBUSIB
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	bool solenoidState = false;
	pros::lcd::set_text(1, "Auto");
	left_mtr_group.set_reversed(true);
	// bring cata down :100:
	// if not skills auton
	if (autonSelection < 2) {

		// fine tuning needed
		// turn to align with goal
		if (autonSelection == 0) {
			right_mtr_group.move_relative(150, 200);
		} else {
			left_mtr_group.move_relative(150, 200);
		}
		pros::delay(1000);
		// move forward
		left_mtr_group.move_velocity(200);
		right_mtr_group.move_velocity(200);
		pros::delay(2000);
		left_mtr_group.move_velocity(-100);
		right_mtr_group.move_velocity(-100);
		pros::delay(2000);
		left_mtr_group.move_velocity(0);
		right_mtr_group.move_velocity(0);
		// if far side
		if (autonSelection == 0) {
			left_mtr_group.move_relative(225, 200);
			right_mtr_group.move_relative(-225, 200);
			pros::delay(1000);
			left_mtr_group.move_velocity(100);
			right_mtr_group.move_velocity(100);
			pros::delay(2100);

			right_mtr_group.move_velocity(0);

		}
	}
	else if (autonSelection == 2)
	{
		cata_mtr_group.move_velocity(100);
		piston_rear.set_value(true);

	}


}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */

void opcontrol() {
	pros::lcd::initialize();
	piston_rear.set_value(false);
	bool wingState = false;
	bool reverseDrive = false;
	bool launchStable = false;
	bool runCata = false;
	left_mtr_group.set_reversed(true);
	pros::lcd::clear();

	while (true) {
		float leftVelo = master.get_analog(ANALOG_LEFT_Y);
		float rightVelo = master.get_analog(ANALOG_LEFT_X);
		float finalLeftVelo = 0.00;
		float finalRightVelo = 0.00;
		leftVelo = leftVelo * 200/127;
		if (reverseDrive) {
		    rightVelo = -rightVelo;
		}
		leftVelo = leftVelo * 200/127;
		rightVelo = rightVelo * 200/127;
		leftVelo = leftVelo * 0.80;
		rightVelo = rightVelo * 0.80;
		finalLeftVelo = leftVelo + rightVelo;
		finalRightVelo = leftVelo - rightVelo;
		if (master.get_digital_new_press(DIGITAL_L2)) {
			// notify reversed drive was DISABLED
			if (reverseDrive) {
				master.rumble(".");
			} else { // notify reversed drive was ENABLED
				master.rumble("-");
			}
			// sets the drive motors to reverse
			// left is set BEFORE its changes as left starts at true to begin with, needs to be opposite of right
			left_mtr_group.set_reversed(reverseDrive);
			reverseDrive = !reverseDrive;
			right_mtr_group.set_reversed(reverseDrive);
		}
		left_mtr_group.move_velocity(finalLeftVelo);
		right_mtr_group.move_velocity(finalRightVelo);
		if (master.get_digital(DIGITAL_A)) {
			// 100 rpm bc red gear
			cata_mtr_group.move_velocity(100);
			
			printf("motor 1: %f", cata_mtr_group.get_actual_velocities()[0]);
			printf("motor 2: %f", cata_mtr_group.get_actual_velocities()[1]);

		} else {
			cata_mtr_group.move_velocity(0);
		}

		// hold down cata
		if (master.get_digital_new_press(DIGITAL_X)) {
			pros::Task cata_down_task(cata_hold_down);
		}
		if (master.get_digital_new_press(DIGITAL_R2)) {
			if (!wingState) {
				piston_left.set_value(true);
				piston_right.set_value(true);
			} else {
				piston_left.set_value(false);
				piston_right.set_value(false);
			}
			wingState = !wingState;
		}
		if (master.get_digital_new_press(DIGITAL_UP)) {
			launchStable = !launchStable;
			piston_rear.set_value(launchStable);
		}
		pros::delay(20);
	}
}
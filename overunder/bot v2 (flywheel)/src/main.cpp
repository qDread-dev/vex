#define DRIVE_LEFT_FRONT 1
#define DRIVE_LEFT_MIDDLE 2
#define DRIVE_LEFT_BACK 3
#define DRIVE_RIGHT_FRONT 4
#define DRIVE_RIGHT_MIDDLE 5
#define DRIVE_RIGHT_BACK 6



#include "main.h"


pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::MotorGroup left_mtr_group({DRIVE_LEFT_FRONT, DRIVE_LEFT_MIDDLE, DRIVE_LEFT_BACK});
pros::MotorGroup right_mtr_group({DRIVE_RIGHT_FRONT, DRIVE_RIGHT_MIDDLE, DRIVE_RIGHT_BACK});
pros::MotorGroup all_mtr_group({DRIVE_LEFT_FRONT, DRIVE_LEFT_MIDDLE, DRIVE_LEFT_BACK, DRIVE_RIGHT_FRONT, DRIVE_RIGHT_MIDDLE, DRIVE_RIGHT_BACK});

static bool tempAlerted = false;

// 0 = far side, 1 = near side, 2 = skills
static int autonSelection = 0;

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
		controller.print(0,0, "M - TW (M%i E%i)", all_mtr_group.size() - excludedMtrs, excludedMtrs);
		controller.print(1,0, "Avg T: %d", average_temp);
		if (!tempAlerted) {
			controller.rumble(".-.");
			tempAlerted = true;
		}
	}

	pros::lcd::set_text(6, std::to_string(excludedMtrs)+" motors unable to be read");
	pros::lcd::set_text(7, "Average Temp: "+std::to_string(std::floor(average_temp)));
	
}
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


// Built in functions below
/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();

    uint32_t now = pros::millis();

    pros::Task task{[=] () mutable{
        while (true) {
            check_motor_temp();
            pros::Task::delay_until(&now, 6000);
        }
    }};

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
	pros::lcd::set_text(0, "Select Auton");
	pros::lcd::set_text(1, "Left - Match (Far side)");
	pros::lcd::set_text(2, "Center - Match (Near side)");
	pros::lcd::set_text(3, "Right - Skills");
	pros::lcd::set_text(4, "Selected auton: None");
    pros::lcd::register_btn0_cb([]() { updateRoutine(0); });
    pros::lcd::register_btn1_cb([]() { updateRoutine(1); });
    pros::lcd::register_btn2_cb([]() { updateRoutine(2); });
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}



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
	while (true) {
        float left_velo = controller.get_analog(ANALOG_LEFT_Y);
        float right_velo = controller.get_analog(ANALOG_RIGHT_Y);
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
		pros::delay(20);
	}
}


// ! Motor ports
#define DRIVE_LEFT_FRONT 19
#define DRIVE_LEFT_BACK 9
#define DRIVE_RIGHT_FRONT -12
#define DRIVE_RIGHT_BACK -2
#define RAISE_FLY_LEFT -8
#define RAISE_FLY_RIGHT 3
#define FLYWHEEL 4
#define INTAKE 17
#define IMU_PORT 21

// Numbers work, use letters for readability
#define WINGS_PORT 'D'
#define PASSIVE_HANG_PORT 'F'
#define FLY_RASIED_SWITCH 'B'
#define FLY_LOWERED_SWITCH 'A'
#define FLY_SPEED_LIGHT 'C'

#include "main.h"

// silly
#include "spritelib/sprites.h"

// Motor groups my beloved
pros::Controller controller(pros::E_CONTROLLER_MASTER);
pros::Motor flywheel(FLYWHEEL);
pros::Motor intake(INTAKE);

pros::MotorGroup left_mtr_group({DRIVE_LEFT_FRONT, DRIVE_LEFT_BACK});
pros::MotorGroup right_mtr_group({DRIVE_RIGHT_FRONT, DRIVE_RIGHT_BACK});
pros::MotorGroup raise_fly_mtr_group({RAISE_FLY_LEFT, RAISE_FLY_RIGHT});
pros::MotorGroup all_mtr_group({DRIVE_LEFT_FRONT, DRIVE_LEFT_BACK, DRIVE_RIGHT_FRONT, DRIVE_RIGHT_BACK, FLYWHEEL, RAISE_FLY_LEFT, RAISE_FLY_RIGHT, INTAKE});

pros::ADIDigitalOut wings(WINGS_PORT);
pros::ADIDigitalIn fly_raised_switch(FLY_RASIED_SWITCH);
pros::ADIDigitalIn fly_lowered_switch(FLY_LOWERED_SWITCH);
pros::ADIDigitalOut light(FLY_SPEED_LIGHT);
pros::ADIDigitalOut passive_hang_piston(PASSIVE_HANG_PORT);
// Key for the motor names, not used yet, will be used when displaying motors (overtemp / errors / ect)


// use abs because im not sure if get_port will return negative numbers
std::map<int, std::string> motor_map = {
    {abs(FLYWHEEL), "flywheel"},
    {abs(INTAKE), "intake"},
    {abs(DRIVE_LEFT_FRONT), "drive front left"},
    {abs(DRIVE_LEFT_BACK), "drive back left"},
    {abs(DRIVE_RIGHT_FRONT), "drive front right"},
    {abs(DRIVE_RIGHT_BACK), "drive back right"},
    {abs(RAISE_FLY_LEFT), "flywheel raise left"},
    {abs(RAISE_FLY_RIGHT), "flywheel raise right"},
};



// IMU more like I love you
pros::Imu imu(IMU_PORT);


Drive chassis({-DRIVE_LEFT_FRONT, -DRIVE_LEFT_BACK}, {-DRIVE_RIGHT_FRONT, -DRIVE_RIGHT_BACK}, IMU_PORT, 4.125, 200, 1);

// used for check_motor_temp, prevents rumble alert spam
static bool temp_alerted = false;
// ! 0 = far side, 1 = near side, 2 = skills
// ! CHAGE AT HOME
static int auton_selection = 2;
static bool flywheel_running = false;
static bool wings_open = false;
static bool flywheel_raised = false;
static bool intake_running = false;
static bool intake_running_reverse = false;
static bool lights_on = false;

static bool make_fun_of_lyvia = false;

// I hope mr spencer gets hits by a bus but doesnt die its just enough to make
// him never show up to vex robotics again i HATE HIM
static bool enable_picture = true;

double wing_deploys = 0.0;

lv_obj_t *motors_label;
lv_obj_t *temp_label;
lv_obj_t *over_temp_warning_label;

// void check_motor_temp() {
//     // result of the are_over_temp check
//     std::vector<int32_t> are_over_temp = all_mtr_group.are_over_temp();
//     // vec of the ports of overtemp motors
//     std::vector<int32_t> over_temp_ports = {};
//     std::vector<double> motor_temps = {};
//     double average_temp = 0.00;
//     int excluded_mtrs = 0;
//     for (int i = 0; i < all_mtr_group.size(); i++) {
//         double temp = all_mtr_group[i].get_temperature();
//         if (temp != PROS_ERR_F) {
//             motor_temps.push_back(temp);
//             average_temp += temp;
//         } else {
//             excluded_mtrs++;
//         }
//     }
//     for (int i = 0; i < are_over_temp.size(); i++) {
//         if (are_over_temp[i] == 1) {
//             over_temp_ports.push_back(all_mtr_group[i].get_port());
//         }
//         if (over_temp_ports.size() > 0) {
//             over_temp_warning_label = lv_label_create(lv_scr_act(), NULL);
//             lv_obj_align(over_temp_warning_label, NULL, LV_ALIGN_IN_TOP_MID, 0, 0);
//             lv_label_set_text(over_temp_warning_label, "Motor(s) are over temp, performance will be affected");
//             controller.print(0, 0, "M - TW (M%i E%i)", all_mtr_group.size() - excluded_mtrs, excluded_mtrs);
//             controller.print(1, 0, "Avg T: %d", average_temp);
//             if (!temp_alerted && pros::competition::is_connected()) {
//                 controller.rumble(".-.");
//                 temp_alerted = true;
//             }
//             static lv_style_t style;
//             lv_style_copy(&style, &lv_style_plain);
//             // Set the style's background color to red
//             style.body.main_color = LV_COLOR_RED;
//             style.body.grad_color = LV_COLOR_RED;
//             // Create a full-screen object
//             lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
//             // Set the size of the object to the size of the screen
//             lv_obj_set_size(obj, LV_HOR_RES, LV_VER_RES);
//             // Apply the style to the object
//             lv_obj_set_style(obj, &style);
//             motors_label = lv_label_create(lv_scr_act(), NULL);
//             lv_obj_align(motors_label, NULL, LV_ALIGN_IN_TOP_MID, 0, 10);
//             std::string motors_text = std::to_string(excluded_mtrs) + " motors unable to be read";
//             lv_label_set_text(motors_label, motors_text.c_str());
//             temp_label = lv_label_create(lv_scr_act(), NULL);
//             lv_obj_align(temp_label, NULL, LV_ALIGN_IN_TOP_MID, 0, 30);
//             std::string temp_text = "Average Temp: " + std::to_string(std::floor(average_temp));
//             lv_label_set_text(temp_label, temp_text.c_str());
//             std::vector<std::string> over_temp_motor_names = {};
//             for (int i = 0; i < over_temp_ports.size(); i++) {
//                 int32_t port = over_temp_ports[i];
//                 if (motor_map.count(port) > 0) {
//                     over_temp_motor_names.push_back(motor_map[port]);
//                 } else {
//                     over_temp_motor_names.push_back(std::to_string(port));
//                 }
//             }
//             std::string over_temp_motors_text = "Over Temp Motors: ";
//             for (const auto& motor_name : over_temp_motor_names) {
//                 over_temp_motors_text += motor_name + " ";
//             }
//             // list over temp motors by nme
//             lv_obj_t* over_temp_motors_label = lv_label_create(lv_scr_act(), NULL);
//             lv_label_set_text(over_temp_motors_label, over_temp_motors_text.c_str());
//             lv_obj_align(over_temp_motors_label, NULL, LV_ALIGN_IN_TOP_MID, 0, 60);
//         }
//     }
// }

void check_motor_temp()
{
    // groups the drive motors together
    std::vector<int32_t> over_temp = all_mtr_group.are_over_temp();
    std::vector<double> motor_temps = all_mtr_group.get_temperatures();
    bool is_over_temp = false;
    double average_temp = 0.00;
    int excluded_mtrs = 0;
    // check for over temp
    for (int i = 0; i < all_mtr_group.size(); i++)
    {
        double temp = all_mtr_group[i].get_temperature();
        if (temp != PROS_ERR_F)
        {
            average_temp += temp;
        }
        else
        {
            excluded_mtrs++;
        }
    }
    for (int i = 0; i < over_temp.size(); i++)
    {
        if (over_temp[i] == 1)
        {
            over_temp_warning_label = lv_label_create(lv_scr_act(), NULL);
            lv_obj_align(over_temp_warning_label, NULL, LV_ALIGN_IN_TOP_MID, 0, 0);
            lv_label_set_text(over_temp_warning_label,
                              "Motor(s) are over temp, performance will be affected");
            is_over_temp = true;
        }
    }
    average_temp = average_temp / (all_mtr_group.size() - excluded_mtrs);
    if (is_over_temp)
    {
        controller.print(0, 0, "M - TW (M%i E%i)",
                         all_mtr_group.size() - excluded_mtrs, excluded_mtrs);
        controller.print(1, 0, "Avg T: %d", average_temp);
        if (!temp_alerted)
        {
            controller.rumble(".-.");
            temp_alerted = true;
        }
        static lv_style_t style;
        lv_style_copy(&style, &lv_style_plain);
        // Set the style's background color to red
        style.body.main_color = LV_COLOR_RED;
        style.body.grad_color = LV_COLOR_RED;
        // Create a full-screen object
        lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
        // Set the size of the object to the size of the screen
        lv_obj_set_size(obj, LV_HOR_RES, LV_VER_RES);
        // Apply the style to the object
        lv_obj_set_style(obj, &style);
        motors_label = lv_label_create(lv_scr_act(), NULL);
        lv_obj_align(motors_label, NULL, LV_ALIGN_IN_TOP_MID, 0, 10);
        std::string motors_text =
            std::to_string(excluded_mtrs) + " motors unable to be read";
        lv_label_set_text(motors_label, motors_text.c_str());
        temp_label = lv_label_create(lv_scr_act(), NULL);
        lv_obj_align(temp_label, NULL, LV_ALIGN_IN_TOP_MID, 0, 30);
        std::string temp_text =
            "Average Temp: " + std::to_string(std::floor(average_temp));
        lv_label_set_text(temp_label, temp_text.c_str());
    }
}

std::string update_routine(int selectionNumber)
{
    auton_selection = selectionNumber;
    if (selectionNumber == -1)
    {
        printf("Selected auton: None\n");
        return "None";
    }
    else if (selectionNumber == 0)
    {
        printf("Selected auton: Far side\n");
        return "Far";
    }
    else if (selectionNumber == 1)
    {
        printf("Selected auton: Near side\n");
        return "Near";
    }
    else if (selectionNumber == 2)
    {
        printf("Selected auton: Skills\n");
        return "Skills";
    }
    return "None";
}
void toggle_raise_flywheel(bool flywheel_raised)
{
    raise_fly_mtr_group.set_brake_modes(pros::E_MOTOR_BRAKE_HOLD);
    if (flywheel_raised)
    {
        raise_fly_mtr_group.move_velocity(100);
        while (!fly_raised_switch.get_value())
        {
            pros::delay(20);
        }
        raise_fly_mtr_group.move_velocity(0);
    }
    else
    {
        raise_fly_mtr_group.move_velocity(-50);
        while (!fly_lowered_switch.get_value())
        {
            pros::delay(20);
        }
        raise_fly_mtr_group.move_velocity(0);
    }
    raise_fly_mtr_group.brake();
}

// defined here so that text can be changed out side of init
lv_obj_t *auton_label;

lv_res_t btn_click_action(lv_obj_t *btn)
{
    int id = lv_obj_get_free_num(btn);
    printf("Button %d clicked\n", id);
    std::string label_text = "Selected auton: " + update_routine(id);
    lv_label_set_text(auton_label, label_text.c_str());
    return LV_RES_OK;
}
lv_obj_t *temp_btn = lv_btn_create(lv_scr_act(), NULL);

const lv_style_t *default_rel_style = lv_btn_get_style(temp_btn, LV_BTN_STYLE_REL);
const lv_style_t *default_pr_style = lv_btn_get_style(temp_btn, LV_BTN_STYLE_PR);

void initialize() {
    passive_hang_piston.set_value(false);
    // Every 6 seconds, check if the motors are overheated
    // If they are, a warning will be displayed on the brain
    uint32_t now = pros::millis();
    pros::Task task{[=]() mutable {
        while (true)
        {
            check_motor_temp();
            pros::Task::delay_until(&now, 6000);
        }
    }};
    // If the flywheel MOTOR is aboe 300 RPM, turn on the indicator light
    pros::Task fly_wheel_speed_test_task{[=]
    {
        while (true)
        {
            light.set_value((flywheel.get_actual_velocity() > 300));
            pros::delay(20);
        }
    }};
}

void competition_initialize()
{
    // Copy the default styles
    static lv_style_t btn_rel_style, btn_pr_style;
    lv_style_copy(&btn_rel_style, default_rel_style);
    lv_style_copy(&btn_pr_style, default_pr_style);

    // Modify the styles
    btn_rel_style.body.radius = 10;
    btn_pr_style.body.radius = 10;

    // Delete the temporary
    lv_obj_del(temp_btn);

    lv_obj_t *btn1 = lv_btn_create(lv_scr_act(), NULL);
    lv_obj_set_size(btn1, 100, 100);
    lv_obj_t *label1 = lv_label_create(btn1, NULL);
    lv_label_set_text(label1, "Far");

    lv_obj_t *btn2 = lv_btn_create(lv_scr_act(), NULL);
    lv_obj_set_size(btn2, 100, 100);
    lv_obj_t *label2 = lv_label_create(btn2, NULL);
    lv_label_set_text(label2, "Near");

    lv_obj_t *btn3 = lv_btn_create(lv_scr_act(), NULL);
    lv_obj_set_size(btn3, 100, 100);
    lv_obj_t *label3 = lv_label_create(btn3, NULL);
    lv_label_set_text(label3, "Skills");

    // add actions to the buttons
    lv_btn_set_action(btn1, LV_BTN_ACTION_CLICK, btn_click_action);
    lv_obj_set_free_num(btn1, 0); // Set auton ID
    lv_btn_set_action(btn2, LV_BTN_ACTION_CLICK, btn_click_action);
    lv_obj_set_free_num(btn2, 1); // Set auton ID
    lv_btn_set_action(btn3, LV_BTN_ACTION_CLICK, btn_click_action);
    lv_obj_set_free_num(btn3, 2); // Set auton ID
    // Align the buttons

    lv_obj_align(btn1, NULL, LV_ALIGN_CENTER, -120,
                 0);                                 // Align to top, offset to the left
    lv_obj_align(btn2, NULL, LV_ALIGN_CENTER, 0, 0); // Align to top, no offset
    lv_obj_align(btn3, NULL, LV_ALIGN_CENTER, 120,
                 0); // Align to top, offset to the right

    auton_label = lv_label_create(lv_scr_act(), NULL);
    // Position the label
    lv_obj_align(auton_label, NULL, LV_ALIGN_IN_TOP_LEFT, 10,
                 10); // top center alignment
    lv_label_set_text(auton_label, "Selected auton: Far");

    // Disable auton button
    lv_obj_t *disable_btn = lv_btn_create(lv_scr_act(), NULL);
    lv_obj_set_size(disable_btn, 340, 50);
    lv_obj_t *label_disable = lv_label_create(disable_btn, NULL);
    lv_label_set_text(label_disable, "Disable");

    lv_obj_align(disable_btn, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -10);

    lv_btn_set_action(disable_btn, LV_BTN_ACTION_CLICK, btn_click_action);
    lv_obj_set_free_num(disable_btn, -1);

    // Make disable button red
    static lv_style_t style_disable_btn;
    lv_style_copy(&style_disable_btn, &lv_style_plain);

    style_disable_btn.body.main_color = LV_COLOR_RED;
    style_disable_btn.body.grad_color = LV_COLOR_RED;
    style_disable_btn.body.radius = LV_RADIUS_CIRCLE;
    style_disable_btn.body.padding.inner = 10;

    // Create a new style for the pressed state
    static lv_style_t style_disable_pr;
    lv_style_copy(&style_disable_pr, &lv_style_plain);

    // Set the color for the pressed state
    style_disable_pr.body.main_color = LV_COLOR_ORANGE;
    style_disable_pr.body.grad_color = LV_COLOR_ORANGE;

    // Apply the new style to the button for the pressed state
    lv_btn_set_style(disable_btn, LV_BTN_STATE_PR, &style_disable_pr);

    lv_btn_set_style(disable_btn, LV_BTN_STYLE_REL, &style_disable_btn);
    lv_btn_set_style(disable_btn, LV_BTN_STYLE_PR, &style_disable_btn);

    lv_btn_set_style(btn1, LV_BTN_STYLE_REL, &btn_rel_style);
    lv_btn_set_style(btn1, LV_BTN_STYLE_PR, &btn_pr_style);

    lv_btn_set_style(btn3, LV_BTN_STYLE_REL, &btn_rel_style);
    lv_btn_set_style(btn3, LV_BTN_STYLE_PR, &btn_pr_style);

    lv_btn_set_style(btn2, LV_BTN_STYLE_REL, &btn_rel_style);
    lv_btn_set_style(btn2, LV_BTN_STYLE_PR, &btn_pr_style);
}

void disabled() {}

void autonomous()
{
    // 0 = farside
    // 1 = nearside
    // else = skills

    if (auton_selection == -1)
    {
        return;
    }
    if (auton_selection == 0)
    {
        flywheel.move_velocity(600);
        pros::delay(500);
        flywheel.move_velocity(0);
        chassis.set_turn_pid(-35, 127);
        chassis.wait_drive();
        intake.move_velocity(-600);
        chassis.set_drive_pid(36, 127);
        chassis.wait_drive();
        intake.move_velocity(0);
        chassis.set_drive_pid(-24, 127);
        chassis.wait_drive();
    }
    else if (auton_selection == 1)
    {
        flywheel.move_velocity(600);
        pros::delay(500);
        flywheel.move_velocity(0);

        chassis.set_drive_pid(38, 127);
        chassis.wait_drive();
        // outtake preload
        // turn
        intake.move_velocity(-600);
        chassis.set_turn_pid(45, 127);
        chassis.wait_drive();

        intake.move_velocity(600);

        chassis.set_turn_pid(-90, 127);
        chassis.wait_drive();

        // move to and take ball 2

        // prep intake

        chassis.set_drive_pid(24, 127);
        chassis.wait_drive();

        // turn is relative to starting pos

        chassis.set_turn_pid(90, 127);
        chassis.wait_drive();
        chassis.set_drive_pid(12, 127);
        chassis.wait_drive();
        chassis.set_turn_pid(55, 127);
        chassis.wait_drive();

        intake.move_velocity(-300);
        pros::delay(500);
        intake.move_velocity(600);

        chassis.set_turn_pid(0, 127);
        chassis.wait_drive();

        chassis.set_drive_pid(27.5, 127);
        chassis.wait_drive();
        chassis.set_turn_pid(90, 127);
        chassis.wait_drive();
        intake.move_velocity(-600);
        pros::delay(500);
        intake.move_velocity(600);
        chassis.set_turn_pid(-90, 127);
        chassis.wait_drive();

        chassis.set_drive_pid(12, 127);
        chassis.wait_drive();
        chassis.set_turn_pid(90, 127);
        chassis.wait_drive();
        intake.move_velocity(-600);
        pros::delay(500);
        intake.move_velocity(0);
        chassis.set_turn_pid(-90, 127);
        chassis.wait_drive();
        wings.set_value(true);
        chassis.set_drive_pid(-120000, 127);

    } else {


        // 
        chassis.set_swing_pid(ez::RIGHT_SWING, -35, 127);
        chassis.wait_drive();
        chassis.set_drive_pid(240, 20);
        flywheel.move_velocity(400);
        // TODO: SLOWLY MOVE BACK
        pros::delay(35000);
        flywheel.move_velocity(0);
        chassis.set_swing_pid(ez::RIGHT_SWING, -45, 127);
        chassis.wait_drive();
        chassis.set_swing_pid(ez::LEFT_SWING, -50, 127);

        chassis.set_drive_pid(-56, 127);
        chassis.wait_drive();
        chassis.set_turn_pid(0, 127);
        chassis.wait_drive();
        chassis.set_drive_pid(-12000, 127);
        pros::delay(1500);
        wings.set_value(true);
        pros::delay(2000);
        chassis.set_turn_pid(45, 127);
        wings.set_value(false);
        chassis.wait_drive();
        chassis.set_drive_pid(36, 127);
        chassis.wait_drive();
        chassis.set_turn_pid(0, 127);
        chassis.wait_drive();
        wings.set_value(true);
        chassis.set_drive_pid(-12000, 127);
        pros::delay(1500);
        wings.set_value(false);
        chassis.set_drive_pid(36, 127);
        chassis.wait_drive();
        // line up so we can drive for push 3 pos
        chassis.set_swing_pid(ez::LEFT_SWING, -45, 127);
        chassis.wait_drive();
        chassis.set_drive_pid(-46, 127);
        chassis.wait_drive();
        chassis.set_turn_pid(45, 127);
        chassis.wait_drive();
        chassis.set_drive_pid(-12000, 127);
        chassis.wait_until(-12);
        chassis.set_swing_pid(ez::RIGHT_SWING, 90, 127);
        pros::delay(1000);
        chassis.set_drive_pid(25,127);
        chassis.wait_drive();
        // for (int i = 0; i < 2; i++) {
            chassis.set_drive_pid(-12000, 127);
            pros::delay(1000);
            chassis.set_drive_pid(12,127);
            chassis.wait_drive();
        // }
    }
}

//--------------------------------------------------------------------------------------------------------------------------------------------

void opcontrol() {
    if (pros::battery::get_capacity() < 0.10){
        controller.rumble("..-");
    }
    if (controller.get_battery_level() < 10){
        controller.rumble("-..");
    }
    lv_obj_t *scr = lv_scr_act();
    lv_obj_del(scr);
    lv_obj_t *new_scr = lv_obj_create(NULL, NULL);
    lv_scr_load(new_scr);
    if (enable_picture) {
        SpriteEngine engine;
        Sprite background = loadSprite("/usd/cookiemonster.sprite");
        engine.addSprite(&background, 0, 0);

        uint32_t *pixels = new uint32_t[480 * 240];

        lv_obj_t *canvas = nullptr;
        canvas = lv_canvas_create(lv_scr_act(), NULL);
        lv_color_t *framebuf = new lv_color_t[480 * 240];

        engine.renderSprites(pixels, 480, 240);
        for (int i = 0; i < 480 * 240; i++) {
            uint32_t pixel = pixels[i];
            framebuf[i].red = (pixel >> 16) & 0xFF;
            framebuf[i].green = (pixel >> 8) & 0xFF;
            framebuf[i].blue = pixel & 0xFF;
            framebuf[i].alpha = (pixel >> 24) & 0xFF;
        }
        lv_canvas_set_buffer(canvas, framebuf, 480, 240, LV_IMG_CF_TRUE_COLOR);
    }
    bool reversed = false;

    while (true) {
        // Initialize variables to be used later
        float left_velo; 
        float right_velo;
        
        // If drive is reversed, invert the Y axis
        if (reversed) {
            left_velo = controller.get_analog(ANALOG_LEFT_Y);
            right_velo = controller.get_analog(ANALOG_LEFT_X);
        } else {
            left_velo = -controller.get_analog(ANALOG_LEFT_Y);
            right_velo = controller.get_analog(ANALOG_LEFT_X);
        }

        // Convert from 0 to 127 (controller) to 0 to 200 (motor)
        left_velo = left_velo * 200 / 127;
        right_velo = right_velo * 200 / 127;

        // Calculate the final velocity of each side, allows for turns
        float final_left_velo = left_velo + right_velo;
        float final_right_velo = left_velo - right_velo;
        // Send the final velocity to the motors
        left_mtr_group.move_velocity(final_left_velo);
        right_mtr_group.move_velocity(final_right_velo);


        // Flywheel
        if (controller.get_digital_new_press(DIGITAL_A)) {
            flywheel_running = !flywheel_running;
            flywheel.move_velocity(200 * flywheel_running);
        }
        // Wings
        if (controller.get_digital_new_press(DIGITAL_R2)) {
            wing_deploys += 0.5;
            wings_open = !wings_open;
            wings.set_value(wings_open);
            // debug, show how many times wings have been deployed
            printf("Wings open: %f\n", wing_deploys);
            if (wing_deploys >= 10.000000) {
                passive_hang_piston.set_value(true);
            }
        }
        // Raise flywheel
        if (controller.get_digital_new_press(DIGITAL_X)) {
            pros::Task fly_wheel_raise_task{[=]
            { toggle_raise_flywheel(flywheel_raised);}};
            flywheel_raised = !flywheel_raised;
        }

        // Run intake
        if (controller.get_digital_new_press(DIGITAL_B)) {
            intake_running = !intake_running;
            printf("Intake running: %d\n", intake_running);
            intake.move_velocity(600 * intake_running);
        }
        // Reverse intake
        if (controller.get_digital_new_press(DIGITAL_Y)) {
            intake_running_reverse = !intake_running_reverse;
            intake.move_velocity(-600 * intake_running_reverse);
        }

        // Reverse drive
        if (controller.get_digital_new_press(DIGITAL_UP)) {
            reversed = !reversed;
            if (reversed) {
                controller.rumble("-.-");
            } else {
                controller.rumble("..");
            }
        }
        pros::delay(20);
    }
}
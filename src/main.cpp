#include "main.h"
#include "autons.hpp"
#include "op_control.hpp"
#include "pros/rtos.hpp"
#include "robodash/api.h" 
#include "setup.hpp"

void PositionTracker() {
    while (true) {
    pros::lcd::print(1, "X: %.2f, Y: %.2f, Theta: %.2f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
		std::uint32_t now = pros::millis();
		std::int32_t intakePosition = intake.get_raw_position(&now);

		pros::lcd::print(2, "Hue: %.2f, Prox: %d", intakeOptical.get_hue(), intakeOptical.get_proximity());
		pros::lcd::print(3, "Pos: %d", intakePosition);
        pros::delay(10); // Delay to avoid overloading the system
    }
}


rd::Selector selector({
  {"Solo Awp Red", &simpleRedAwp},
  {"Solo Awp Blue", &simpleBlueAwp},
  {"Neg Red", &redSevenRingNeg},
  {"Neg Blue", &blueSevenRingNeg},
  {"Quals Neg Red", &Q_redSevenRingNeg},
  {"Quals Neg Blue", &Q_blueSevenRingNeg},
  {"Red Under Ladder", &posRedRingRush},
  {"Blue Under Ladder", &posBlueRingRush},
  {"Q Red Under Ladder", &Q_posRedRingRush},
  {"Q Blue Under Ladder", &Q_posBlueRingRush},
  {"Goal Rush Red", &worldsGoalRushRed},
  {"Goal Rush Blue", &worldsGoalRushBlue},
  {"Auton Skills", &autonSkills}
});

rd::Console console;

void initialize() {
	//pros::lcd::initialize();
	pros::Task pos(&PositionTracker);	
  //intakeOptical.set_integration_time(5);
  chassis.calibrate();
	left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
	right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);

	ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);

  selector.on_select([](std::optional<rd::Selector::routine_t> routine) {
		if (routine == std::nullopt) {
			std::cout << "No routine selected" << std::endl;
		} else {
			std::cout << "Selected Routine: " << routine.value().name << std::endl;
		}
	});
}

void disabled() {
  left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_BRAKE);
	right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_BRAKE);
	ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
}

void competition_initialize() {
  selector.focus();
}

void autonomous() {
  pros::Task ColorSort(&wrapHandleConveyor);
  selector.run_auton();
}

void opcontrol() {
ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
intakeRaise.set_value(false);
//intake.move_absolute(560+165, 600);
pros::Task  LB(&wrapHandleLbCommands);
pros::Task ColorSort(&wrapHandleConveyor);
pros::Task Rumble(&rumble);
	while (true) {
        //engageAutoClamp();
        handleDoinkerCommands();
        handleOtherDoinkerCommands();
        handleIntakeCommands();
	      handleMogoCommands();
        handleAllianceColorToggle();
        neelDrive();
        doinkerMogoClamp();

		pros::delay(20);
	}
}
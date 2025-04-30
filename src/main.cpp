#include "main.h"
#include "autons.hpp"
#include "op_control.hpp"
#include "robodash/api.h" 

void PositionTracker() {
    while (true) {
    pros::lcd::print(1, "X: %.2f, Y: %.2f, Theta: %.2f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
		std::uint32_t now = pros::millis();
		std::int32_t intakePosition = intake.get_raw_position(&now);

		pros::lcd::print(2, "Hue: %.2f, Prox: %d", intakeOptical.get_hue(), intakeOptical.get_proximity());
		pros::lcd::print(3, "Pos: %d", intakePosition);
    pros::lcd::print(5,"Dist: %.2f", intakeDistance.get_distance());
        pros::delay(10); // Delay to avoid overloading the system

        pros::delay(10); // Delay to avoid overloading the system
    }
}


rd::Selector selector({
  {"Solo Awp Red", &simpleRedAwp},
  {"Solo Awp Blue", &simpleBlueAwp},
  {"Neg Red Quals", &negRedQuals},
  {"Neg Blue Quals", &negBlueQuals},
  {"Pos Red", &posRed},
});

rd::Console console;

void initialize() {
	pros::lcd::initialize();
	pros::Task pos(&PositionTracker);	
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
  //selector.run_auton();
  //tuningTurnPid();
  //tuningLateralPid();
  //blueSevenRingNeg();
  posBlueRingRush();
  //redSevenRingNeg();
  //posRedRingRush();
  //intake.move_absolute(560+165, 600);
}

void opcontrol() {
ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
//intake.move_absolute(560+165, 600);
pros::Task  LB(&wrapHandleLbCommands);
pros::Task ColorSort(&wrapHandleConveyor);
	while (true) {
        //engageAutoClamp();
        handleDoinkerCommands();
        handleOtherDoinkerCommands();
        handleIntakeCommands();
	      handleMogoCommands();
        handleAllianceColorToggle();
        neelDrive();
		pros::delay(20);
	}
}
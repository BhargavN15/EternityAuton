#include "main.h"
#include "robodash/api.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
#include "liblvgl/extra/layouts/flex/lv_flex.h"
#include "liblvgl/llemu.hpp"
#include "pros/abstract_motor.hpp"
#include "pros/adi.hpp"
#include "pros/imu.hpp"
#include "pros/llemu.hpp"
#include "pros/misc.h"
#include "pros/motor_group.hpp"
#include "pros/motors.h"
#include "pros/motors.hpp"
#include "pros/optical.hpp"
#include "pros/rotation.hpp"
#include "pros/rtos.hpp"

pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::MotorGroup left_dt({-11, -12, 13}, pros::MotorGearset::blue);    // Creates a motor group with forwards ports 1 & 3 and reversed port 2
pros::MotorGroup right_dt({20, 19, -18}, pros::MotorGearset::blue);  // Creates a motor group with forwards port 5 and reversed ports 4 & 6
pros::Motor intake(17, pros::MotorGearset::green);
pros::MotorGroup ladybrown({-15, 16});
pros::adi::DigitalOut mogo('A');
pros::adi::DigitalOut leftDoinker('C');
pros::adi::DigitalOut rightDoinker('B');
pros::Optical intakeOptical(10);
lemlib::Drivetrain drivetrain(&left_dt,
							  &right_dt,
							  12,
							  lemlib::Omniwheel::NEW_325,
							  450,
							  2
);

pros::Rotation horizontalEnc(3);
pros::Rotation verticalEnc(-4);
pros::Imu imu(5);
lemlib::TrackingWheel horizontalTrackingWheel(&horizontalEnc, lemlib::Omniwheel::NEW_2 /** 24/25.35*/, -1);
lemlib::TrackingWheel verticalTrackingWheel(&verticalEnc, lemlib::Omniwheel::NEW_2 /** 24/25.35*/, -0.5);

lemlib::OdomSensors sensors(&verticalTrackingWheel,
							nullptr,
							&horizontalTrackingWheel,
							nullptr,
							&imu
);

lemlib::ControllerSettings lateral_controller(10, // proportional gain (kP)
                                              1, // integral gain (kI)
                                              62, // derivative gain (kD)
                                              2, // anti windup
                                              0.25, // small error range, in inches
                                              75, // small error range timeout, in milliseconds
                                              2, // large error range, in inches
                                              300, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

// angular PID controller
lemlib::ControllerSettings angular_controller(3.5, // proportional gain (kP) was 3.5
                                              /*1.5*/1, // integral gain (kI)
                                              /*28.5*/30, // derivative gain (kD)
                                              /*1.0167*/2, // anti windup
                                              0.25, // small error range, in degrees
                                              75, // small error range timeout, in milliseconds
                                              0.7, // large error range, in degrees
                                              100, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

// input curve for throttle input during driver control
lemlib::ExpoDriveCurve
    throttle_curve(3,    // joystick deadband out of 127
                   0,   // minimum output where drivetrain will move out of 127
                   1.017 // expo curve gain
    );

// input curve for steer input during driver control
lemlib::ExpoDriveCurve
    steer_curve(3,    // joystick deadband out of 127
                0,   // minimum output where drivetrain will move out of 127
                1.017 // expo curve gain
    );


lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateral_controller, // lateral PID settings
                        angular_controller, // angular PID settings
                        sensors, // odometry sensors
                        &throttle_curve,
                        &steer_curve
);
 

void handleArcade() {
	int leftY = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightX = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
    // move the robot
    chassis.arcade(leftY, rightX);
}

void handleTank() {
	int leftY = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightY = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);
    // move the robot
    chassis.tank(leftY, rightY);
}

void handleDriveCommands() {
	handleArcade();
	//handleTank();
}

bool intake_on = false;  
bool intake_back = false;

void handleIntakeCommands() {
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
        if (!intake_on) {
            intake.move_velocity(600);  
            intake_on = true;           
        } else {
            intake.move_velocity(0);    
            intake_on = false;          
        }
    }

    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
        if (!intake_back) {
            intake.move_velocity(-600); 
            intake_back = true;        
        } else {
            intake.move_velocity(600); 
            intake_back = false;        
        }
        intake_on = true; 
    }
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
            intake.move_velocity(0); 
            intake_on = false; 
}
}

const int numStates = 2;
int states[numStates] = {0, -145};
int descorePos = -1050;
int currState = 0;
int target = 0;
double kp = 0.35;

bool targetSet = false;
bool manualControl = false;

void nextState() {
    currState += 1;
    if (currState == numStates) {
        currState = 0;
    }
    target = states[currState];
    targetSet = true;
}

void descore() {
  target = descorePos;
  targetSet = true;
}

void liftControl() {
    double error = target - ladybrown.get_position();
    double velocity = kp * error;
    ladybrown.move(velocity);
}

void handleLbCommands() {
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
        ladybrown.move(-127);
        manualControl = true;
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
        ladybrown.move(127);
        manualControl = true; 
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
        nextState();
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
        descore();
    }else {
      if (manualControl) {
            target = ladybrown.get_position();
            manualControl = false;
            targetSet = true; 
      }
      if (targetSet) {
            liftControl();
      }
    }
}


void LBtask() {
    while (true) {
        handleLbCommands();
        pros::delay(20); 
    }
}

bool _isDoinkerEngaged = false;
void handleDoinkerCommands() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
    if (_isDoinkerEngaged == false) {
      leftDoinker.set_value(true);
      _isDoinkerEngaged = true;
    } else {
      leftDoinker.set_value(false);
      _isDoinkerEngaged = false;
    }
  }
}

bool _isMogoEngaged = false;
void handleMogoCommands() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
    if (_isMogoEngaged == false) {
      mogo.set_value(true);
      _isMogoEngaged = true;
    } else {
      mogo.set_value(false);
      _isMogoEngaged = false;
      ;
    }
  }
}

bool _isAllianceColorBlue = false;
void handleAllianceColorToggle() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
    _isAllianceColorBlue = !_isAllianceColorBlue;
    pros::lcd::print(6, "Discarding %s rings",
                     _isAllianceColorBlue ? "red" : "blue");
  }
}

bool isRingBlue(double ringHue) {
  const float BLUE_MIN = 165; // minimum hue blue could be detected as
  const float BLUE_MAX = 270; // maximum hue blue could be detected as

  return ringHue > BLUE_MIN && ringHue < BLUE_MAX; // only return as true if detected hue is within the range we set
}
bool isRingRed(double ringHue) {
  //since color is measured from 0 - 359 and red could fall on either side since its at 0, the values are a little weird
  const float RED_MIN = 320; // minimum hue red could be detected as
  const float RED_MAX = 50; // maximum hue red could be detected as
  return ringHue < RED_MAX || ringHue > RED_MIN; // only return as true if detected hue is within the range we set
}

const int HOOK_CYCLE = 2250 / 3; // note this isn't completely accurate as the hooks
                                 // aren't completely evenly spaced out 3249

std::int32_t _remainderAtDetection = 0;
std::int32_t getNextHookCycle() { 

  std::uint32_t now = pros::millis();

  std::int32_t intakePosition = intake.get_raw_position(&now);
  std::int32_t remainder = intakePosition % HOOK_CYCLE;
  _remainderAtDetection = remainder;

  return intakePosition + HOOK_CYCLE - remainder;
}

// function checks if the hook is in front of the optical sensor; used in color sort
bool isHookAtSensor(std::int32_t intakePosition) {
  int min = 50; // minimum hook remainder
  int max = 450; // maximum hook remainder

  std::int32_t remainder = intakePosition % HOOK_CYCLE; // calculate the remainder

  return remainder >= min && remainder <= max; // only returns as true if calculated remainder is with the range we set
}

void handleConveyor1() {
  intakeOptical.set_led_pwm(100);
  /*
  when intake stops for lipper flipper the ring moves
  around on the hook when driving around. this code makes
  sure we don't mistakenly re-detect it and go to the next
  hook cycle.
  */
  if (intake.get_actual_velocity() <= 0) {
    return;
  }
  // if the proximity reading is greater than this, the
  // ring is on the hook
  int PROXIMITY_THRESHOLD = 150;

  // we create variables for the current proximity and hue
  // readings from the optical sensor so we can use them 
  // later to check if a ring is there
  int currentProximity = intakeOptical.get_proximity();
  double currentHue = intakeOptical.get_hue();

  // sets a timestamp for when we get the current intake
  // position
  std::uint32_t now = pros::millis();
  std::int32_t intakePosition = intake.get_raw_position(&now);

  /*
  we check if a ring is on the conveyor through three thresholds:
    1. optical sensor returns a proximity value above our set threshold
    2. optical sensor returns a hue value that is within our red and blue
       thresholds
    3. the hook is at a position on the conveyor where the optical can 
       detect a ring
  this is all to ensure that we are detecting a ring as we were facing
  problems with detecting other things on the field
  */
  if (
  (isRingBlue(currentHue) || isRingRed(currentHue)) && // are we detecting red or blue
  currentProximity > PROXIMITY_THRESHOLD /* is ring within proximity */) { 

    // checks whether or not the color we detected need to be discarded
    bool shouldRingBeDiscarded = _isAllianceColorBlue && isRingRed(currentHue) ||
                                 !_isAllianceColorBlue && isRingBlue(currentHue);

    pros::lcd::print(4, "P:%d,H:%f,Pos:%d,D:%d", currentProximity, currentHue, intakePosition, shouldRingBeDiscarded ? 1 : 0);

    if (shouldRingBeDiscarded) { //if the ring should be discarded...
      // we calculate how far the hook is from the position we want it to be for color sort
      std::int32_t remainder = intakePosition % HOOK_CYCLE;

      // move conveyor to stop position
      intake.move_absolute(intakePosition + HOOK_CYCLE - remainder + 140, 200);

      // wait for it to reach the stop position
      while (intake.get_actual_velocity() > 0) {
          pros::delay(2);
      }

      // restart conveyor after 500 milliseconds to allow the ring to fly out
      pros::delay(400);
      intake.move(127);
	  }
  }
}


void wrapHandleConveyor() {
	while (true) {
		//handleConveyor1();
    handleConveyor1();
		pros::delay(5);
	}
}


void PositionTracker() {
    while (true) {
        pros::lcd::print(1, "X: %.2f, Y: %.2f, Theta: %.2f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
		std::uint32_t now = pros::millis();
		std::int32_t intakePosition = intake.get_raw_position(&now);

		pros::lcd::print(2, "Hue: %.2f, Prox: %d", intakeOptical.get_hue(), intakeOptical.get_proximity());
		pros::lcd::print(3, "Pos: %d", intakePosition);
        pros::delay(10); // Delay to avoid overloading the system

        pros::delay(10); // Delay to avoid overloading the system
    }
}

void AutonSkills() {
  //initial setup
  chassis.setPose(0,0,0);
  mogo.set_value(false);
  //scoring first wall stake ring
  intake.move_velocity(600);
  pros::delay(300);
  //setting up for mogo
  chassis.moveToPoint(0, 14, 800);
  //turning and clamping to mogo
  chassis.turnToHeading(-90,500);
  chassis.moveToPoint(17.5, 14, 1500, {.forwards = false,.maxSpeed=70});
  pros::delay(1000);
  mogo.set_value(true);
  pros::delay(300);
  //positioning and intaking the first and second ring
  chassis.turnToHeading(25,1000);
  chassis.moveToPoint(50, 84, 2500);
  //positioning for wall stake
  chassis.moveToPoint(46, 66, 1500,{.forwards=false});
  chassis.turnToHeading(90,1000);
  pros::delay(500);
  //wall stake
  chassis.moveToPose(63, 66, 90, 1500,{}, false);
  pros::delay(500);
  //straight 3 rings after
  intake.move_velocity(550);
  chassis.moveToPoint(51, 64, 1500,{.forwards=false});
  chassis.turnToHeading(184,500);
  chassis.moveToPoint(49, 28, 1500);
  chassis.turnToHeading(180,500);
  chassis.moveToPoint(50, 6, 1000);
  //ring 6
  chassis.turnToHeading(60,500);
  chassis.moveToPoint(67, 13, 3000);
  pros::delay(1000);
  chassis.moveToPoint(65, 13, 1000);
  //mogo in corner
  chassis.turnToHeading(-20,500);
  chassis.moveToPoint(65, 8, 1000,{.forwards = false});
  pros::delay(300);
  mogo.set_value(false);
  pros::delay(300);
  /*
  //set up for the straight
  chassis.moveToPoint(63, 14, 3000);
  chassis.turnToHeading(90,1000);
  chassis.moveToPoint(-17.5, 14, 5000, {.forwards = false,.maxSpeed=80},false);
  mogo.set_value(true);
  pros::delay(200);  
  chassis.moveToPose(-5, 14,90, 1000, {.maxSpeed=80},false);
  chassis.turnToHeading(-25,1000,{},false);
  chassis.moveToPose(-50, 83.5, -29.15,  3000);
  chassis.moveToPoint(-42, 66, 1500,{.forwards=false});
  chassis.turnToHeading(-90,1000);
  pros::delay(500);
  chassis.moveToPose(-62, 66, -90, 1500,{}, false);
  pros::delay(500);
  pros::delay(700);
  intake.move_velocity(550);
  ladybrown.move_absolute(0, 100);
  chassis.moveToPoint(-48, 64, 1500,{.forwards=false});
  chassis.turnToHeading(-184,500);
  chassis.moveToPoint(-49, 28, 1500);
  chassis.turnToHeading(-180,500);
  chassis.moveToPoint(-50, 6, 1000);
  //ring 6
  chassis.turnToHeading(-60,500);
  chassis.moveToPoint(-63, 13, 3000);
  pros::delay(1000);
  chassis.moveToPoint(-61, 13, 500);
  //mogo in corner
  chassis.turnToHeading(20,500);
  chassis.moveToPoint(-65, 8, 1000,{.forwards = false});
  pros::delay(300);
  mogo.set_value(false);
  pros::delay(300);
  chassis.turnToHeading(22,500);
  chassis.moveToPoint(-28, 84, 3000);
  chassis.moveToPoint(0, 112, 4000,{.forwards=false,.maxSpeed=80},false);
  pros::delay(200);
  mogo.set_value(true);
  pros::delay(300);
  chassis.turnToHeading(-85,500);
  intake.move_velocity(600);
  chassis.moveToPoint(-68, 105, 2000,{.maxSpeed=70},false);
  pros::delay(500);
  chassis.turnToHeading(35,500);
  chassis.moveToPoint(-56, 115, 4000,{},false);
  chassis.turnToHeading(-120,500,{},false);
  mogo.set_value(false);
  chassis.moveToPoint(-64, 123, 4000,{.forwards=false},false);
  */
}

void fourStackRedAWP() {
    chassis.setPose(0, 0, 0);
    ladybrown.set_zero_position(0);
    pros::delay (100);
    ladybrown.move_absolute(-143, 1000);
    pros::delay (200);
    intake.move_velocity(400);
    pros::delay(700);
    intake.move_velocity(0);
    ladybrown.move_relative(-1400, 1000);

    pros::delay (1000);
    chassis.moveToPoint(0, -30, 1000, {.forwards = false}); 
    chassis.turnToHeading(90, 1000);
    ladybrown.move_absolute(-700, 1000);
    chassis.moveToPoint(-27, -27, 1200, {.forwards = false,.maxSpeed=60}); //-18 -27.43
    pros::delay(700); //1000
    //clamp mogo
    mogo.set_value(true);

    //collect to first ring
    chassis.turnToHeading(148, 500);
    intake.move_velocity(550);
    chassis.moveToPoint(-14.66,-44.24, 1000);
    
    //collect two center rings
    
    chassis.turnToHeading(236, 500);
    chassis.moveToPoint(-21.56, -50, 1000, {.maxSpeed = 40});
    chassis.turnToHeading(188, 500);
    chassis.moveToPoint(-23, -55, 500);
    chassis.moveToPoint(-24, -56, 1000);

    chassis.moveToPose(-3.02, -7.03, 138.20, 2000, {.forwards = false});
    chassis.moveToPose(26.36, -36.36, 140.36, 1000);
    leftDoinker.set_value(true);
    chassis.turnToHeading(215, 1000, {.maxSpeed = 100});
    chassis.moveToPose(16.81, -40.26, 210.32, 1000,{.minSpeed=127});
    chassis.moveToPose(6.58, -45.91, 253.07, 1000,{.minSpeed=127});
    chassis.moveToPoint(-28.47, 14.82, 2000, {.minSpeed=127});
    /*
    chassis.moveToPose(-2, -15, 326,2000, {.forwards = false, .lead = 0.4});
    intake.move_velocity(0);
    chassis.moveToPoint(-23.54, 15, 1000, {.maxSpeed=60});
    chassis.turnToHeading(210, 1000);
    chassis.moveToPoint(-39.43, 0.71, 1000);
    ladybrown.move_relative(-500, 1000);
    */
}



void fourStackBlueAWP() {
_isAllianceColorBlue = true;
chassis.setPose(0, 0, 0); // Pose doesn't change because it's the origin
ladybrown.set_zero_position(0);
pros::delay(100);
ladybrown.move_absolute(-143, 1000);
pros::delay(200);
intake.move_velocity(400);
pros::delay(700);
intake.move_velocity(0);
ladybrown.move_relative(-1400, 1000);

pros::delay(1000);

// Reflect the x-values and headings
chassis.moveToPoint(0, -30, 1000, {.forwards = false}); 
chassis.turnToHeading(270, 1000); // Reflected 90 -> 270
ladybrown.move_absolute(-700, 1000);
chassis.moveToPoint(27, -27, 1200, {.forwards = false, .maxSpeed = 60}); // Reflected -27 -> 27
pros::delay(700); // 1000
// Clamp mogo
mogo.set_value(true);

// Collect to first ring
chassis.turnToHeading(212, 500); // Reflected 148 -> 212
intake.move_velocity(550);
chassis.moveToPoint(14.66, -44.24, 1000); // Reflected -14.66 -> 14.66

// Collect two center rings
chassis.turnToHeading(124, 500); // Reflected 236 -> 124
chassis.moveToPoint(21.56, -50, 1000, {.maxSpeed = 40}); // Reflected -21.56 -> 21.56
chassis.turnToHeading(172, 500); // Reflected 188 -> 172
chassis.moveToPoint(23, -55, 500); // Reflected -23 -> 23

chassis.moveToPoint(24, -56, 1000); // Reflected -24 -> 24
chassis.moveToPose(2, -15, 34, 2000, {.forwards = false, .lead = 0.4},false); // Reflected -2 -> 2, 326 -> 34
intake.move_velocity(0);
chassis.moveToPoint(23.54, 15, 1000, {.maxSpeed = 60}); // Reflected -23.54 -> 23.54

}

void SimpleRightBlue() {
    _isAllianceColorBlue = !_isAllianceColorBlue;
        _isAllianceColorBlue = true;
    chassis.setPose(0, 0, 0); // Pose doesn't change because it's the origin
ladybrown.set_zero_position(0);
pros::delay(100);
ladybrown.move_absolute(-143, 1000);
pros::delay(200);
intake.move_velocity(400);
pros::delay(700);
intake.move_velocity(0);
ladybrown.move_relative(-1400, 1000);;

    // move to mogo
    pros::delay (1000);
    chassis.moveToPoint(0, -30, 1000, {.forwards = false,.maxSpeed=80},false);
    intake.move_velocity(550);
    chassis.turnToHeading(91, 500);
    chassis.moveToPoint(-21, -31, 1000, {.forwards = false, .maxSpeed=60},false);

    //pros::delay(1200);

    // clamp mogo
    mogo.set_value(true);
    pros::delay(250);
    intake.move_velocity(550);

    // collect to first ring
    chassis.turnToHeading(148, 500);
    chassis.moveToPoint(-14.66, -44.24, 1000);


    chassis.turnToHeading(88, 500);
    chassis.moveToPoint(24, -40, 1000);
    leftDoinker.set_value(true);
    chassis.turnToHeading(170, 700, {.minSpeed=125});
    pros::delay(500);
    leftDoinker.set_value(false);
    pros::delay(200);

    chassis.turnToHeading(78, 500);
    pros::delay(300);
    chassis.moveToPoint(27.36,-40.87,1000);
    chassis.moveToPose(-5.28, -35.44, 100, 2000, {.forwards = false, .minSpeed = 125});
    //chassis.turnToHeading(280, 500);
    //chassis.moveToPose(-32.60, -28.85, 276.43, 3000, {.minSpeed = 125}, false);
    //lipperFlipper.move_relative(-200, 100);
    /*chassis.moveToPoint(27, -41, 1000);
    chassis.turnToHeading(290, 500);
    chassis.moveToPose(-40.15, -38, 101.11,  10000,{.forwards=false}, false);
    chassis.moveToPoint(-23, -40,  10000);
    lipperFlipper.move_relative(500, 100);


    pros::delay(500);
    intake.move_velocity(0);*/
}

void mogoRedAWP() {
    chassis.setPose(0, 0, 0); // Pose doesn't change because it's the origin
ladybrown.set_zero_position(0);
pros::delay(100);
ladybrown.move_absolute(-143, 1000);
pros::delay(200);
intake.move_velocity(400);
pros::delay(700);
intake.move_velocity(0);
ladybrown.move_relative(-1400, 1000);

    pros::delay (1000);
    chassis.moveToPoint(0, -28, 1000, {.forwards = false,.maxSpeed=80});
    intake.move_velocity(550);
    chassis.turnToHeading(-91, 1000);
    chassis.moveToPoint(27, -27, 2000, {.forwards = false,.maxSpeed=60});
    pros::delay(750);
    //clamp mogo
    mogo.set_value(true);
    lemlib::Pose pose = chassis.getPose();
    pros::lcd::print(6, "X: %.2f, Y: %.2f, Theta: %.2f", pose.x, pose.y, pose.theta);
    pros::delay(25);
    
    intake.move_velocity(550);

    //collect to first ring
    chassis.turnToHeading(-148, 500);
    //chassis.moveToPoint(-8.93, -45.37, 1000);
    chassis.moveToPoint(14.66,-44.24, 1000);
    chassis.turnToHeading(-84, 500);
    chassis.moveToPoint(-24,-40, 1000);
    leftDoinker.set_value(true);
    chassis.turnToHeading(-10, 700, {.minSpeed=125});
    pros::delay(500);
    leftDoinker.set_value(false);
    pros::delay(200);
    chassis.turnToHeading(-78, 500);
    pros::delay(300);
    chassis.moveToPoint(-27,-41, 1000);
    chassis.turnToHeading(22, 500);
    chassis.moveToPoint(-14.61,-18.35, 1000);
    chassis.turnToHeading(60, 500);
    chassis.moveToPoint(26,-12, 1000,{},false);
    ladybrown.move_relative(-500, 100); 
    //intake.move_velocity(0);
    /*
    chassis.moveToPoint(0, -29, 1000, {.forwards = false,.maxSpeed = 80},false);
    chassis.turnToHeading(-91, 500);
    chassis.moveToPoint(21, -31, 1000, {.forwards = false,.maxSpeed=75},false);

    //pros::delay(1200);

    //clamp mogo
    mogo.set_value(true);
    pros::delay(250);
    intake.move_velocity(550);

    //collect to first ring
    chassis.turnToHeading(-148, 500);
    //chassis.moveToPoint(-8.93, -45.37, 1000);
    chassis.moveToPoint(14.66,-44.24, 1000);
    chassis.turnToHeading(-84, 500);
    chassis.moveToPoint(-24,-40, 1000);
    leftDoinker.set_value(true);
    chassis.turnToHeading(-10, 700, {.minSpeed=125});
    pros::delay(500);
    leftDoinker.set_value(false);
    pros::delay(200);
    chassis.turnToHeading(-78, 500);
    pros::delay(300);
    chassis.moveToPoint(-27,-41, 1000);
    chassis.turnToHeading(22, 500);
    chassis.moveToPoint(-14.61,-18.35, 1000);
    //chassis.turnToHeading(60, 500);
    //chassis.moveToPoint(26,-12, 1000);
    //pros::delay(500);
    //intake.move_velocity(0);
    */
}

void mogoBlueAWP() {
    _isAllianceColorBlue = true;
    chassis.setPose(0, 0, 0); // Pose doesn't change because it's the origin
ladybrown.set_zero_position(0);
pros::delay(100);
ladybrown.move_absolute(-143, 1000);
pros::delay(200);
intake.move_velocity(400);
pros::delay(700);
intake.move_velocity(0);
ladybrown.move_relative(-1400, 1000);

pros::delay (1000);
chassis.moveToPoint(0, 28, 1000, {.forwards = false, .maxSpeed = 80}); // Flipped y
intake.move_velocity(550);
chassis.turnToHeading(91, 1000); // Adjusted theta
chassis.moveToPoint(27, 27.43, 2000, {.forwards = false, .maxSpeed = 60}); // Flipped y
pros::delay(750);
// clamp mogo
mogo.set_value(true);
lemlib::Pose pose = chassis.getPose();
pros::lcd::print(6, "X: %.2f, Y: %.2f, Theta: %.2f", pose.x, pose.y, pose.theta);
pros::delay(25);

intake.move_velocity(550);

// collect to first ring
chassis.turnToHeading(148, 500); // Adjusted theta
chassis.moveToPoint(14.66, 44.24, 1000); // Flipped y
chassis.turnToHeading(84, 500); // Adjusted theta
chassis.moveToPoint(-24, 40, 1000); // Flipped y
leftDoinker.set_value(true);
chassis.turnToHeading(10, 700, {.minSpeed = 125}); // Adjusted theta
pros::delay(500);
leftDoinker.set_value(false);
pros::delay(200);
chassis.turnToHeading(78, 500); // Adjusted theta
pros::delay(300);
chassis.moveToPoint(-27, 41, 1000); // Flipped y
chassis.turnToHeading(-22, 500); // Adjusted theta
chassis.moveToPoint(-14.61, 18.35, 1000); // Flipped y
//chassis.turnToHeading(-60, 500); // Adjusted theta
//chassis.moveToPoint(26, 12, 1000, {}, false); // Flipped y
//ladybrown.move_relative(-500, 100);
}

void redSoloAWP() {
  /*_isAllianceColorBlue = false;
  chassis.moveToPoint(0, 10, 700);

  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);

  chassis.moveToPose(-1.51 , 10.82, 67, 1000);

  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);

  //chassis.moveToPoint(-21.31, 0, 1500, {.forwards = false, .minSpeed = 50, .earlyExitRange = 1}, false);
  //intake.move(127);
  chassis.moveToPoint(-33.61, -8, 1500, {.forwards = false, .maxSpeed = 80}); //timeout was 2000 maxspeed was 80
  pros::delay(800); //750
  intake.move(127);
  mogo.set_value(true);*/
  _isAllianceColorBlue = false;
  chassis.moveToPoint(0, 10, 700);

  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);

  chassis.moveToPose(-1.51 , 10.82, 67, 1000);

  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPose(-34.91, -7.91, 59.66, 1500, {.forwards = false/*, .maxSpeed = 90*/});
  pros::delay(850); //750
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(-160.28, 750);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(-47, -19.86, 1000/*, {.minSpeed = 5, .earlyExitRange = 3}*/); //-48.36
  pros::delay(100);
  intake.move(127);
  chassis.turnToHeading(-135, 500, {.minSpeed = 40, .earlyExitRange = 5});
  chassis.swingToHeading(-175, lemlib::DriveSide::LEFT, 500, {.minSpeed = 20, .earlyExitRange = 1});
  chassis.moveToPoint(-49.37, -31, 1000 ,{.minSpeed = 100});
  chassis.swingToHeading(135, lemlib::DriveSide::LEFT, 700, {.minSpeed = 40, .earlyExitRange = 1});
  chassis.turnToPoint(-34.94, 30.78, 700, {});
  chassis.moveToPoint(-34.94, -30.78, 1000, {.minSpeed = 70});
  //pros::delay(300);

  //chassis.moveToPoint(-44.27, -17.12, 750, {.forwards = false, .minSpeed = 40, .earlyExitRange = 1});
  //chassis.moveToPose(-34.94, -31.78, 145, 1000, {.minSpeed = 40}, false);

  chassis.moveToPose(-19.93, -13.82, 27.72, 1000, {.minSpeed = 170, .earlyExitRange = 1});
  chassis.moveToPose(-12.5, 4.36, 4.38, 1000, {.minSpeed = 170, .earlyExitRange = 2}, false);
  chassis.moveToPoint(-11, 5, 5000, {.minSpeed = 100, .earlyExitRange = 1});
  //pros::delay(200);
  //mogo.set_value(false);
  chassis.moveToPose(-11, 22.5, 0, 1500, {.maxSpeed =60});
  pros::delay(50);
  chassis.moveToPoint(-11, 32, 500, {.minSpeed = 70});
  //chassis.moveToPose(-12, 51, 0, 2000, {.maxSpeed = 60});
  /*while (left_dt.get_actual_velocity() > 0 && right_dt.get_actual_velocity() > 0) {
    if(intakeOptical.get_proximity() > 100  && isRingRed(intakeOptical.get_hue())) {
      intake.move(0);
    }
  }*/
  //chassis.turnToHeading(57.96, 500);
  chassis.turnToHeading(180, 750,{}, false);
  pros::delay(50);
  //pros::delay(250);
  mogo.set_value(false);
  //intake.move(0);
  
  chassis.swingToHeading(110, lemlib::DriveSide::LEFT, 750);
  //chassis.moveToPose(-29.14, 43.96, 126, 1500, {.forwards = false});
  chassis.moveToPose(-34.36, 45.39, 123.04, 1500, {.forwards = false});
  intake.move(0);
  ladybrown.move_absolute(-1220, 200);
  pros::delay(1000);
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(0, 500, {.minSpeed = 30, .earlyExitRange = 2});
  chassis.moveToPoint(-30.77, 64.44, 1000,{.minSpeed = 6000});

  chassis.turnToHeading(-500, 500, {.earlyExitRange = 2});
  chassis.moveToPoint(-40, 48.5, 1000, {.minSpeed = 200}, false);


  /*chassis.moveToPoint(-34.52, 42.78, 1000, {.forwards = false, .maxSpeed = 60});
  intake.move(0);
  ladybrown.move_absolute(-1220, 200);
  pros::delay(600);
  mogo.set_value(true);

  chassis.moveToPose(-33.77, 64.44, 0, 2000, {.minSpeed = 200, .earlyExitRange = 1});
  intake.move(127);
  chassis.turnToHeading(-500, 500, {.earlyExitRange = 2});

  chassis.moveToPoint(-40, 48.5, 1000, {.minSpeed = 200}, false);*/
}

void blueSoloAWP() {
  /*_isAllianceColorBlue = true;
  chassis.moveToPoint(0, 10, 700);
  chassis.moveToPose(1.51 , 10.82, -67, 1000);
  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);
  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPoint(21.31, -0.07, 1500, {.forwards = false, .minSpeed = 70, .earlyExitRange = 1});
  chassis.moveToPoint(33.61, -4.96, 1200, {.forwards = false, .maxSpeed = 50}); //timeout was 2000
  pros::delay(100);
  mogo.set_value(true);

  chassis.turnToHeading(130.28, 750);
  ladybrown.move_absolute(0, 200);
  intake.move(127);
  chassis.moveToPoint(44, -18.86, 1500, {.minSpeed = 5, .earlyExitRange = 3}); //-48.36
  chassis.swingToHeading(-180, lemlib::DriveSide::RIGHT, 500, {.earlyExitRange = 1});
  chassis.moveToPoint(49.87, -40.96, 1500, {.maxSpeed = 70,.minSpeed = 5, .earlyExitRange = 1}); //-51.87

  chassis.moveToPoint(44.27, -17.12, 750, {.forwards = false, .minSpeed = 40, .earlyExitRange = 1});
  chassis.moveToPose(34.94, -31.78, -145, 1000, {.minSpeed = 40}, false);

  chassis.moveToPose(12.5, 4.36, -4.38, 1000, {.minSpeed = 70, .earlyExitRange = 2}, false);
  chassis.moveToPoint(12, -0.21, 5000, {.minSpeed = 60, .earlyExitRange = 1});
  pros::delay(200);
  mogo.set_value(false);
  chassis.moveToPose(12, 51, 0, 2000, {.maxSpeed = 60});
  while (left_dt.get_actual_velocity() > 0 && right_dt.get_actual_velocity() > 0) {
    if(intakeOptical.get_proximity() > 100  && isRingBlue(intakeOptical.get_hue())) {
      intake.move(0);
    }
  }
  chassis.turnToHeading(-57.96, 500);
  intake.move(0);
  chassis.moveToPoint(34.52, 42.78, 1000, {.forwards = false, .maxSpeed = 60});
  intake.move(0);
  ladybrown.move_absolute(-1220, 200);
  pros::delay(600);
  mogo.set_value(true);

  chassis.moveToPose(33.77, 64.44, 0, 2000, {.minSpeed = 200, .earlyExitRange = 1});
  intake.move(127);
  chassis.turnToHeading(500, 500, {.earlyExitRange = 2});

  chassis.moveToPoint(40, 48.5, 1000, {.minSpeed = 200}, false);*/
}

void negativeRed() {
  _isAllianceColorBlue = false;
  chassis.moveToPoint(0, 10, 700);
  chassis.moveToPose(-1.51 , 10.82, 67, 1000);
  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);
  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPoint(-21.31, 1, 1500, {.forwards = false, .minSpeed = 50, .earlyExitRange = 1});
  chassis.moveToPoint(-33.61, 0.75, 700, {.forwards = false, .maxSpeed = 50}); //timeout was 2000
  pros::delay(100);
  mogo.set_value(true);

  chassis.turnToHeading(-150.28, 750);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(-47, -17.86, 1000/*, {.minSpeed = 5, .earlyExitRange = 3}*/); //-48.36
  pros::delay(100);
  intake.move(127);
  chassis.turnToHeading(-145, 500, {.minSpeed = 20, .earlyExitRange = 1});
  chassis.swingToHeading(-180, lemlib::DriveSide::LEFT, 500, {.minSpeed = 20, .earlyExitRange = 1});
  chassis.moveToPoint(-49.37, -31, 1000, {.maxSpeed = 70});
  pros::delay(300);
  //chassis.moveToPoint(-48.87, -38.96, 1500, {.maxSpeed = 90,.minSpeed = 20, .earlyExitRange = 1}); //-51.87

  chassis.moveToPoint(-44.27, -17.12, 750, {.forwards = false, .minSpeed = 40, .earlyExitRange = 1});
  chassis.moveToPose(-34.94, -31.78, 145, 1000, {.minSpeed = 40}, false);

  //pros::delay(200);
  //chassis.moveToPoint(-40, -1, 2000);
  //ladybrown.move_absolute(-1220, 200);
}


void negativeBlue() {
  _isAllianceColorBlue = true;
  chassis.moveToPoint(0, 10, 700);
  chassis.moveToPose(1.51 , 10.82, -67, 1000);
  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);
  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPoint(21.31, -0.07, 1500, {.forwards = false, .minSpeed = 50, .earlyExitRange = 1});
  chassis.moveToPoint(33.61, -4.96, 1200, {.forwards = false, .maxSpeed = 50}); //timeout was 2000
  pros::delay(100);
  mogo.set_value(true);

  chassis.turnToHeading(130.28, 750);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(44, -18.86, 1500, {.minSpeed = 5, .earlyExitRange = 3}); //-48.36
  pros::delay(100);
  intake.move(127);
  chassis.swingToHeading(-180, lemlib::DriveSide::RIGHT, 500, {.earlyExitRange = 1});
  chassis.moveToPoint(49.87, -40.96, 1500, {.maxSpeed = 70,.minSpeed = 5, .earlyExitRange = 1}); //-51.87

  chassis.moveToPoint(44.27, -17.12, 750, {.forwards = false, .minSpeed = 40, .earlyExitRange = 1});
  chassis.moveToPose(34.94, -31.78, -145, 1000, {.minSpeed = 40}, false);

  //pros::delay(200);
  //chassis.moveToPoint(40, -1, 2000);
  //ladybrown.move_absolute(-1220, 200);
}

rd::Selector selector({
    {"Auton Skills", &AutonSkills},
    {"Red Four Stack", &fourStackRedAWP},
    {"Blue Four Stack", &fourStackBlueAWP},
    {"Red Mogo", &mogoRedAWP},
    {"Blue Mogo", &mogoBlueAWP},
});

void newRedSoloAWP() {
  _isAllianceColorBlue = false;
  chassis.moveToPoint(0, 10, 700);

  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);

  chassis.moveToPose(-1.51 , 10.82, 67, 1000);

  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPose(-34.91, -7.91, 59.66, 1500, {.forwards = false,.maxSpeed = 80/*, .maxSpeed = 90*/});
  pros::delay(1100); //750
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(-160.28, 750);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(-47, -19.86, 900/*, {.minSpeed = 5, .earlyExitRange = 3}*/); //-48.36
  pros::delay(100);
  intake.move(127);

  chassis.turnToHeading(-135, 500, {.minSpeed = 70, .earlyExitRange = 5});
  chassis.swingToHeading(-175, lemlib::DriveSide::LEFT, 500, {.minSpeed = 20, .earlyExitRange = 1});

  chassis.moveToPoint(-49.37, -30, 1000 ,{.minSpeed = 100});
  //chassis.swingToHeading(170, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 70, .earlyExitRange = 1});

  chassis.swingToHeading(145, lemlib::DriveSide::LEFT, 700, {.minSpeed = 127, .earlyExitRange = 10});
  chassis.turnToHeading(52.56, 600, {.minSpeed = 70, .earlyExitRange = 45});

  chassis.moveToPose(-33.48, -22.96, 52.56, 1000, {.minSpeed = 120, .earlyExitRange = 3});

  chassis.turnToHeading(20, 400, {.minSpeed = 30, .earlyExitRange = 10});
  chassis.moveToPoint(-10, 5, 3000, {.minSpeed = 30, .earlyExitRange = 15});
  chassis.turnToHeading(0, 500, {.minSpeed = 30, .earlyExitRange = 30});
  chassis.moveToPose(-9, 23.5, 0, 1500, {/*.maxSpeed =60*/});
  pros::delay(50);
  chassis.moveToPoint(-10, 32, 500, {.minSpeed = 70});
  //chassis.moveToPoint(-9, 21.5, 1000, {/*.maxSpeed =60});
  //pros::delay(50);
  //chassis.moveToPose(-10, 32, 0, 1000, {.minSpeed = 70});


  chassis.turnToHeading(180, 750,{}, false);
  pros::delay(200);
  //pros::delay(250);
  mogo.set_value(false);
  //intake.move(0);
  
  chassis.swingToHeading(100, lemlib::DriveSide::LEFT, 750);
  //chassis.moveToPose(-29.14, 43.96, 126, 1500, {.forwards = false});
  chassis.moveToPose(-34.36, 45.39, 123.04, 1500, {.forwards = false});
  intake.move(0);
  ladybrown.move_absolute(-1200, 200);
  pros::delay(1000);
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(0, 1000, {.minSpeed = 30, .earlyExitRange = 30});
  chassis.moveToPoint(-30.77, 64.44, 2000,{.minSpeed = 6000});

  //chassis.turnToHeading(-500, 500, {.earlyExitRange = 2});
  chassis.turnToHeading(180, 500, {.direction = AngularDirection::CCW_COUNTERCLOCKWISE, .earlyExitRange = 20});

  chassis.moveToPoint(-40, 48.5, 2000, {.minSpeed = 200, .earlyExitRange = 3});
  
  //chassis.turnToPoint(-34.94, 30.78, 700, {});
  //chassis.moveToPoint(-34.94, -30.78, 1000, {.minSpeed = 70});*/
}

void simpleRedAwp() {
  // 
  _isAllianceColorBlue = false;

  chassis.moveToPoint(0, 9, 700); // 10

  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);

  chassis.moveToPose(-1.51 , 10.82, 67, 1000);

  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPose(-34.91, -7.91, 59.66, 1500, {.forwards = false,.maxSpeed = 80});
  pros::delay(1100); 
  intake.move(127);
  mogo.set_value(true);
  chassis.turnToHeading(180, 750);
  chassis.moveToPoint(-33.48, -22.96 , 1000);
  chassis.turnToPoint(-10, 5, 750);

  //chassis.moveToPoint(-10, 5, 3000, {.minSpeed = 30, .earlyExitRange = 15});
  chassis.moveToPoint(-10, 5, 3000);
  chassis.turnToHeading(0, 500, {.minSpeed = 30, .earlyExitRange = 30});
  chassis.moveToPose(-9, 19.5, 0, 1500, {/*.maxSpeed =60*/}); // y was 23.5, 21.5
  pros::delay(50);
  chassis.moveToPoint(-10, 32, 800, {.minSpeed = 70}, false);


  chassis.turnToHeading(180, 750,{}, false);
  pros::delay(400);
  mogo.set_value(false);

  
  chassis.swingToHeading(100, lemlib::DriveSide::LEFT, 750);

  chassis.moveToPose(-34.36, 43.39, 123.04, 1500, {.forwards = false}); // y was 45.39
  intake.move(0);
  ladybrown.move_absolute(-400, 200);
  pros::delay(1100);
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(0, 1000, {.minSpeed = 20, .earlyExitRange = 30});
  chassis.moveToPoint(-33.48, 61 , 2000, {},false);
  pros::delay(100);

  ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
  chassis.moveToPoint(-40, 34, 2000, {.forwards = false, .minSpeed = 200, .earlyExitRange = 3});
  pros::delay(700);
  intake.move(0);
}

void simpleBlueAwp() {
  // 
  _isAllianceColorBlue = true;

  chassis.moveToPoint(0, 9, 700);

  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);

  chassis.moveToPose(1.51 , 10.82, -67, 1000);

  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPose(34.91, -7.91, -59.66, 1500, {.forwards = false,.maxSpeed = 80});
  pros::delay(1100); 
  intake.move(127);
  mogo.set_value(true);
  chassis.turnToHeading(-180, 750);
  chassis.moveToPoint(33.48, -22.96 , 1000);
  chassis.turnToPoint(10, 5, 750);

  chassis.moveToPoint(10, 5, 3000);
  chassis.turnToHeading(0, 500, {.minSpeed = 30, .earlyExitRange = 30});
  chassis.moveToPose(9, 19.5, 0, 1500, {/*.maxSpeed =60*/});
  pros::delay(50);
  chassis.moveToPoint(10, 32, 800, {.minSpeed = 70}, false);


  chassis.turnToHeading(-180, 750,{}, false);
  pros::delay(400);
  mogo.set_value(false);

  
  chassis.swingToHeading(-100, lemlib::DriveSide::RIGHT, 750);

  chassis.moveToPose(34.36, 43.39, -123.04, 1500, {.forwards = false});
  intake.move(0);
  ladybrown.move_absolute(-400, 200);
  pros::delay(1100);
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(0, 1000, {.minSpeed = 20, .earlyExitRange = 30});
  chassis.moveToPoint(33.48, 61 , 2000, {}, false);
  pros::delay(100);

  ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
  chassis.moveToPoint(40.48, 34, 2000, {.forwards = false, .minSpeed = 200, .earlyExitRange = 3});
  pros::delay(700);
  intake.move(0);
}

void posRedRingRush() {
  _isAllianceColorBlue = false;

  chassis.moveToPoint(0, -16, 1000, {.forwards = false, .minSpeed = 20, .earlyExitRange = 2});
  chassis.swingToHeading(-36.43, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 20, .earlyExitRange = 30});
  chassis.moveToPose(11.24, -35.53, -35.30, 2000, {.forwards = false, .maxSpeed = 80, .minSpeed = 20, .earlyExitRange = 1});
  pros::delay(600);
  mogo.set_value(true);
  pros::delay(100);
  intake.move_relative(500, 200);
  chassis.turnToHeading(135, 750, {.minSpeed = 20, .earlyExitRange = 20});
  chassis.moveToPose(21.22, -45.43, 135, 1000, {}, false);
  rightDoinker.set_value(true);
  pros::delay(300);
  //chassis.moveToPoint(21.87, -48, 2000, {.minSpeed = 20}, false);
  chassis.swingToHeading(125, lemlib::DriveSide::LEFT, 700, {.minSpeed = 50, .earlyExitRange = 10});
  //chassis.swingToHeading(155, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 50}, false);
  chassis.turnToHeading(152, 500, {.minSpeed = 50, .earlyExitRange = 5});
  pros::delay(50);
  intake.move_relative(350, 200);
  chassis.moveToPoint(21.92, -47.18, 1000, {.maxSpeed = 80}, false);
  leftDoinker.set_value(true);
  pros::delay(400);
  //chassis.swingToHeading(130, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 50, .earlyExitRange = 10});
  intake.move_relative(-200, 200);
  chassis.moveToPoint(2.5, -19.11, 1000, {.forwards = false, .minSpeed = 20, .earlyExitRange = 2});
  chassis.swingToHeading(180, lemlib::DriveSide::LEFT, 700, {.minSpeed = 30, .earlyExitRange = 20});
  pros::delay(100);
  leftDoinker.set_value(false);
  rightDoinker.set_value(false);
  pros::delay(50);
  chassis.swingToHeading(225, lemlib::DriveSide::LEFT, 700, {.minSpeed = 20, .earlyExitRange = 20});
  intake.move(127);
  chassis.moveToPose(-16.20, -31.58, 200, 2000, {.minSpeed = 60});
  chassis.turnToHeading(98.72, 700, {.minSpeed = 20, .earlyExitRange = 40});
  chassis.moveToPoint(11.31, -32.00, 1000);
  chassis.turnToHeading(-60, 700, {.minSpeed = 20, .earlyExitRange = 30});
  //chassis.moveToPose(-4.48, 4.67, -72.92, 1500,  {.minSpeed = 60, .earlyExitRange = 3});
  chassis.moveToPose(-27.05, 9.66, -80.95, 2000, { .minSpeed = 70}, false);
  chassis.moveToPoint(-35, 10, 1000);
  //chassis.turnToHeading(40, 750, {}, false);
  //pros::delay(250);
  //mogo.set_value(false);
  //pros::delay(100);
  chassis.turnToHeading(180, 750, {.minSpeed=60});
  //chassis.moveToPoint(-27, -8, 1000, {.forwards = false, .minSpeed = 60});
  chassis.moveToPoint(-30, -35, 1000, {.minSpeed = 60});
  pros::delay(500);
  mogo.set_value(false);
  chassis.turnToHeading(-10, 750, {.direction = lemlib::AngularDirection::CCW_COUNTERCLOCKWISE, .maxSpeed = 80});
  //pros::delay(100);
  //chassis.moveToPoint(-19.49, 3.70, 1000, {.forwards = false, .minSpeed = 60,.earlyExitRange = 3});
  //rightDoinker.set_value(true);
}

void posBlueRingRush() {
  _isAllianceColorBlue = true;

  chassis.moveToPoint(0, -16, 1000, {.forwards = false, .minSpeed = 20, .earlyExitRange = 2});
  chassis.swingToHeading(36.43, lemlib::DriveSide::LEFT, 700, {.minSpeed = 20, .earlyExitRange = 30});
  chassis.moveToPose(-11.24, -35.53, 35.30, 2000, {.forwards = false, .maxSpeed = 80, .minSpeed = 20, .earlyExitRange = 1});

  pros::delay(600);
  mogo.set_value(true);
  pros::delay(100);

  intake.move_relative(500, 200);

  chassis.turnToHeading(-135, 750, {.minSpeed = 20, .earlyExitRange = 25});
  chassis.moveToPose(-21.22, -44.43, -135, 1000, {}, false);
  leftDoinker.set_value(true);
  pros::delay(300);

  chassis.swingToHeading(-125, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 50, .earlyExitRange = 10});

  chassis.turnToHeading(-152, 500, {.minSpeed = 50, .earlyExitRange = 5});
  pros::delay(50);
  intake.move_relative(350, 200);
  chassis.moveToPoint(-21.92, -47.18, 1000, {.maxSpeed = 80}, false);
  rightDoinker.set_value(true);
  pros::delay(400);
  //chassis.swingToHeading(130, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 50, .earlyExitRange = 10});
  intake.move_relative(-200, 200);
  chassis.moveToPoint(-2.5, -19.11, 1000, {.forwards = false, .minSpeed = 20, .earlyExitRange = 2});
  chassis.swingToHeading(-180, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 30, .earlyExitRange = 20});
  pros::delay(200);
  rightDoinker.set_value(false);
  leftDoinker.set_value(false);
  pros::delay(50);
  chassis.swingToHeading(-225, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 20, .earlyExitRange = 20});
  intake.move(127);
  chassis.moveToPose(16.20, -31.58, -200, 2000, {.minSpeed = 60});
  chassis.turnToHeading(-98.72, 700, {.minSpeed = 20, .earlyExitRange = 40});
  chassis.moveToPoint(-11.31, -32.00, 1000);
  chassis.turnToHeading(60, 700, {.minSpeed = 20, .earlyExitRange = 30});
  //chassis.moveToPose(-4.48, 4.67, -72.92, 1500,  {.minSpeed = 60, .earlyExitRange = 3});
  chassis.moveToPose(27.05, 9.66, 80.95, 2000, { .minSpeed = 70}, false);
  chassis.moveToPoint(35, 10, 1000, {.minSpeed = 100});
  //chassis.turnToHeading(40, 750, {}, false);
  //pros::delay(250);
  //mogo.set_value(false);
  //pros::delay(100);
  chassis.turnToHeading(-180, 750, {.minSpeed=60});
  //chassis.moveToPoint(-27, -8, 1000, {.forwards = false, .minSpeed = 60});
  chassis.moveToPoint(30, -34, 1000, {.minSpeed = 60});
  pros::delay(500);
  mogo.set_value(false);
  chassis.turnToHeading(10, 750, {.direction = lemlib::AngularDirection::CCW_COUNTERCLOCKWISE, .maxSpeed = 80});
  //pros::delay(100);
  //chassis.moveToPoint(-19.49, 3.70, 1000, {.forwards = false, .minSpeed = 60,.earlyExitRange = 3});
  //rightDoinker.set_value(true);
}

void negRedQuals(){
  _isAllianceColorBlue = false;
  chassis.moveToPoint(0, 10, 700);

  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);

  chassis.moveToPose(-1.51 , 10.82, 67, 1000);

  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPose(-34.91, -7.91, 59.66, 1500, {.forwards = false,.maxSpeed = 80/*, .maxSpeed = 90*/});
  pros::delay(1100); //750
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(-160.28, 750);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(-47, -19.86, 900/*, {.minSpeed = 5, .earlyExitRange = 3}*/); //-48.36
  pros::delay(100);
  intake.move(127);

  chassis.turnToHeading(-135, 500, {.minSpeed = 70, .earlyExitRange = 5});
  chassis.swingToHeading(-175, lemlib::DriveSide::LEFT, 500, {.minSpeed = 20, .earlyExitRange = 1});

  chassis.moveToPoint(-49.37, -30, 1000 ,{.minSpeed = 100});
  //chassis.swingToHeading(170, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 70, .earlyExitRange = 1});

  chassis.swingToHeading(145, lemlib::DriveSide::LEFT, 700, {.minSpeed = 127, .earlyExitRange = 10});
  chassis.turnToHeading(52.56, 600, {.minSpeed = 70, .earlyExitRange = 45});

  chassis.moveToPose(-33.48, -22.96, 52.56, 1000, {.minSpeed = 120, .earlyExitRange = 3});

  chassis.turnToHeading(135, 750);
  chassis.moveToPose(-0.91, -40.74, 125, 1000, {.minSpeed = 60}, false);
  //chassis.moveToPoint(-20, -45, 1000, {.minSpeed = 100});
  right_dt.move(80);
  left_dt.move(60);
  pros::delay(1500);
  left_dt.move(0);
  right_dt.move(0);
  chassis.moveToPoint(-1.91, -38.74, 1000, {.forwards = false});
  chassis.turnToHeading(317, 1000, {}, false);
  ladybrown.move_absolute(-800, 200);
  //chassis.moveToPoint(-34.87, -1.66, 2000, {.minSpeed = 600});
  left_dt.move(80);
  right_dt.move(80);
  pros::delay(900);
  left_dt.move(0);
  right_dt.move(0);
  ladybrown.move_absolute(-1000, 200);
}

void negRedElims(){
  _isAllianceColorBlue = false;
  chassis.moveToPoint(0, 10, 700);

  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  intake.move(127);

  chassis.moveToPose(-1.51 , 10.82, 67, 1000);

  pros::delay(500);
  intake.move(0);
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  chassis.moveToPose(-34.91, -7.91, 59.66, 1500, {.forwards = false,.maxSpeed = 80/*, .maxSpeed = 90*/});
  pros::delay(1100); //750
  intake.move(127);
  mogo.set_value(true);

  chassis.turnToHeading(-160.28, 750);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(-47, -19.86, 900/*, {.minSpeed = 5, .earlyExitRange = 3}*/); //-48.36
  pros::delay(100);
  intake.move(127);

  chassis.turnToHeading(-135, 500, {.minSpeed = 70, .earlyExitRange = 5});
  chassis.swingToHeading(-175, lemlib::DriveSide::LEFT, 500, {.minSpeed = 20, .earlyExitRange = 1});

  chassis.moveToPoint(-49.37, -30, 1000 ,{.minSpeed = 100});
  //chassis.swingToHeading(170, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 70, .earlyExitRange = 1});

  chassis.swingToHeading(145, lemlib::DriveSide::LEFT, 700, {.minSpeed = 127, .earlyExitRange = 10});
  chassis.turnToHeading(45, 600, {.minSpeed = 70, .earlyExitRange = 45});

  chassis.moveToPose(-33.48, -22.96, 45, 1000, {.minSpeed = 120, .earlyExitRange = 3});

  chassis.turnToHeading(135, 750);
  chassis.moveToPose(-0.91, -40.74, 125, 1000, {.minSpeed = 60}, false);
  //chassis.moveToPoint(-20, -45, 1000, {.minSpeed = 100});
  right_dt.move(80);
  left_dt.move(60);
  pros::delay(1500);
  left_dt.move(0);
  right_dt.move(0);
  chassis.moveToPoint(-1.91, -38.74, 1000, {.forwards = false});
  chassis.turnToHeading(317, 1000, {}, false);
  
  chassis.moveToPoint(-10, 20, 3000);
}

void negBlueElims () {
  _isAllianceColorBlue = true;
  //moves towards aws
  chassis.moveToPoint(0, 8.75, 700);
  //primes ladybrown
  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  // loads preload into ladybrown
  intake.move(127);
  //moves to a specific angel and point getting ready to score on aws
  chassis.moveToPose(1.51 , 10.82, -67, 1000);

  pros::delay(500);
  intake.move(0);
  //scores aws
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  //goes to mogo
  chassis.moveToPose(34.91, -7.91, -60, 1500, {.forwards = false,.maxSpeed = 80/*, .maxSpeed = 90*/});
  pros::delay(1100); //750
  //spins intake
  intake.move(127);
  //clamps mogo
  mogo.set_value(true);
  //turns towards ring stack
  chassis.turnToHeading(160.28, 750);
  //resets ladybrown
  ladybrown.move_absolute(0, 200);
  //moves to ring stack
  chassis.moveToPoint(47, -19.86, 900/*, {.minSpeed = 5, .earlyExitRange = 3}*/); //-48.36
  pros::delay(100);
  intake.move(127);
  //turns towards rings at a sharper agnle
  chassis.turnToHeading(135, 500 , {.minSpeed = 70, .earlyExitRange = 5});
  //swerws and picks up middle rings
  chassis.swingToHeading(175, lemlib::DriveSide::RIGHT, 500 /*, {.minSpeed = 20, .earlyExitRange = 1}*/);
  //moves forward pick up for rings 
  chassis.moveToPoint(47.75, -30, 1000);

  pros::delay(500);
  intake.move(0);
  //chassis.swingToHeading(170, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 70, .earlyExitRange = 1});
  
  chassis.swingToHeading(-145, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 127, .earlyExitRange = 10});
  chassis.moveToPose(48,-40,-57.61,1000);
  intake.move(127);
  chassis.moveToPoint(26,-26,1000, {.minSpeed = 80});
  chassis.turnToHeading(-135,750);
  //chassis.moveToPose(-3.7,-43,-129, 2000);
  chassis.moveToPose(-4,-44.5, -135, 1000, {.minSpeed = 70});
  chassis.moveToPoint(-6,-46.5, 1000, {.minSpeed = 80});
  pros::delay(2000);
  intake.move(0);
  chassis.moveToPose(5, 18, 0, 5000, {.minSpeed=80});
  
}

void negBlueQuals () {
  _isAllianceColorBlue = true;
  //moves towards aws
  chassis.moveToPoint(0, 8.75, 700);
  //primes ladybrown
  ladybrown.move_absolute(-145, 200);
  pros::delay(200);
  // loads preload into ladybrown
  intake.move(127);
  //moves to a specific angel and point getting ready to score on aws
  chassis.moveToPose(1.51 , 10.82, -67, 1000);

  pros::delay(500);
  intake.move(0);
  //scores aws
  ladybrown.move_relative(-1400, 1000);
  pros::delay(400);
  //goes to mogo
  chassis.moveToPose(34.91, -7.91, -60, 1500, {.forwards = false,.maxSpeed = 80/*, .maxSpeed = 90*/});
  pros::delay(1100); //750
  //spins intake
  intake.move(127);
  //clamps mogo
  mogo.set_value(true);
  //turns towards ring stack
  chassis.turnToHeading(160.28, 750);
  //resets ladybrown
  ladybrown.move_absolute(0, 200);
  //moves to ring stack
  chassis.moveToPoint(47, -19.86, 900/*, {.minSpeed = 5, .earlyExitRange = 3}*/); //-48.36
  pros::delay(100);
  intake.move(127);
  //turns towards rings at a sharper agnle
  chassis.turnToHeading(135, 500 , {.minSpeed = 70, .earlyExitRange = 5});
  //swerws and picks up middle rings
  chassis.swingToHeading(175, lemlib::DriveSide::RIGHT, 500 /*, {.minSpeed = 20, .earlyExitRange = 1}*/);
  //moves forward pick up for rings 
  chassis.moveToPoint(47.75, -30, 1000);

  pros::delay(500);
  intake.move(0);
  //chassis.swingToHeading(170, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 70, .earlyExitRange = 1});
  
  chassis.swingToHeading(-145, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 127, .earlyExitRange = 10});
  chassis.moveToPose(48,-40,-57.61,1000);
  intake.move(127);
  chassis.moveToPoint(26,-26,1000, {.minSpeed = 80});
  chassis.turnToHeading(-135,750);
  //chassis.moveToPose(-3.7,-43,-129, 2000);
  chassis.moveToPose(-4,-44.5, -135, 1000, {.minSpeed = 70});
  chassis.moveToPoint(-6,-46.5, 1000, {.minSpeed = 80});
  pros::delay(1500);
  chassis.moveToPose(37, 5, 45, 5000, {.minSpeed=80});
  ladybrown.move_absolute(-1000, 200);
  //intake.move(0);

}


void posRed() {
  //sets color to red
  _isAllianceColorBlue = false;
  //moves forward to the correct position for mogo clamp
  chassis.moveToPoint(0, -16, 1000, {.forwards = false, .minSpeed = 20, .earlyExitRange = 2});
  //swing to the correct angle
  chassis.swingToHeading(-36.43, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 20, .earlyExitRange = 30});
  //moves to the mogo 
  chassis.moveToPose(11.24, -35.53, -35.30, 2000, {.forwards = false, .maxSpeed = 80, .minSpeed = 20, .earlyExitRange = 1});
  pros::delay(600);
  //clamps mogo                                                                                                         
  mogo.set_value(true);
  pros::delay(100);
  //intake.move_relative(500, 200);
  //turns intake on to score on preload
  intake.move(127);
  //moves to face ring
  chassis.turnToHeading(-90, 500);
  //moves to pick up ring
  chassis.moveToPoint(-20, -30, 1000);
  pros::delay(200);
  //turns to face ladder
  chassis.turnToHeading(-180, 500);
  //moves to close to the ladder
  chassis.moveToPoint(8.5, -30, 2000);
  //turns to face ladder
  chassis.turnToHeading(-230, 500);
  pros::delay(700);
  //turns ladybrown to hit ladder
  ladybrown.move_absolute(-1100, 200);
  //ends at 8 seconds
}
//function for positive blue, clamps a mogo, picks up a ring, and touches ladder
void posBlue() {
  _isAllianceColorBlue = true;
  chassis.moveToPoint(0, -16, 1000, {.forwards = false, .minSpeed = 20, .earlyExitRange = 2});
  chassis.swingToHeading(36.43, lemlib::DriveSide::LEFT, 700, {.minSpeed = 20, .earlyExitRange = 30});
  chassis.moveToPose(-11.24, -35.53, 35.30, 2000, {.forwards = false, .maxSpeed = 80, .minSpeed = 20, .earlyExitRange = 1});
  pros::delay(600);
  mogo.set_value(true);
  pros::delay(100);
  //intake.move_relative(500, 200);
  intake.move(127);
  chassis.turnToHeading(90, 500);
  chassis.moveToPoint(20, -30, 1000);
  pros::delay(200);
  chassis.turnToHeading(180, 500);
  chassis.moveToPoint(-8.5, -30, 2000);
  chassis.turnToHeading(230, 500);
  pros::delay(700);
  ladybrown.move_absolute(-1100, 200);
}
//litearly just goes forward cause lwk machina a bum ahh team like who even are you (JK ILY SO MUCH PARTHIV)
void machinaAlliance() {
  pros::delay(10000);
  chassis.moveToPoint(0, -20, 1000, {.forwards = false});
}

void initialize() {
	pros::lcd::initialize();
  //selector.focus();
  chassis.calibrate();
	pros::Task pos(&PositionTracker);	
  pros::Task ColorSort(&wrapHandleConveyor);
	left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
	right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
	ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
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
    //selector.run_auton();
    //fourStackRedAWP();
    //mogoRedAWP();
    //fourStackBlueAWP();
    //AutonSkills();
    //mogoRedAWP();
    //redSoloAWP();
    //positiveRed();
    //positiveBlue();
    //machinaAlliance();
    //redSoloAWP();
    //blueSoloAWP();
    //blueSoloAWP();
    //chassis.moveToPoint(0, -48, 10000, {.forwards = false});
    ///chassis.moveToPose(0, 24, 0, 10000);
    //newRedSoloAWP();
    //chassis.turnToHeading(45, 100000);
    //negRedQuals();
    simpleBlueAwp();;
    //simpleBlueAwp();
}

void opcontrol() {
ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
pros::Task  LB(&LBtask);
pros::Task ColorSort(&wrapHandleConveyor);
	while (true) {
        handleDoinkerCommands();
        handleIntakeCommands();
	      handleMogoCommands();
        handleDriveCommands();
        handleAllianceColorToggle();
		pros::delay(20);
	}
}
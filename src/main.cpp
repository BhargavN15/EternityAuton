#include "main.h"
#include "pros/device.hpp"
#include "pros/distance.hpp"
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
#include "robodash/views/console.hpp"
#include <cmath>

pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::MotorGroup left_dt({-11, -12, 13}, pros::MotorGearset::blue);    // Creates a motor group with forwards ports 1 & 3 and reversed port 2
pros::MotorGroup right_dt({20, 19, -18}, pros::MotorGearset::blue);  // Creates a motor group with forwards port 5 and reversed ports 4 & 6
pros::Motor intake(17, pros::MotorGearset::blue);
pros::MotorGroup ladybrown({-15, 16});
pros::adi::DigitalOut mogo('A');
pros::adi::DigitalOut doinker('C');
pros::Optical intakeOptical(1);
pros::Distance distance1(9);
pros::Distance distance2(1);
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
lemlib::TrackingWheel horizontalTrackingWheel(&horizontalEnc, lemlib::Omniwheel::ADJ_NEW_2, -1);
lemlib::TrackingWheel verticalTrackingWheel(&verticalEnc, lemlib::Omniwheel::ADJ_NEW_2 , -0.5);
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
                                              500, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);


// angular PID controller
lemlib::ControllerSettings angular_controller(4.5, // proportional gain (kP)
                                              1.5, // integral gain (kI)
                                              28.5, // derivative gain (kD)
                                              1.0167, // anti windup
                                              0.05, // small error range, in degrees
                                              50, // small error range timeout, in milliseconds
                                              0.5, // large error range, in degrees
                                              500, // large error range timeout, in milliseconds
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

rd::Console console;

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
double kp = 0.5;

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
        intake.move_velocity(0);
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
      doinker.set_value(true);
      _isDoinkerEngaged = true;
    } else {
      doinker.set_value(false);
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
  const float RED_MAX = 80; // maximum hue red could be detected as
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
  int min = 670; // minimum hook remainder
  int max = 870; // maximum hook remainder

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
      intake.move_absolute(intakePosition + HOOK_CYCLE - remainder + 130, 200);

      // wait for it to reach the stop position
      while (intake.get_actual_velocity() > 0) {
          pros::delay(2);
      }

      // restart conveyor after 500 milliseconds to allow the ring to fly out
      pros::delay(500);
      intake.move_velocity(400);
	}
  }
}

void wrapHandleConveyor() {
	while (true) {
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


float wallDistance (bool left) {
if (left) {
    float distancemm = distance2.get();
    pros::lcd::print(4, "Raw Distance: %f", distancemm); // Use %f for float
    float distanceIn = distancemm / 25.4 + 6.25;
    pros::lcd::print(5, "Distance: %f", distanceIn); // Use %f for float
    return distanceIn;
  } else {
  float distancemm = distance1.get();
  pros::lcd::print(4, "Raw Distance: %d", distancemm);
  float distanceIn = distancemm / 25.4 + 6.25;
  pros::lcd::print(5, "Distance: %d", distanceIn);
  return distanceIn;
  }
}


void AutonSkills() {
  left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
  right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
  //initial setup
  ladybrown.set_zero_position(0, 200);
  chassis.setPose(0,9.25,0);
  mogo.set_value(false);
  //scoring first wall stake ring
  intake.move(127);
  pros::delay(500);
  //setting up for mogo
  chassis.moveToPoint(0, 12, 500,{.minSpeed=80});
  //turning and clamping to mogo
  chassis.turnToHeading(-110,600,{},false);
  chassis.moveToPoint(22, 24, 1000,{.forwards=false});
  pros::delay(700);
  mogo.set_value(true);
    //collecting 1st ring
  chassis.turnToHeading(0,500,{});
  chassis.moveToPoint(25, 46,  500,{.minSpeed=100,.earlyExitRange=7});
  //collecting 2nd ring
  chassis.turnToHeading(30, 500,{.earlyExitRange=7});
  chassis.moveToPoint(48, 96, 1000,{.minSpeed=100});
  //setting up for wall stake
  pros::delay(1200);
  ladybrown.move_relative(-143, 110);
  pros::delay(200);
  chassis.moveToPose(40, 72, 45,1800,{.forwards=false,.lead=0.2,.minSpeed=80,.earlyExitRange=1});
  pros::delay(1000);
  intake.move_velocity(0);
  //raising ladybrown for faster wall stake
  ladybrown.move_absolute(-900, 110);
  chassis.turnToHeading(90,500,{},false);
  intake.move_velocity(600);
  //resetting position with distance sensor
  chassis.setPose(chassis.getPose().x,wallDistance(false),chassis.getPose().theta);
  //scoring on wall stake
  chassis.moveToPose(72, 72, 90, 1500, {.maxSpeed=80},false);
  ladybrown.move_absolute(-900, 110);
  //collecting rings 3,4 and 5
  chassis.moveToPoint(48, 72, 800, {.forwards=false,.minSpeed=100,.earlyExitRange=3});
  intake.move_velocity(600);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPose(46, 15, 180, 2500,{.maxSpeed=80},false);
  //collecting 6th ring
  chassis.turnToHeading(50,500);
  chassis.moveToPoint(60, 24,  700);
  //placing mogo into corner
  chassis.turnToHeading(-11,500);
  chassis.moveToPoint(60, 15, 1000, {.forwards=false,.minSpeed=100},false);
  mogo.set_value(false);

  //collecting ring for AWS
  chassis.moveToPose(47, 120, 0, 2500, {.lead=0.4,.earlyExitRange=3});
  ladybrown.move_absolute(-143, 400);
  chassis.turnToHeading(0,500,{},false);
  //resetting position with distance sensor
  chassis.setPose(70-wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
  //clamping onto 2nd mogo
  chassis.moveToPose(24, 132, 115, 2000, {.forwards=false,.earlyExitRange=2});
  pros::delay(1500);
  mogo.set_value(true);
  //clearing corner to place mogo 
  chassis.turnToHeading(80,500);
  doinker.set_value(true);
  pros::delay(100);
  chassis.moveToPose(53, 135, 81, 1000, {.minSpeed=80,.earlyExitRange=1},false);
  intake.move_velocity(0);
  chassis.turnToHeading(150, 1000,{},false);
  doinker.set_value(false);
  ladybrown.move_absolute(-600, 110);
  chassis.turnToHeading(225, 500,{}); 
  //placing mogo in corner
  chassis.moveToPoint(62, 134, 700, {.forwards=false,.minSpeed=100,.earlyExitRange=3},false);
  mogo.set_value(false);
  //setting up for 3rd mogo
  chassis.moveToPose(48, 120, 225, 1500, {.minSpeed=80,.earlyExitRange=1});
  chassis.turnToHeading(90, 500,{});
  chassis.moveToPose(0, 120, 90, 1800, {.forwards=false,.maxSpeed=90,.earlyExitRange=3});
  intake.move_velocity(-600);
  //clamping onto 3rd mogo
  pros::delay(1350);
  mogo.set_value(true);
  //scoring on AWS
  chassis.turnToHeading(0, 500,{},false);
  intake.move_velocity(0);
  //resetting position with distance sensor
  chassis.setPose(72-wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
  chassis.moveToPose(0, 144, 0, 1200, {.maxSpeed=50,.earlyExitRange=1},false);

  
  chassis.moveToPose (0,chassis.getPose().y-7,chassis.getPose().theta,1500,{.forwards=false,.minSpeed =80});
  pros::delay(800);
  ladybrown.move_absolute(-1400, 200);
  //delay so robot doesn't move when the LB is
  while (ladybrown.get_actual_velocity()>20) {
    pros::delay(2);
  }
  
  //collecting 1st ring
  chassis.moveToPose(0, 120, 0, 1000, {.forwards=false, .minSpeed=100, .earlyExitRange=3});
  ladybrown.move_absolute(0, 400);
  chassis.turnToHeading(135, 1000,{});
  intake.move_velocity(600);
  chassis.moveToPose(24, 96, 135, 1500, {.maxSpeed=70});
  //setting up for going under ladder
  chassis.turnToHeading(225, 1000,{});
  //going under ladder and collecting 2nd, 3rd and 4th rings
  chassis.moveToPose(-24, 48, 225, 2500,{.maxSpeed=80,.minSpeed=70,.earlyExitRange=3});
  intake.move_velocity(0);
  pros::delay(1500);
  intake.move_velocity(600);
  chassis.moveToPose(-48, 24, 225, 1500,{.earlyExitRange=3});
  //collecting 5th ring
  chassis.turnToHeading(180, 500,{},false);
  //resetting position with distance sensor
  chassis.setPose(-72+wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
  chassis.moveToPoint(-48, 18, 2000,{.minSpeed=70,.earlyExitRange=5});
  //collecting 6th ring
  chassis.turnToHeading(-55,500);
  chassis.moveToPoint(-60, 24,  700);
  //placing mogo into corner
  chassis.turnToHeading(11,500);
  chassis.moveToPoint(-60, 16, 1500, {.forwards=false,.minSpeed=100,.earlyExitRange=1},false);
  mogo.set_value(false);

//collecting ring for WS
  ladybrown.move_absolute(-143, 400);
  chassis.moveToPoint(-48, 48, 2000,{.minSpeed=100});
  chassis.turnToHeading(-30,500);
//clamping 4th mogo
chassis.moveToPoint(-24,24,3500,{.forwards=false,.minSpeed=60,.earlyExitRange=1});
  pros::delay(1000);
  mogo.set_value(true);
  pros::delay(200);
  intake.move_velocity(0);
//setting up for WS
  chassis.moveToPoint(-46, 72, 2000,{.maxSpeed=80,.earlyExitRange=4});
  ladybrown.move_absolute(-900, 100);
  chassis.turnToHeading(-90, 700,{},false);
  intake.move_velocity(600);
  //resetting postion using distance sensors
  chassis.setPose(chassis.getPose().x,wallDistance(true),chassis.getPose().theta);
  //scoring on WS
  chassis.moveToPose(-72, 72, 90, 1500, {.maxSpeed=80},false);
  ladybrown.move_absolute(-900, 110);
  //setting up for 2nd, 3rd and 4th rings
  pros::delay(200);
  intake.move_velocity(600);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(-48,72,  2000, {.forwards=false,.earlyExitRange=3},false);
  chassis.turnToHeading(0,1000);
  //collecting 2nd ring
  chassis.moveToPose(-48, 96, 0, 2000, {.minSpeed=100,.earlyExitRange=1},false);
  //resetting position using distance sensor
  chassis.setPose(-72+wallDistance(true),chassis.getPose().y,chassis.getPose().theta);
  pros::delay(200);
  //collecting 3rd ring
  chassis.turnToHeading(90, 700,{},false);
  //resetting position using distance sensor
  chassis.setPose(chassis.getPose().x,144-wallDistance(true),chassis.getPose().theta);
  chassis.moveToPose(-24, 96, 90, 1500, {},false);
  //collecting 4th and 5th rings
  chassis.turnToHeading(-45, 700,{});
  chassis.moveToPose(-48, 132, 0, 2000, {.lead=0.4,.minSpeed=80,.earlyExitRange=5});
  //collecting 6th ring
  chassis.moveToPose(-44, 120, -20, 1500, {.forwards=false,.minSpeed=100,.earlyExitRange=3});
  chassis.turnToHeading(-90, 700,{.earlyExitRange=5});
  chassis.moveToPose(-60,120, -90, 500, {.minSpeed=100,.earlyExitRange=3});
  //putting mogo into corner
  chassis.moveToPose(-72,144,135,1500,{.forwards=false});
  //hanging
  chassis.moveToPose(-24,96,135,1000);
  chassis.turnToHeading(315,1000);
  chassis.moveToPose(0,72,315,1000,{.forwards=false});
}

void secondPart() {
  chassis.setPose(0,120,0);
  mogo.set_value(true);
  pros::delay(200);


  chassis.turnToHeading(135, 1000,{});
  intake.move_velocity(600);
  chassis.moveToPose(24, 96, 135, 1500, {.maxSpeed=70});
  chassis.turnToHeading(225, 1000,{});
  chassis.moveToPose(-24, 48, 225, 2500,{.maxSpeed=80,.minSpeed=70,.earlyExitRange=3});
  intake.move_velocity(0);
  pros::delay(1500);
  intake.move_velocity(600);
  chassis.moveToPose(-48, 24, 225, 1500,{.earlyExitRange=3});
  chassis.turnToHeading(180, 500,{},false);
  chassis.setPose(-72+wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
  chassis.moveToPoint(-48, 18, 2000,{.minSpeed=70,.earlyExitRange=5});
  chassis.turnToHeading(-55,500);

  chassis.moveToPoint(-60, 24,  700);
  chassis.turnToHeading(11,500);
  chassis.moveToPoint(-60, 16, 1500, {.forwards=false,.minSpeed=100,.earlyExitRange=1},false);
  mogo.set_value(false);
  
  ladybrown.move_absolute(-143, 400);
  chassis.moveToPoint(-48, 48, 2000,{.minSpeed=100});
  chassis.turnToHeading(-30,500);
//chassis.moveToPose(-24, 24,-25, 3500,{.forwards=false,.minSpeed=60,.earlyExitRange=1});
chassis.moveToPoint(-24,24,3500,{.forwards=false,.minSpeed=60,.earlyExitRange=1});
  pros::delay(1000);
  mogo.set_value(true);
  pros::delay(200);
  intake.move_velocity(0);
  chassis.moveToPoint(-46, 72, 2000,{.maxSpeed=80,.earlyExitRange=4});
  ladybrown.move_absolute(-900, 100);
  chassis.turnToHeading(-90, 700,{},false);
  intake.move_velocity(600);
  chassis.setPose(chassis.getPose().x,wallDistance(true),chassis.getPose().theta);
  
  chassis.moveToPose(-72, 72, 90, 1500, {.maxSpeed=80},false);
  ladybrown.move_absolute(-900, 110);

  pros::delay(200);
  intake.move_velocity(600);
  ladybrown.move_absolute(0, 200);
  chassis.moveToPoint(-48,72,  2000, {.forwards=false,.earlyExitRange=3},false);
  chassis.turnToHeading(0,1000);

  chassis.moveToPose(-48, 96, 0, 2000, {.minSpeed=100,.earlyExitRange=1},false);
  chassis.setPose(-72+wallDistance(true),chassis.getPose().y,chassis.getPose().theta);
  pros::delay(200);
  chassis.turnToHeading(90, 700,{},false);
  chassis.setPose(chassis.getPose().x,144-wallDistance(true),chassis.getPose().theta);
  chassis.moveToPose(-24, 96, 90, 1500, {},false);
  chassis.turnToHeading(-45, 700,{});
  //chassis.moveToPose(-48, 120, -45, 1500, {.minSpeed=100,.earlyExitRange=7});
  //chassis.turnToHeading(0, 700,{.earlyExitRange=10});
  //chassis.moveToPose(-48, chassis.getPose().y+12, 0, 2000, {.minSpeed=100,.earlyExitRange=1});
  chassis.moveToPose(-48, 132, 0, 2000, {.lead=0.4,.minSpeed=80,.earlyExitRange=5});
  
  //chassis.moveToPose(-48, 120, -45, 1500, {.minSpeed=100,.earlyExitRange=5});
  //pros::delay(200);
  //chassis.turnToHeading(0, 700,{.earlyExitRange=5});
  //chassis.moveToPose(-48, chassis.getPose().y+12, 0, 2000, {.minSpeed=100,.earlyExitRange=1});
  //chassis.moveToPose(-48, 120, -45, 1500, {.forwards=false,.minSpeed=70},false);
  chassis.moveToPose(-44, 120, -20, 1500, {.forwards=false,.minSpeed=100,.earlyExitRange=3});
  chassis.turnToHeading(-90, 700,{.earlyExitRange=5});
  chassis.moveToPose(-60,120, -90, 500, {.minSpeed=100,.earlyExitRange=3});
//chassis.moveToPose(-58, 96, -20, 1500, {.forwards=false,.minSpeed=70,.earlyExitRange=1},false);
  //chassis.turnToHeading(-20, 700,{},false);

  chassis.moveToPose(-72,144,135,1500,{.forwards=false});
  /*
  doinker.set_value(true);
  chassis.moveToPose(-62, 127, -11, 2000, {.minSpeed=100,.earlyExitRange=1});
  chassis.turnToHeading(90, 700,{},false);
  doinker.set_value(false);
  chassis.turnToHeading(135, 700,{},false);
  left_dt.move_velocity(-600);
  right_dt.move_velocity(-600);
  pros::delay(500);
  left_dt.move(0);
  right_dt.move(0);
  mogo.set_value(false);
  /*
  ladybrown.move_absolute(-1500, 600);
  chassis.moveToPose(-24, 96, 135, 2000, {.minSpeed=70,.earlyExitRange=4});
  chassis.turnToHeading(-45, 700,{.earlyExitRange=5});
  chassis.moveToPose(0, 72, -45, 1000, {.forwards=false,.minSpeed=100,.earlyExitRange=1});
  ladybrown.move_absolute(0, 600);
  /*
  chassis.setPose(-48, 72, -90);
  mogo.set_value(true);
  pros::delay(200);
  intake.move_velocity(600);
  ladybrown.move_absolute(0, 200);
  chassis.turnToHeading(0, 700,{});
  chassis.moveToPose(-48, 96, 0, 2000, {.minSpeed=100,.earlyExitRange=1},false);
  chassis.setPose(-72+wallDistance(true),chassis.getPose().y,chassis.getPose().theta);
  pros::delay(200);
  chassis.turnToHeading(90, 700,{},false);
  chassis.setPose(chassis.getPose().x,144-wallDistance(true),chassis.getPose().theta);
  chassis.moveToPose(-24, 96, 90, 1500, {},false);
  chassis.turnToHeading(-45, 700,{});
  //chassis.moveToPose(-48, 120, -45, 1500, {.minSpeed=100,.earlyExitRange=7});
  //chassis.turnToHeading(0, 700,{.earlyExitRange=10});
  //chassis.moveToPose(-48, chassis.getPose().y+12, 0, 2000, {.minSpeed=100,.earlyExitRange=1});
  chassis.moveToPose(-48, 132, 0, 4000, {.lead=0.4,.minSpeed=80,.earlyExitRange=3});
  
  //chassis.moveToPose(-48, 120, -45, 1500, {.minSpeed=100,.earlyExitRange=5});
  //pros::delay(200);
  //chassis.turnToHeading(0, 700,{.earlyExitRange=5});
  //chassis.moveToPose(-48, chassis.getPose().y+12, 0, 2000, {.minSpeed=100,.earlyExitRange=1});
  //chassis.moveToPose(-48, 120, -45, 1500, {.forwards=false,.minSpeed=70},false);
  chassis.moveToPose(-44, 120, -20, 1500, {.forwards=false,.minSpeed=100,.earlyExitRange=3});
  chassis.turnToHeading(-90, 700,{.earlyExitRange=5});
  chassis.moveToPose(chassis.getPose().x-6, 120, -90, 1500, {.minSpeed=100,.earlyExitRange=3});
  chassis.moveToPose(-58, 96, -20, 1500, {.forwards=false,.minSpeed=70,.earlyExitRange=1},false);
  //chassis.turnToHeading(-20, 700,{},false);
  intake.move_velocity(0);

  doinker.set_value(true);
  chassis.moveToPose(-62, 127, -11, 2000, {.minSpeed=100,.earlyExitRange=1});
  chassis.turnToHeading(90, 700,{},false);
  doinker.set_value(false);
  chassis.turnToHeading(135, 700,{},false);
  left_dt.move_velocity(-600);
  right_dt.move_velocity(-600);
  pros::delay(500);
  left_dt.move(0);
  right_dt.move(0);
  mogo.set_value(false);
  ladybrown.move_absolute(-1500, 600);
  chassis.moveToPose(-24, 96, 135, 2000, {.minSpeed=70,.earlyExitRange=4});
  chassis.turnToHeading(-45, 700,{.earlyExitRange=5});
  chassis.moveToPose(0, 72, -45, 1000, {.forwards=false,.minSpeed=100,.earlyExitRange=1});
  ladybrown.move_absolute(0, 600);
  //chassis.turnToHeading(-165, 700,{},false);
  /*
  chassis.turnToHeading(-20, 700,{},false);
  intake.move_velocity(0);
  chassis.moveToPose(-60, 96, -20, 1500, {.forwards=false,.minSpeed=70,.earlyExitRange=1},false);
  doinker.set_value(true);
  chassis.moveToPose(-66, 120, -20, 1500, {.minSpeed=70,.earlyExitRange=1});
  */
}

void AWStesting() {
  //chassis.turnToHeading(90, 500);
}
// path file name is "example.txt".
// "." is replaced with "_" to overcome c++ limitations

void initialize() {
	pros::lcd::initialize();
  //selector.focus();
  chassis.calibrate();
	pros::Task pos(&PositionTracker);	
  pros::Task ColorSort(&wrapHandleConveyor);
  left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
  right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
	ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
}

void disabled() {
  left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
	right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_COAST);
	ladybrown.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
}

void competition_initialize() {
}

void autonomous() {
  //redSoloAWP();
AutonSkills();
  //AWStesting();
 //econdPart();
  //chassis.moveToPoint(0, 72, 1000);
  //newAuto();
}

void opcontrol() {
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
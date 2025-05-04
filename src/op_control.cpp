#include "op_control.hpp"
#include "main.h"
#include "pros/llemu.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "setup.hpp"

bool _isMogoEngaged = false;

/*bool isMogoCentered() {
  if (mogoRight.get_distance() < 5 && mogoLeft.get_distance() < 5) {
    return true;
  } else {
    return false;
  }
}

void autoClamp() {
  while (true) {
    if (isMogoCentered()) {
      mogo.set_value(true);
      _isMogoEngaged = true;
      break;
    }
  }
} 


void engageAutoClamp() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
    pros::Task clamp(&autoClamp);
  }
}*/

bool _isMogoEngaged = false;

/*
bool isMogoCentered() {
  if (mogoRight.get_distance() < 5 && mogoLeft.get_distance() < 5) {
    return true;
  } else {
    return false;
  }
}

void autoClamp() {
  while (true) {
    if (isMogoCentered()) {
      mogo.set_value(true);
      _isMogoEngaged = true;
      break;
    }
  }
} 


void engageAutoClamp() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
    pros::Task clamp(&autoClamp);
  }
}
*/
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
/*
void handleDriveCommands() {
	handleArcade();
	//handleTank();
}
*/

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
    
    /*if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)){
      intake.move(-128);
    }
    else if (intake_on){
      intake.move(127);
    }
    else {
      intake.move(0);
    }*/
}



const int numStates = 2;

int states[numStates] = {0, -250};
int descorePos = -1150;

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
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
        ladybrown.move(-127);
        intake.move_velocity(0);
        intake_on = false;
        manualControl = true;
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_X)) {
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


void wrapHandleLbCommands() {
    while (true) {
        handleLbCommands();
        pros::delay(20); 
    }
}

bool _isDoinkerEngaged = false;
void handleDoinkerCommands() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
    if (_isDoinkerEngaged == false) {
      leftDoinker.set_value(true);
      _isDoinkerEngaged = true;
    } else {
      leftDoinker.set_value(false);
      _isDoinkerEngaged = false;
    }
  }
}

bool _isOtherDoinkerEngaged = false;
void handleOtherDoinkerCommands() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
    if (_isOtherDoinkerEngaged == false) {
      rightDoinker.set_value(true);
      _isOtherDoinkerEngaged = true;
    } else {
      rightDoinker.set_value(false);
      _isOtherDoinkerEngaged = false;
    }
  }
}

bool doinkerMogoEngaged = false;
void doinkerMogoClamp() {
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1) && master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
      if (doinkerMogoEngaged == false) {
        doinkerMogo.set_value(true);
        doinkerMogoEngaged = true;
      } else {
        doinkerMogo.set_value(false);
        doinkerMogoEngaged = false;
      }
  }
}



void handleMogoCommands() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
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


void handleAllianceColorToggle() {
  if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
    _isAllianceColorBlue = !_isAllianceColorBlue;
    pros::lcd::print(6, "Discarding %s rings",
                     _isAllianceColorBlue ? "red" : "blue");
  }
  master.print( 0,0, "Color Sort %s", _isAllianceColorBlue ? "BLUE" : "RED!");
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

const int HOOK_CYCLE = 1677 / 3; // note this isn't completely accurate as the hooks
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
    pros::lcd::print(5, "NHC: %D", getNextHookCycle());

    if (shouldRingBeDiscarded) { //if the ring should be discarded...
      // we calculate how far the hook is from the position we want it to be for color sort
      std::int32_t remainder = intakePosition % HOOK_CYCLE;

      // move conveyor to stop position
      intake_on = false;
      //intake.move(0);
      intake.move_absolute(intakePosition + HOOK_CYCLE - remainder + 150, 600);
      intake_on = true;
      pros::delay(10);
      // wait for it to reach the stop position
      while (intake.get_actual_velocity() > 0) {
          pros::delay(2);
      }

      // restart conveyor after 500 milliseconds to allow the ring to fly out
      pros::delay(400);
      intake.move(127);
      intake_on = true;
	  }
  }
}


bool isRingDetected() {
  if (intakeDistance_1.get_distance() < 50 || intakeDistance_2.get_distance() < 50) {
    return true;
  } else{
    return false;
  }
}

int ringDistance_1() {
  return intakeDistance_1.get();
} 

int ringDistance_2() {
  return intakeDistance_2.get();
} 

void handleConveyor2() {
  intakeOptical.set_led_pwm(100);

  if (intake.get_actual_velocity() <= 0) {
    return;
  }



  int PROXIMITY_THRESHOLD = 150;

  // we create variables for the current proximity and hue
  // readings from the optical sensor so we can use them 
  // later to check if a ring is there

  int currentProximity = intakeOptical.get_proximity();
  double currentHue = intakeOptical.get_hue();

  if (
    (isRingBlue(currentHue) || isRingRed(currentHue)) && // are we detecting red or blue
    currentProximity > PROXIMITY_THRESHOLD /* is ring within proximity */) { 
  
      // checks whether or not the color we detected need to be discarded
      bool shouldRingBeDiscarded = _isAllianceColorBlue && isRingRed(currentHue) ||
                                   !_isAllianceColorBlue && isRingBlue(currentHue);
  
      pros::lcd::print(4, "P:%d,H:%f,D:%d", currentProximity, currentHue, shouldRingBeDiscarded ? 1 : 0);

      
      if (shouldRingBeDiscarded) {
        while (intakeDistance_1.get() > 100 || intakeDistance_2.get() > 100) {
          pros::delay(5);
        }
        pros::lcd::print(6, "ring detected");
        while (intakeDistance_1.get() < 100 || intakeDistance_2.get() < 100) {
          pros::delay(5);
        }
        //pros::lcd::print(7, "ring passed, %d", intakeDistance.get());
        intake.move(0);
        pros::delay(100);
        intake.move(600);
        //intake.move(127);
      }

  }

}

void wrapHandleConveyor() {
	while (true) {
		//handleConveyor1();
    handleConveyor2();
		pros::delay(10);
	}
}

void neelDrive() {
  handleArcade();
}

void garyDrive() {
  handleTank();
}

void rumble() {
  for (int i = 60; i > 0; i--) {
    if (i == 10) {
      master.rumble("--");
    }
    pros::delay (1000);
  }
}


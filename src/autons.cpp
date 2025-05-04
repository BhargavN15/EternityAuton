#include "lemlib/chassis/chassis.hpp"
#include "main.h"
#include "pros/llemu.hpp"
#include "setup.hpp"

  void redSevenRingNeg() {
    _isAllianceColorBlue = false;
    std::cout << "Running redSevenRingNeg" << std::endl;

    chassis.moveToPoint(0, 5, 1000);
    ladybrown.move_relative(-1400, 200);
    pros::delay(700);

    chassis.moveToPoint(0, -31, 2000, {.forwards = false, .maxSpeed = 80});
    
    
    pros::delay(200);
    ladybrown.move(127);
    pros::delay(550);
    mogo.set_value(true);
    pros::delay(100);
    ladybrown.move(0);
    ladybrown.set_zero_position(ladybrown.get_position());


    chassis.turnToPoint(6.59, -52.29, 750);
    chassis.moveToPoint(6.59, -52.29, 2000);

    intake.move(127);
    
    /*chassis.turnToPoint(14.67, -57.01, 700);
    chassis.moveToPoint(14.67, -57.01, 1500);*/
    chassis.turnToPoint(19.43, -61.21, 700);
    chassis.moveToPoint(22.43, -61.21, 1500);

    chassis.swingToPoint(20.43, -44.85, lemlib::DriveSide::RIGHT, 700);
    chassis.moveToPoint(20.43, -44.85, 1500);

    chassis.turnToPoint(31.15, -22.37, 700);
    chassis.moveToPoint(31.15, -22.37, 700);
    
    chassis.turnToPoint(50.87, -13.97, 700);
    chassis.moveToPoint(50.87, -13.97, 1500, {.minSpeed = 70}, false);

    pros::delay(200);

    //chassis.moveToPoint(31.4, -20, 1500, {.forwards = false, .minSpeed = 70});
    chassis.moveToPoint(40.23, -18.08, 1500, {.forwards = false, .minSpeed = 70});
    
    chassis.moveToPoint(50.87, -13.97, 1500, {.minSpeed = 70});
    //chassis.moveToPoint(44.59, -15.12, 1500, {.minSpeed = 70});

    chassis.moveToPoint(31.4, -20.14, 2000, {.forwards = false}, false);

    chassis.turnToPoint(-6.76, -1.13, 700);
    chassis.moveToPoint(0.96 , -5.09, 2500, {.minSpeed = 30, .earlyExitRange = 7});

    pros::delay(400);
    intakeRaise.set_value(true);

    chassis.moveToPoint(-6.76, -1.13, 1500, {.maxSpeed = 50}, false);
    pros::delay(100);

    //chassis.turnToPoint(-39.54, 30.84, 1000, {.forwards = false});
    chassis.moveToPoint(-39.54, 30.84, 2000, {/*.forwards = false,*/ .minSpeed = 60});

  } 

  void Q_redSevenRingNeg() {
    _isAllianceColorBlue = false;
    std::cout << "Running redSevenRingNeg" << std::endl;

    chassis.moveToPoint(0, 5, 1000);
    ladybrown.move_relative(-1400, 200);
    pros::delay(700);

    chassis.moveToPoint(0, -31, 2000, {.forwards = false, .maxSpeed = 80});
    
    
    pros::delay(200);
    ladybrown.move(127);
    pros::delay(550);
    mogo.set_value(true);
    pros::delay(100);
    ladybrown.move(0);
    ladybrown.set_zero_position(ladybrown.get_position());


    chassis.turnToPoint(6.59, -52.29, 750);
    chassis.moveToPoint(6.59, -52.29, 2000);

    intake.move(127);
    
    /*chassis.turnToPoint(14.67, -57.01, 700);
    chassis.moveToPoint(14.67, -57.01, 1500);*/
    chassis.turnToPoint(19.43, -61.21, 700);
    chassis.moveToPoint(22.43, -61.21, 1500);

    chassis.swingToPoint(20.43, -44.85, lemlib::DriveSide::RIGHT, 700);
    chassis.moveToPoint(20.43, -44.85, 1500);

    chassis.turnToPoint(31.15, -22.37, 700);
    chassis.moveToPoint(31.15, -22.37, 700);
    chassis.turnToPoint(50.87, -13.97, 700);
    chassis.moveToPoint(50.87, -13.97, 1500, {.minSpeed = 70}, false);
    pros::delay(200);

    //chassis.moveToPoint(31.4, -20, 1500, {.forwards = false, .minSpeed = 70});
    chassis.moveToPoint(40.23, -18.08, 1500, {.forwards = false, .minSpeed = 70});
    
    chassis.moveToPoint(50.87, -13.97, 1500, {.minSpeed = 70});
    //chassis.moveToPoint(44.59, -15.12, 1500, {.minSpeed = 70});

    chassis.moveToPoint(31.4, -20.14, 2000, {.forwards = false}, false);

    chassis.turnToPoint(-6.87, -31.76, 700);
    chassis.moveToPoint(-6.87, -31.76, 2000);
    pros::delay(200);
    ladybrown.move_absolute(-1300, 200);
  } 


  void blueSevenRingNeg() {
    _isAllianceColorBlue = true;
    std::cout << "Running blueSevenRingNeg" << std::endl;

    chassis.moveToPoint(0, 5, 1000);
    ladybrown.move_relative(-1400, 200);
    pros::delay(700);

    chassis.moveToPoint(0, -31, 2000, {.forwards = false, .maxSpeed = 80});
    
    
    pros::delay(200);
    ladybrown.move(127);
    pros::delay(550);
    mogo.set_value(true);
    pros::delay(100);
    ladybrown.move(0);
    ladybrown.set_zero_position(ladybrown.get_position());


    chassis.turnToPoint(-6.59, -52.29, 750);
    chassis.moveToPoint(-6.59, -52.29, 2000);

    intake.move(127);
    
    /*chassis.turnToPoint(-14.67, -57.01, 700);
    chassis.moveToPoint(-14.67, -57.01, 1500);*/
    chassis.turnToPoint(-19.43, -61.21, 700);
    chassis.moveToPoint(-22.43, -61.21, 1500);

    chassis.swingToPoint(-20.43, -44.85, lemlib::DriveSide::LEFT, 700);
    chassis.moveToPoint(-20.43, -44.85, 1500);

    chassis.turnToPoint(-31.15, -22.37, 700);
    chassis.moveToPoint(-31.15, -22.37, 700);
    
    chassis.turnToPoint(-50.87, -13.97, 700);
    chassis.moveToPoint(-50.87, -13.97, 1500, {.minSpeed = 70}, false);

    pros::delay(200);

    //chassis.moveToPoint(-31.4, -20, 1500, {.forwards = false, .minSpeed = 70});
    chassis.moveToPoint(-40.23, -18.08, 1500, {.forwards = false, .minSpeed = 70});

    chassis.moveToPoint(-50.87, -13.97, 1500, {.minSpeed = 70});

    chassis.moveToPoint(-31.4, -20.14, 2000, {.forwards = false}, false);

    chassis.turnToPoint(6.76, -1.13, 700);
    chassis.moveToPoint(-0.96 , -5.09, 2500, {.minSpeed = 30, .earlyExitRange = 7});

    pros::delay(400);
    intakeRaise.set_value(true);

    chassis.moveToPoint(6.76, -1.13, 1500, {.maxSpeed = 50}, false);
    pros::delay(100);

    //chassis.turnToPoint(39.54, 30.84, 1000, {.forwards = false});
    chassis.moveToPoint(39.54, 30.84, 2000, {/*.forwards = false,*/ .minSpeed = 60});
  }

  void Q_blueSevenRingNeg() {
    _isAllianceColorBlue = true;
    std::cout << "Running blueSevenRingNeg" << std::endl;

    chassis.moveToPoint(0, 5, 1000);
    ladybrown.move_relative(-1400, 200);
    pros::delay(700);

    chassis.moveToPoint(0, -31, 2000, {.forwards = false, .maxSpeed = 80});
    
    
    pros::delay(200);
    ladybrown.move(127);
    pros::delay(550);
    mogo.set_value(true);
    pros::delay(100);
    ladybrown.move(0);
    ladybrown.set_zero_position(ladybrown.get_position());


    chassis.turnToPoint(-6.59, -52.29, 750);
    chassis.moveToPoint(-6.59, -52.29, 2000);

    intake.move(127);
    
    /*chassis.turnToPoint(-14.67, -57.01, 700);
    chassis.moveToPoint(-14.67, -57.01, 1500);*/
    chassis.turnToPoint(-19.43, -61.21, 700);
    chassis.moveToPoint(-22.43, -61.21, 1500);

    chassis.swingToPoint(-20.43, -44.85, lemlib::DriveSide::LEFT, 700);
    chassis.moveToPoint(-20.43, -44.85, 1500);

    chassis.turnToPoint(-31.15, -22.37, 700);
    chassis.moveToPoint(-31.15, -22.37, 700);

    chassis.turnToPoint(-50.87, -13.97, 700);
    chassis.moveToPoint(-50.87, -13.97, 1500, {.minSpeed = 70}, false);
    pros::delay(200);

    //chassis.moveToPoint(-31.4, -20, 1500, {.forwards = false, .minSpeed = 70});
    chassis.moveToPoint(-40.23, -18.08, 1500, {.forwards = false, .minSpeed = 70});

    chassis.moveToPoint(-50.87, -13.97, 1500, {.minSpeed = 70});

    chassis.moveToPoint(-31.4, -20.14, 2000, {.forwards = false}, false);

    chassis.turnToPoint(6.87, -31.76, 700);
    chassis.moveToPoint(6.87, -31.76, 2000);
    pros::delay(200);
    ladybrown.move_absolute(-1300, 200);
  }

  void simpleRedAwp() {
    _isAllianceColorBlue = false;
    std::cout << "Running simpleRedAwp" << std::endl;

    chassis.moveToPoint(0, 5, 1000);
    ladybrown.move_relative(-1400, 200);
    pros::delay(700);

    chassis.moveToPoint(0, -31, 2000, {.forwards = false, .maxSpeed = 80});
    
    
    pros::delay(200);
    ladybrown.move(127);
    pros::delay(550);
    mogo.set_value(true);
    pros::delay(100);
    ladybrown.move(0);
    ladybrown.set_zero_position(ladybrown.get_position());


    chassis.turnToPoint(6.59, -52.29, 750);
    chassis.moveToPoint(6.59, -52.29, 2000);

    intake.move(127);

    chassis.turnToPoint(22.74, -42.13, 700);
    chassis.moveToPoint(22.74, -42.18, 2000);

    chassis.turnToPoint(-3.94, -11.61, 700);
    chassis.moveToPoint(-3.94, -11.61, 1500, {.minSpeed = 30, .earlyExitRange = 8});

    intakeRaise.set_value(true);

    chassis.moveToPoint(-7.68, -5.38, 1000, {.maxSpeed = 70});
    pros::delay(250);
    intakeRaise.set_value(false);

    chassis.turnToPoint(-24.50, 13.26, 1000, {.forwards = false,.direction = lemlib::AngularDirection::CW_CLOCKWISE});
    intake.move(0);
    chassis.moveToPoint(-24.5, 13.26, 2000, {.forwards = false});
    intake.move(127);
    pros::delay(400);
    mogo.set_value(false);

    chassis.swingToPoint(-46.89, -12.19, lemlib::DriveSide::LEFT, 700, {.forwards = false});
    intake.move(0);
    chassis.moveToPoint(-46.89, -12.19, 2000, {.forwards = false, .maxSpeed = 80});
    ladybrown.move_absolute(-1300, 200);
    pros::delay(1000);
    mogo.set_value(true);

    chassis.turnToPoint(-63.34, 0.22, 700);
    intake.move(127);
    chassis.moveToPoint(-63.34, 0.22, 1000, {}, false);

    pros::delay(50);
    intake.move(0);

    chassis.turnToPoint(-46.68, -16.95, 1000);
    chassis.moveToPoint(-46.68, -16.95, 2000);
    intake.move(127);

    /*ladybrown.set_zero_position(98);
    ladybrown.move_relative(-1400, 200);
    pros::delay(700);
    chassis.moveToPoint(0, -5, 1000, {.forwards = false});
    chassis.swingToHeading(35, lemlib::DriveSide::RIGHT, 500);
    ladybrown.move_absolute(0, 200);
    chassis.moveToPose(-24.99, -34.19, 22.87,2000, {.forwards = false}, false);
    mogo.set_value(true);*/

  }

  void simpleBlueAwp() {
    _isAllianceColorBlue = true;
    std::cout << "Running simpleBlueAwp" << std::endl;

    chassis.moveToPoint(0, 5, 1000);
    ladybrown.move_relative(-1400, 200);
    pros::delay(700);

    chassis.moveToPoint(0, -31, 2000, {.forwards = false, .maxSpeed = 80});
    
    
    pros::delay(200);
    ladybrown.move(127);
    pros::delay(550);
    mogo.set_value(true);
    pros::delay(100);
    ladybrown.move(0);
    ladybrown.set_zero_position(ladybrown.get_position());


    chassis.turnToPoint(-6.59, -52.29, 750);
    chassis.moveToPoint(-6.59, -52.29, 2000);

    intake.move(127);

    chassis.turnToPoint(-22.74, -42.13, 700);
    chassis.moveToPoint(-22.74, -42.18, 2000);

    chassis.turnToPoint(3.94, -11.61, 700);
    chassis.moveToPoint(3.94, -11.61, 1500, {.minSpeed = 30, .earlyExitRange = 8});

    intakeRaise.set_value(true);

    chassis.moveToPoint(7.68, -5.38, 1000, {.maxSpeed = 70});
    pros::delay(250);
    intakeRaise.set_value(false);

    chassis.turnToPoint(24.50, 13.26, 1000, {.forwards = false,.direction = lemlib::AngularDirection::CCW_COUNTERCLOCKWISE});
    intake.move(0);
    chassis.moveToPoint(24.5, 13.26, 2000, {.forwards = false});
    intake.move(127);
    pros::delay(400);
    mogo.set_value(false);

    chassis.swingToPoint(46.89, -12.19, lemlib::DriveSide::RIGHT, 700, {.forwards = false});
    intake.move(0);
    chassis.moveToPoint(46.89, -12.19, 2000, {.forwards = false, .maxSpeed = 80});
    ladybrown.move_absolute(-1300, 200);
    pros::delay(1000);
    mogo.set_value(true);

    chassis.turnToPoint(63.34, 0.22, 700);
    intake.move(127);
    chassis.moveToPoint(63.34, 0.22, 1000, {}, false);

    pros::delay(50);
    intake.move(0);

    chassis.turnToPoint(46.68, -16.95, 1000);
    chassis.moveToPoint(46.68, -16.95, 2000);
    intake.move(127);
  }
 
  void posRedRingRush() {
    _isAllianceColorBlue = false;
    std::cout << "Running posRedRingRush" << std::endl;
    chassis.moveToPoint(0, 37, 1000, {.minSpeed = 20, .earlyExitRange = 8});
    rightDoinker.set_value(true);
    //chassis.turnToHeading(50.59, 700, {.minSpeed = 10, .earlyExitRange = 20});
    // chassis.swingToHeading(50.59, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 10, .earlyExitRange = 20});
    chassis.turnToPoint(-14, 28.18, 700, {.forwards = false}); 
    chassis.moveToPoint(-14, 28.18, 2250, {.forwards = false});
    rightDoinker.set_value(false);
    pros::delay(800);
    mogo.set_value(true);
    intake.move_relative(500, 600);

    chassis.turnToPoint(-28.38, 40.99, 700);
    //intake.move_relative(-200, 600);
    chassis.moveToPoint(-26.38, 40.99, 1500, {}, false);
    rightDoinker.set_value(true);
    pros::delay(500);
    chassis.swingToHeading(-18.31, lemlib::DriveSide::RIGHT, 1000, {.minSpeed = 20});
    pros::delay(50);
    intake.move_relative(400, 600);
    pros::delay(300);
    leftDoinker.set_value(true);
    pros::delay(500);
    intake.move_relative(-200, 600);

    chassis.turnToPoint(-5.61, 14.11, 700, {.forwards = false});
    chassis.moveToPoint(-5.61, 14.11, 2000, {.forwards = false});

    chassis.turnToHeading(0, 700);
    pros::delay(140);
    rightDoinker.set_value(false);
    pros::delay(10);
    leftDoinker.set_value(false);
    ladybrown.move_absolute(-1300, 200);

    intake.move(127);

    chassis.turnToPoint(-12.98, 26.76, 700);
    chassis.moveToPoint(-12.98, 26.76, 1000);

    chassis.turnToPoint(12.40, 29.89, 700);
    chassis.moveToPoint(12.40, 29.89, 1500);
    
    chassis.swingToPoint(35.66, -15, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 20, .earlyExitRange = 20});
    chassis.moveToPoint(35.66, -15, 1500, {/*.minSpeed = 50*/});
    //pros::delay(300);
    //ladybrown.move_relative(-1400, 200);
    
    chassis.moveToPoint(24.46, 10, 2000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    //chassis.moveToPoint(28.66, -8, 2000, {.minSpeed = 30});
    //chassis.moveToPoint(24.46, 3, 1000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    chassis.turnToHeading(-90, 700);
    pros::delay(250);
    mogo.set_value(false);
    chassis.swingToHeading(-135, lemlib::DriveSide::LEFT, 700, {.minSpeed = 30, .earlyExitRange = 20});
    chassis.moveToPoint(16, 40, 1000, {.forwards = false});
    intake.move(0);
  }
  void posBlueRingRush() {
    _isAllianceColorBlue = true;
    std::cout << "Running posBlueRingRush" << std::endl;
    chassis.moveToPoint(0, 37, 1000, {.minSpeed = 20, .earlyExitRange = 8});
    leftDoinker.set_value(true);
    //chassis.turnToHeading(-50.59, 700, {.minSpeed = 10, .earlyExitRange = 20});
    // chassis.swingToHeading(50.59, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 10, .earlyExitRange = 20});
    chassis.turnToPoint(14, 28.18, 700, {.forwards = false});
    chassis.moveToPoint(14, 28.18, 2250, {.forwards = false});
    leftDoinker.set_value(false);
    pros::delay(800);
    mogo.set_value(true);
    intake.move_relative(500, 600);

    chassis.turnToPoint(26.38, 40.99, 700);
    //intake.move_relative(-200, 600);
    chassis.moveToPoint(26.38, 40.99, 1500, {}, false);
    leftDoinker.set_value(true);
    pros::delay(500);
    chassis.swingToHeading(18.31, lemlib::DriveSide::LEFT, 1000, {.minSpeed = 30});
    pros::delay(50);
    intake.move_relative(400, 600);
    pros::delay(300);
    rightDoinker.set_value(true);
    pros::delay(500);
    intake.move_relative(-200, 600);

    chassis.turnToPoint(0.61, 14.11, 700, {.forwards = false});
    chassis.moveToPoint(5.61, 14.11, 2000, {.forwards = false});

    chassis.turnToHeading(0, 700);
    pros::delay(140);
    rightDoinker.set_value(false);
    pros::delay(10);
    leftDoinker.set_value(false);
    ladybrown.move_absolute(-1300, 200);

    intake.move(127);

    chassis.turnToPoint(12.98, 26.76, 700);
    chassis.moveToPoint(12.98, 26.76, 1000);

    chassis.turnToPoint(-12.40, 29.89, 700);
    chassis.moveToPoint(-12.40, 29.89, 1500);
    
    chassis.swingToPoint(-35.66, -15, lemlib::DriveSide::LEFT, 700, {.minSpeed = 20, .earlyExitRange = 20});
    chassis.moveToPoint(-35.66, -15, 1250, {/*.minSpeed = 50*/});
    //pros::delay(300);
    //ladybrown.move_relative(-1400, 200);
    
    chassis.moveToPoint(-24.46, 10, 2000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    //chassis.moveToPoint(28.66, -8, 2000, {.minSpeed = 30});
    //chassis.moveToPoint(24.46, 3, 1000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    chassis.turnToHeading(90, 700);
    pros::delay(250);
    mogo.set_value(false);
    chassis.swingToHeading(135, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 30, .earlyExitRange = 20});
    chassis.moveToPoint(-16, 40, 1000, {.forwards = false});
    intake.move(0);
  }

  void Q_posRedRingRush() {
    _isAllianceColorBlue = false;
    std::cout << "Running posRedRingRush" << std::endl;
    chassis.moveToPoint(0, 37, 1000, {.minSpeed = 20, .earlyExitRange = 8});
    //rightDoinker.set_value(true);
    //chassis.turnToHeading(50.59, 700, {.minSpeed = 10, .earlyExitRange = 20});
    // chassis.swingToHeading(50.59, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 10, .earlyExitRange = 20});
    chassis.turnToPoint(-14, 28.18, 700, {.forwards = false}); 
    chassis.moveToPoint(-14, 28.18, 2250, {.forwards = false});
    //rightDoinker.set_value(false);
    pros::delay(800);
    mogo.set_value(true);
    intake.move_relative(500, 600);

    chassis.turnToPoint(-28.38, 40.99, 700);
    //intake.move_relative(-200, 600);
    chassis.moveToPoint(-26.38, 40.99, 1500, {}, false);
    rightDoinker.set_value(true);
    pros::delay(500);
    chassis.swingToHeading(-18.31, lemlib::DriveSide::RIGHT, 1000, {.minSpeed = 20});
    pros::delay(50);
    intake.move_relative(400, 600);
    pros::delay(300);
    leftDoinker.set_value(true);
    pros::delay(500);
    intake.move_relative(-200, 600);

    chassis.turnToPoint(-5.61, 14.11, 700, {.forwards = false});
    chassis.moveToPoint(-5.61, 14.11, 2000, {.forwards = false});

    chassis.turnToHeading(0, 700);
    pros::delay(140);
    rightDoinker.set_value(false);
    pros::delay(10);
    leftDoinker.set_value(false);
    ladybrown.move_absolute(-1300, 200);

    intake.move(127);

    chassis.turnToPoint(-12.98, 26.76, 700);
    chassis.moveToPoint(-12.98, 26.76, 1000);

    chassis.turnToPoint(12.40, 29.89, 700);
    chassis.moveToPoint(12.40, 29.89, 1500);
    
    chassis.swingToPoint(35.66, -15, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 20, .earlyExitRange = 20});
    chassis.moveToPoint(35.66, -15, 1500, {/*.minSpeed = 50*/});
    //pros::delay(300);
    //ladybrown.move_relative(-1400, 200);
    
    chassis.moveToPoint(24.46, 10, 2000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    //chassis.moveToPoint(28.66, -8, 2000, {.minSpeed = 30});
    //chassis.moveToPoint(24.46, 3, 1000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    chassis.turnToHeading(-90, 700);
    pros::delay(250);
    mogo.set_value(false);
    chassis.swingToHeading(-135, lemlib::DriveSide::LEFT, 700, {.minSpeed = 30, .earlyExitRange = 20});
    chassis.moveToPoint(16, 40, 1000, {.forwards = false});
    intake.move(0);
  }

  void Q_posBlueRingRush() {
    _isAllianceColorBlue = true;
    std::cout << "Running posBlueRingRush" << std::endl;
    chassis.moveToPoint(0, 37, 1000, {.minSpeed = 20, .earlyExitRange = 8});
    //leftDoinker.set_value(true);
    //chassis.turnToHeading(-50.59, 700, {.minSpeed = 10, .earlyExitRange = 20});
    // chassis.swingToHeading(50.59, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 10, .earlyExitRange = 20});
    chassis.turnToPoint(14, 28.18, 700, {.forwards = false});
    chassis.moveToPoint(14, 28.18, 2250, {.forwards = false});
    //leftDoinker.set_value(false);
    pros::delay(800);
    mogo.set_value(true);
    intake.move_relative(500, 600);

    chassis.turnToPoint(26.38, 40.99, 700);
    //intake.move_relative(-200, 600);
    chassis.moveToPoint(26.38, 40.99, 1500, {}, false);
    leftDoinker.set_value(true);
    pros::delay(500);
    chassis.swingToHeading(18.31, lemlib::DriveSide::LEFT, 1000, {.minSpeed = 30});
    pros::delay(50);
    intake.move_relative(400, 600);
    pros::delay(300);
    rightDoinker.set_value(true);
    pros::delay(500);
    intake.move_relative(-200, 600);

    chassis.turnToPoint(0.61, 14.11, 700, {.forwards = false});
    chassis.moveToPoint(5.61, 14.11, 2000, {.forwards = false});

    chassis.turnToHeading(0, 700);
    pros::delay(140);
    rightDoinker.set_value(false);
    pros::delay(10);
    leftDoinker.set_value(false);
    ladybrown.move_absolute(-1300, 200);

    intake.move(127);

    chassis.turnToPoint(12.98, 26.76, 700);
    chassis.moveToPoint(12.98, 26.76, 1000);

    chassis.turnToPoint(-12.40, 29.89, 700);
    chassis.moveToPoint(-12.40, 29.89, 1500);
    
    chassis.swingToPoint(-35.66, -15, lemlib::DriveSide::LEFT, 700, {.minSpeed = 20, .earlyExitRange = 20});
    chassis.moveToPoint(-35.66, -15, 1250, {/*.minSpeed = 50*/});
    //pros::delay(300);
    //ladybrown.move_relative(-1400, 200);
    
    chassis.moveToPoint(-24.46, 10, 2000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    //chassis.moveToPoint(28.66, -8, 2000, {.minSpeed = 30});
    //chassis.moveToPoint(24.46, 3, 1000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    chassis.turnToHeading(90, 700);
    pros::delay(250);
    mogo.set_value(false);
    chassis.swingToHeading(135, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 30, .earlyExitRange = 20});
    chassis.moveToPoint(-16, 40, 1000, {.forwards = false});
    intake.move(0);
  }

  void negRedQuals(){
    _isAllianceColorBlue = false;
    chassis.moveToPoint(0, 10, 700);
    std::cout << "Running negRedQuals" << std::endl;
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
    std::cout << "Running negRedElims" << std::endl;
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
    std::cout << "Running negBlueElims" << std::endl;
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
    std::cout << "Running negBlueQuals" << std::endl;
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
    std::cout << "Running posRed" << std::endl;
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
  void posBlue() {
    _isAllianceColorBlue = true;
    std::cout << "Running posBlue" << std::endl;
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
  void machinaAlliance() {
    _isAllianceColorBlue = true;
    std::cout << "Running machinaAlliance" << std::endl;
    chassis.moveToPoint(0, -10, 1000, {.forwards = false});
  }

  void worldsGoalRushRed () {
    _isAllianceColorBlue = false;
    std::cout << "Running worldsGoalRushRed" << std::endl;
    chassis.setPose(0,0,0);
    chassis.moveToPose(0, 38, 0,1300, {.earlyExitRange=3});
    intake.move(127);
    pros::delay(250);
    rightDoinker.set_value(true);
    pros::delay(800);
    intake.move_velocity(0);
    pros::delay(50);
    doinkerMogo.set_value(true);
    chassis.moveToPoint(0, 7,2000, {.forwards=false,.minSpeed=85},false);
    rightDoinker.set_value(false);
    doinkerMogo.set_value(false);
    chassis.turnToPoint(5,22,1000, {.forwards=false});
    chassis.moveToPoint(5,22,2000, {.forwards=false,.maxSpeed=85});
    pros::delay(600);
    mogo.set_value(true);
    intake.move_velocity(600);
    chassis.moveToPoint(3,12.5,2000, {.minSpeed=85});
    pros::delay(100);
    mogo.set_value(false);
    chassis.swingToPoint(-23, 39, lemlib::DriveSide::LEFT, 700, {.forwards = false});
    intake.move_velocity(0);
    chassis.moveToPoint(-24,39,2000, {.forwards=false,.maxSpeed=75});
    pros::delay(1100);
    mogo.set_value(true);
    pros::delay(200);
    chassis.moveToPoint(-6,14.5,2000, {.earlyExitRange=3});
    intake.move_velocity(600);
    chassis.turnToPoint(-3,-10,1000, {});
    chassis.moveToPoint(-3,-10,1500, {.minSpeed=100});
    pros::delay(300);
    chassis.turnToPoint(-23,39,1000, {.forwards=false});
    chassis.moveToPoint(-23,39,1000, {.forwards=false,.minSpeed=90},false);
    chassis.turnToPoint(16,40,1000, {});
    ladybrown.move_absolute(-900, 200);
    intake.move_velocity(0);
    chassis.moveToPose(15, 40, -244, 3000, {.lead=0.5});
    pros::delay(2000);
    ladybrown.move_absolute(-1100, 200);

    //ladybrown.move_absolute(-1100, 200);
    /*
    pros::delay(200);
    chassis.turnToPoint(-24.5,7,1000, {});
    chassis.moveToPoint(-24.5,7,2000, {.earlyExitRange=3});
    intake.move_velocity(600);
    chassis.turnToPoint(-4.5,-8,1000, {});
    chassis.moveToPoint(-4.5,-8,2000, {.minSpeed=80});
    left_dt.move_velocity(600);
    right_dt.move_velocity(600);
    pros::delay(200);
    chassis.moveToPoint(-24.5,7,2000, {.earlyExitRange=3});
    /*
    chassis.setPose(62,19.5,-14);
    intake.move(127);
    rightDoinker.set_value(true);

    chassis.moveToPoint(50, 53, 2000, {.minSpeed=75});
    pros::delay(850);
    doinkerMogo.set_value(true);
    pros::delay(200);
    intake.move_velocity(0);
    chassis.moveToPoint(64, 28, 2000, {.forwards=false,.minSpeed=60});
    pros::delay(880);
    doinkerMogo.set_value(false);
    rightDoinker.set_value(false);

    chassis.turnToPoint(60, 44.5, 1000,{.forwards=false});
    chassis.moveToPoint(60, 44.5, 2000, {.forwards=false,.maxSpeed=70});
    pros::delay(700);
    mogo.set_value(true);
    intake.move(127);
    chassis.moveToPoint(60, 42, 2000, {.maxSpeed=70});
    pros::delay(300);
    mogo.set_value(false);
    /*
    pros::delay(200);
    mogo.set_value(false);
    chassis.turnToPoint(24, 47, 500,{.forwards=false});
    chassis.moveToPoint(24, 47, 2000, {.forwards=false,.maxSpeed=80});
    pros::delay(800);
    mogo.set_value(true);
    chassis.moveToPose(72, 0, 170, 2000, {.maxSpeed=80});
    */
  }

  void worldsGoalRushBlue () {
    _isAllianceColorBlue = true;
    std::cout << "Running worldsGoalRushBlue" << std::endl;
    chassis.setPose(0,0,0);
    chassis.moveToPose(0, 38, 0,1300, {.earlyExitRange=3});
    intake.move(127);
    pros::delay(250);
    leftDoinker.set_value(true);
    pros::delay(800);
    intake.move_velocity(0);
    pros::delay(50);
    doinkerMogo.set_value(true);
    chassis.moveToPoint(0, 7,2000, {.forwards=false,.minSpeed=85},false);
    leftDoinker.set_value(false);
    doinkerMogo.set_value(false);
    chassis.turnToPoint(-5,22,1000, {.forwards=false});
    chassis.moveToPoint(-5,22,2000, {.forwards=false,.maxSpeed=85});
    pros::delay(600);
    mogo.set_value(true);
    intake.move_velocity(600);
    chassis.moveToPoint(-3,12.5,2000, {.minSpeed=85});
    mogo.set_value(false);
    pros::delay(100);
    chassis.swingToPoint(23, 39, lemlib::DriveSide::RIGHT, 700, {.forwards = false});
    intake.move_velocity(0);
    chassis.moveToPoint(24,39,2000, {.forwards=false,.maxSpeed=75});
    pros::delay(1100);
    mogo.set_value(true);
    pros::delay(200);
    chassis.moveToPoint(6,14.5,2000, {.earlyExitRange=3});
    intake.move_velocity(600);
    chassis.turnToPoint(3,-10,1000, {});
    chassis.moveToPoint(3,-10,1500, {.minSpeed=100});
    pros::delay(300);
    chassis.turnToPoint(23,39,1000, {.forwards=false});
    chassis.moveToPoint(23,39,1000, {.forwards=false,.minSpeed=90},false);
    chassis.turnToPoint(-16,40,1000, {});
    ladybrown.move_absolute(-900, 200);
    intake.move_velocity(0);
    chassis.moveToPose(-15, 40, 244, 3000, {.lead=0.5});
    pros::delay(2000);
    ladybrown.move_absolute(-1100, 200);
  }
  
  float wallDistance (bool left) {
    if (left) {
        float distancemm = distanceLeft.get();
        pros::lcd::print(4, "Raw Distance: %f", distancemm); 
        float distanceIn = distancemm / 25.4 + 6;
        pros::lcd::print(5, "Distance: %f", distanceIn); 
        return distanceIn;
      } else {
      float distancemm = distanceRight.get();
      pros::lcd::print(4, "Raw Distance: %d", distancemm);
      float distanceIn = distancemm / 25.4 + 6;
      pros::lcd::print(5, "Distance: %d", distanceIn);
      return distanceIn;
      }
    }
    

    void autonSkills() {
      _isAllianceColorBlue = false;
      std::cout << "Running autonSkills" << std::endl;
      left_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
      right_dt.set_brake_mode_all(pros::motor_brake_mode_e::E_MOTOR_BRAKE_HOLD);
      //initial setup
      ladybrown.set_zero_position(0, 200);
      chassis.setPose(0,11,0);
      mogo.set_value(false);
      //scoring first wall stake ring
      intake.move(127);
      pros::delay(500);
      //setting up for mogo
      chassis.moveToPoint(0, 12, 500,{.minSpeed=80});
      //turning and clamping to mogo
      //chassis.turnToHeading(-110,600,{},false);
      chassis.turnToPoint(24, 24, 500, {.forwards=false});
      chassis.moveToPoint(22, 24, 1000,{.forwards=false});
      pros::delay(500);
      mogo.set_value(true);
      
        //collecting 1st ring
      chassis.turnToHeading(0,500,{});
      chassis.moveToPoint(25, 46,  500,{.minSpeed=100,.earlyExitRange=7});
      //collecting 2nd ring
      chassis.turnToHeading(30, 500,{.earlyExitRange=7});
      chassis.moveToPoint(48, 96, 1000,{.minSpeed=100});
      //setting up for wall stake
      pros::delay(1200);
      ladybrown.move_relative(-245, 110);
      pros::delay(200);
      chassis.moveToPose(40, 72, 45,1800,{.forwards=false,.lead=0.2,.minSpeed=80,.earlyExitRange=1});
      pros::delay(1000);
      intake.move_velocity(0);
      //raising ladybrown for faster wall stake
      ladybrown.move_absolute(-1000, 110);
      chassis.turnToHeading(90,500,{},false);
      intake.move_velocity(600);
      //resetting position with distance sensor
      chassis.setPose(chassis.getPose().x,wallDistance(false),chassis.getPose().theta);
      //scoring on wall stake
      chassis.moveToPose(72, 72, 90, 1500, {.maxSpeed=80});
      pros::delay(500);
      ladybrown.move_absolute(-1200, 110);
      pros::delay(200);
      //collecting rings 3,4 and 5
      chassis.moveToPoint(48, 72, 800, {.forwards=false,.minSpeed=100,.earlyExitRange=3});
      intake.move_velocity(600);
      ladybrown.move_absolute(0, 200);
      chassis.moveToPose(46, 12, 180, 2500,{.maxSpeed=80},false);
      //collecting 6th ring
      chassis.turnToHeading(50,500);
      chassis.moveToPoint(60, 24,  700);
      //placing mogo into corner
      chassis.turnToHeading(-11,500);
      chassis.moveToPoint(60, 15, 1000, {.forwards=false,.minSpeed=100},false);
      mogo.set_value(false);
  
      //collecting ring for AWS
      chassis.moveToPose(47, 120, 0, 2500, {.lead=0.4,.earlyExitRange=3});
      ladybrown.move_absolute(-245, 400);
      chassis.turnToHeading(0,500,{},false);
      //resetting position with distance sensor
      chassis.setPose(70-wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
      //clamping onto 2nd mogo
      chassis.moveToPose(24, 132, 115, 2000, {.forwards=false,.earlyExitRange=2});
      pros::delay(1500);
      mogo.set_value(true);
      //clearing corner to place mogo 
      chassis.turnToHeading(80,500);
      leftDoinker.set_value(true);
      pros::delay(100);
      chassis.moveToPose(53, 135, 81, 1000, {.minSpeed=80,.earlyExitRange=1},false);
      intake.move_velocity(0);
      chassis.turnToHeading(150, 1000,{},false);
      leftDoinker.set_value(false);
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
    
      
      chassis.moveToPose (0,chassis.getPose().y-6,chassis.getPose().theta,1500,{.forwards=false,.minSpeed =80});
      pros::delay(800);
      ladybrown.move_absolute(-1400, 200);
      //delay so robot doesn't move when the LB is
      while (ladybrown.get_actual_velocity()>20) {
        pros::delay(2);
      }
      
      /*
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
      */
    }

 
  
  void tuningTurnPid() {
    chassis.turnToHeading(20, 1000, {}, false);
    pros::delay(1000);
    float twentyDeg = imu.get_heading();

    chassis.turnToHeading(0, 1000, {}, false);
    pros::delay(1000);
    float negTwentyDeg = imu.get_heading();

    chassis.turnToHeading(45, 1000, {}, false);
    pros::delay(1000);
    float fortyFiveDeg = imu.get_heading();

    chassis.turnToHeading(0, 1000, {}, false);
    pros::delay(1000);
    float negFortyFiveDeg = imu.get_heading();

    chassis.turnToHeading(90, 1000, {}, false);
    pros::delay(1000);
    float ninetyDeg = imu.get_heading();

    chassis.turnToHeading(0, 1000, {}, false);
    pros::delay(1000);
    float negNinetyDeg = imu.get_heading();

    chassis.turnToHeading(135, 1000, {}, false);
    pros::delay(1000);
    float oneThirtyFiveDeg = imu.get_heading();

    chassis.turnToHeading(0, 1000, {}, false);
    pros::delay(1000);
    float negOneThirtyFiveDeg = imu.get_heading();

    pros::lcd::print(3, "20: %.2f, -20: %.2f", twentyDeg, negTwentyDeg);
    pros::lcd::print(4, "45: %f, -45: %f",fortyFiveDeg, negFortyFiveDeg);
    pros::lcd::print(5, "90: %.2f, -90: %.2f", ninetyDeg, negNinetyDeg);
    pros::lcd::print(6, "135: %.2f, -135: %.2f", oneThirtyFiveDeg, negOneThirtyFiveDeg);
  }

  void tuningLateralPid() {
    /*chassis.moveToPoint(0, 10, 1000);
    pros::delay(1000);
    float tenY = chassis.getPose().y;

    chassis.moveToPoint(0, 0, 1000, {.forwards = false});
    pros::delay(1000);
    float negTenY = chassis.getPose().y;

    chassis.moveToPoint(0, 24, 2000);
    pros::delay(1000);
    float twentyFourY = chassis.getPose().y;

    chassis.moveToPoint(0, 0, 2000, {.forwards = false});
    pros::delay(1000);
    float negTwentyFourY = chassis.getPose().y;*/

    chassis.moveToPose(0, 48, 0,4000,{},false);
    //pros::delay(1000);
    float fortyEightY = chassis.getPose().y;

    chassis.moveToPose(0, 0, 0, 5000, {.forwards = false},false);
    //pros::delay(1000);
    float negFortyEightY = chassis.getPose().y;

    /*pros::lcd::print(3, "20: %.2f, -20: %.2f", tenY, negTenY);
    pros::lcd::print(4, "45: %f, -45: %f",twentyFourY, negTwentyFourY);*/
    pros::lcd::print(5, "90: %.2f, -90: %.2f", fortyEightY, negFortyEightY);
  }
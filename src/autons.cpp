#include "lemlib/chassis/chassis.hpp"
#include "main.h"
#include "op_control.hpp"
#include "pros/llemu.hpp"
#include "pros/rtos.hpp"
#include "setup.hpp"

  void redSevenRingNeg() {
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
    
    chassis.turnToPoint(14.67, -58.01, 700);
    chassis.moveToPoint(14.67, -58.01, 1500);

    chassis.swingToPoint(20.43, -44.85, lemlib::DriveSide::RIGHT, 700);
    chassis.moveToPoint(20.43, -44.85, 1500);

    chassis.turnToPoint(31.15, -22.37, 700);
    chassis.moveToPoint(31.15, -22.37, 700);
    
    chassis.turnToPoint(50.87, -16.97, 700);
    chassis.moveToPoint(50.87, -16.97, 2000, {.minSpeed = 30}, false);

    pros::delay(200);

    chassis.moveToPoint(45, -16, 1000, {.forwards = false, .minSpeed = 30});
    
    chassis.moveToPoint(50.87, -16.97, 2000, {.minSpeed = 30});

    chassis.moveToPoint(31.4, -20.14, 2000, {.forwards = false}, false);

    chassis.turnToPoint(-6.76, -1.13, 700);
    chassis.moveToPoint(0.96 , -5.09, 2500, {.minSpeed = 30, .earlyExitRange = 7});

    pros::delay(400);
    intakeRaise.set_value(true);

    chassis.moveToPoint(-6.76, -1.13, 1500, {.maxSpeed = 50}, false);
    pros::delay(100);

    chassis.turnToPoint(-39.54, 30.84, 1000, {.forwards = false});
    chassis.moveToPoint(-39.54, 30.84, 2000, {.forwards = false, .minSpeed = 60});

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
    std::cout << "Running posRedRingRush" << std::endl;
    chassis.moveToPoint(0, 37, 1000, {.minSpeed = 20, .earlyExitRange = 8});
    rightDoinker.set_value(true);
    chassis.swingToHeading(50.59, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 10, .earlyExitRange = 20});
    chassis.moveToPoint(-14, 28.18, 2000, {.forwards = false});
    rightDoinker.set_value(false);
    pros::delay(800);
    mogo.set_value(true);
    intake.move_relative(500, 600);

    chassis.turnToPoint(-28.38, 39.99, 700);
    //intake.move_relative(-200, 600);
    chassis.moveToPoint(-26.38, 39.99, 1500, {}, false);
    rightDoinker.set_value(true);
    pros::delay(500);
    chassis.swingToHeading(-15.31, lemlib::DriveSide::RIGHT, 700);
    pros::delay(50);
    intake.move_relative(400, 600);
    pros::delay(300);
    leftDoinker.set_value(true);
    pros::delay(500);
    intake.move_relative(-200, 600);

    chassis.turnToPoint(-5.61, 16.11, 700, {.forwards = false});
    chassis.moveToPoint(-5.61, 16.11, 2000, {.forwards = false});

    chassis.turnToHeading(0, 700);
    pros::delay(150);
    rightDoinker.set_value(false);
    //pros::delay(25);
    leftDoinker.set_value(false);


    intake.move(127);

    chassis.turnToPoint(-13.48, 26.76, 700);
    chassis.moveToPoint(-13.48, 26.76, 1000);

    chassis.turnToPoint(13.40, 28.89, 700);
    chassis.moveToPoint(13.40, 28.89, 1500);
    
    chassis.swingToPoint(28.66, -10, lemlib::DriveSide::RIGHT, 700, {.minSpeed = 10, .earlyExitRange = 20});
    chassis.moveToPoint(28.66, -10, 3000, {.minSpeed = 50}, false);
    
    chassis.moveToPoint(20.46, 16.48, 1000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
    chassis.moveToPoint(24.66, 7.39, 2000, {.minSpeed = 30});
    chassis.moveToPoint(20.46, 16.48, 1000, {.forwards = false, .minSpeed = 30, .earlyExitRange = 5});
  }
  void posBlueRingRush() {
    _isAllianceColorBlue = true;
    std::cout << "Running posBlueRingRush" << std::endl;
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
    chassis.moveToPose(27.05, 11.66, 70.95, 2000, { .minSpeed = 70}, false);
    chassis.moveToPoint(35, 10, 1000, {.minSpeed = 100});
    //chassis.turnToHeading(40, 750, {}, false);
    //pros::delay(250);
    //mogo.set_value(false);
    //pros::delay(100);
    chassis.turnToHeading(-180, 750, {.minSpeed=60});
    //chassis.moveToPoint(-27, -8, 1000, {.forwards = false, .minSpeed = 60});
    chassis.moveToPoint(30, -34, 1000, {.minSpeed = 60});
    pros::delay(700);
    mogo.set_value(false);
    chassis.turnToHeading(10, 750, {.direction = lemlib::AngularDirection::CCW_COUNTERCLOCKWISE, .maxSpeed = 80});
    //pros::delay(100);
    //chassis.moveToPoint(-19.49, 3.70, 1000, {.forwards = false, .minSpeed = 60,.earlyExitRange = 3});
    //rightDoinker.set_value(true);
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

  void redRingStopping () {
    if (20 > intakeOptical.get_hue() || intakeOptical.get_hue() > 340 ) {
      intake.move_velocity(0);
    }
  }

  

  void worldsGoalRushRed () {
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
    pros::delay(100);
    mogo.set_value(false);
    chassis.swingToPoint(23, 39, lemlib::DriveSide::LEFT, 700, {.forwards = false});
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
        float distanceIn = distancemm / 25.4 + 6.25;
        pros::lcd::print(5, "Distance: %f", distanceIn); 
        return distanceIn;
      } else {
      float distancemm = distanceRight.get();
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
      chassis.moveToPoint(0, 22, 700);
      //turning and clamping to mogo
      chassis.turnToHeading(-90,600,{},false);
      chassis.moveToPose(22, 24, -90, 1000, {.forwards = false});
      pros::delay(700);
      mogo.set_value(true);
      chassis.turnToHeading(0,500,{});
      chassis.moveToPose(25, 46, 0, 500,{.minSpeed=100});
      chassis.turnToHeading(33,500,{});
      chassis.moveToPoint(48, 94, 2000, {.minSpeed=100});
      //chassis.moveToPoint(60, 115,  1800, {});
      //pros::delay(1150);
      pros::delay(1400);
      ladybrown.move_relative(-143, 110);
      chassis.moveToPose(40, 72, 45,1800,{.forwards=false,.earlyExitRange=2});
      pros::delay(1200);
      intake.move_velocity(0);
      ladybrown.move_absolute(-900, 110);
      chassis.turnToHeading(90,500,{},false);
      intake.move_velocity(600);
      chassis.setPose(chassis.getPose().x,wallDistance(false),chassis.getPose().theta);
      chassis.moveToPose(72, 72, 90, 1500, {.maxSpeed=70},false);
      ladybrown.move_absolute(-900, 110);
      chassis.moveToPoint(48, 72, 800, {.forwards=false});
      chassis.turnToHeading(180,500);
      intake.move_velocity(600);
      ladybrown.move_absolute(0, 200);
      chassis.moveToPoint(48, 14, 2000,{.maxSpeed=80},false);
    
      pros::delay(200);
      chassis.turnToHeading(75,500);
    
      chassis.moveToPoint(60, 24,  700);
      chassis.moveToPose(62, 10, -45, 2000, {.forwards=false},false);
      mogo.set_value(false);
      ladybrown.move_absolute(-143, 400);
      chassis.moveToPose(50, 120, 0, 2500, {.lead=0.4,.earlyExitRange=1});
      chassis.turnToHeading(0,500,{},false);
      chassis.setPose(70-wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
      chassis.moveToPose(24, 132, 115, 2000, {.forwards=false,.earlyExitRange=1});
      pros::delay(1500);
      mogo.set_value(true);
      chassis.turnToHeading(80,500);
      rightDoinker.set_value(true);
      pros::delay(200);
      chassis.moveToPose(53, 135, 81, 1000, {.minSpeed=80,.earlyExitRange=1},false);
      intake.move_velocity(0);
      chassis.turnToHeading(150, 1000,{},false);
      rightDoinker.set_value(false);
      ladybrown.move_absolute(-600, 110);
      pros::delay(200);
      chassis.turnToHeading(225, 500,{});
      chassis.moveToPose(62, 134, 225, 1000, {.forwards=false,.minSpeed=80,.earlyExitRange=1},false);
      mogo.set_value(false);
      chassis.moveToPose(48, 120, 225, 1500, {.minSpeed=80,.earlyExitRange=1});
      chassis.turnToHeading(90, 500,{});
      chassis.moveToPose(0, 120, 90, 3000, {.forwards=false,.maxSpeed=80,.earlyExitRange=1});
      intake.move_velocity(-600);
      pros::delay(1700);
      mogo.set_value(true);
      chassis.turnToHeading(0, 500,{},false);
      intake.move_velocity(0);
      chassis.setPose(72-wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
      chassis.moveToPose(0, 144, 0, 1200, {.maxSpeed=50,.earlyExitRange=1},false);
      chassis.moveToPose (0,chassis.getPose().y-7,chassis.getPose().theta,1500,{.forwards=false,.minSpeed =80});
      pros::delay(800);
      ladybrown.move_absolute(-1400, 200);
      while (ladybrown.get_actual_velocity()>20) {
        pros::delay(2);
      }
      chassis.moveToPose(0, 120, 0, 1000, {.forwards=false, .minSpeed =80, .earlyExitRange=1});
      ladybrown.move_absolute(0, 400);
      chassis.turnToHeading(135, 1000,{});
      pros::delay(200);
      intake.move_velocity(600);
      chassis.moveToPose(24, 96, 135, 1500, {.maxSpeed=50,.earlyExitRange=1});
      chassis.turnToHeading(225, 1000,{},false);
      intake.move_velocity(0);
      
      chassis.moveToPose(-24, 48, 225, 2500,{.maxSpeed=90,.minSpeed=80,.earlyExitRange=2});
      chassis.moveToPose(-48, 24, 225, 3000,{.maxSpeed=70});
      intake.move_velocity(600);
      chassis.turnToHeading(180, 500);
      //chassis.setPose(-70+wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
      chassis.moveToPoint(-48, 12, 2000,{.maxSpeed=80},false);
    
      pros::delay(200);
      chassis.turnToHeading(-75,500);
      chassis.moveToPoint(-60, 24,  700);
      chassis.moveToPose(-62, 10, 45, 2000, {.forwards=false},false);
      mogo.set_value(false);
      /*
      chassis.moveToPose(-48, 24, 45, 1000, {},false);
      chassis.turnToHeading(-90, 500,{},false);
      chassis.setPose(chassis.getPose().x,wallDistance(true),chassis.getPose().theta);
      chassis.moveToPose(-24, 24, -90, 2000, {.forwards=false},false);
      pros::delay(600);
      mogo.set_value(true);
    
      /*
      chassis.moveToPoint(48, 24,  700,{},false);
    
      chassis.turnToHeading(90,500);
      chassis.moveToPose(-25, 24, 90, 1700, {.forwards=false,.maxSpeed=90},false);
      mogo.set_value(true);
      chassis.setPose(chassis.getPose().x, wallDistance(false), chassis.getPose().theta);
      pros::delay(100);
      chassis.turnToHeading(0,700,{},false);
      chassis.setPose(-wallDistance(false)+72,chassis.getPose().y , chassis.getPose().theta);
      chassis.moveToPose(-24, 46, 0, 700,{.minSpeed=100},false);
      chassis.moveToPose(-48, 96, 0,1500, {.lead=0.3,.minSpeed=100});
      chassis.moveToPoint(-60, 115,  1800, {});
      pros::delay(1150);
      ladybrown.move_relative(-143, 110);
      chassis.moveToPose(-40, 72, -30,1800,{.forwards=false});
      chassis.turnToHeading(-90,500,{},false);
      chassis.setPose(chassis.getPose().x,wallDistance(true),chassis.getPose().theta);
      chassis.moveToPose(-72, 72, -90, 2000, {.maxSpeed=70});
      //110 because atharvi wanted it 
      pros::delay (1000);
      intake.move_velocity(0);
      ladybrown.move_relative(-1200, 200);
      pros::delay(1000);
      ladybrown.move_relative(1200, 200);
      pros::delay(100);
      intake.move_velocity(600);
      pros::delay(1000);
      intake.move_velocity(0);
      pros::delay(500);
      ladybrown.move_relative(-1200, 200);
      pros::delay(500);
    
      chassis.setPose(chassis.getPose().x,wallDistance(true),chassis.getPose().theta);
      chassis.moveToPoint(-48, 72, 800, {.forwards=false});
      chassis.turnToHeading(180,500);
      intake.move_velocity(600);
      ladybrown.move_absolute(0, 200);
      chassis.moveToPoint(-45, 12, 2000,{.maxSpeed=80},false);
    
      pros::delay(200);
      chassis.turnToHeading(-75,500);
    
      chassis.moveToPoint(-60, 24,  700);
      chassis.moveToPose(-62, 10, 45, 2000, {.forwards=false},false);
      mogo.set_value(false);
    
      intake.move_velocity(0);
      chassis.moveToPose(0, 72, 45, 2000, {.earlyExitRange=2});
      chassis.moveToPose(24, 96, 45, 2500, {.maxSpeed=70});
      pros::delay(500);
      intake.move_velocity(600);
      pros::delay(500);
      chassis.moveToPose(24, 120, 0, 1200, {});
      intake.move_velocity(0);
      chassis.turnToHeading(90,500,{},false);
      chassis.setPose(chassis.getPose().x,144-wallDistance(true),chassis.getPose().theta);
      chassis.moveToPose(0, 120, 90, 1000, {.forwards=false});
      pros::delay(1000);
      mogo.set_value(true);
      intake.move_velocity(600);
      chassis.moveToPose(48, 120, 90, 2800, {});
      chassis.turnToHeading(0,500, {},false);
      chassis.setPose(72-wallDistance(false),chassis.getPose().y,chassis.getPose().theta);
      chassis.moveToPose(chassis.getPose().x, 132, 0, 2800, {.minSpeed=90});
      chassis.turnToHeading(-85, 500,{},false);
      mogo.set_value(false);
      chassis.moveToPose(60, 132, -85, 2800, {.forwards=false}, false);
      chassis.moveToPose(-24, 132, -85, 2800, {.lead =0.8,.minSpeed=90,.earlyExitRange=5});
      chassis.moveToPose(-72, 144, -85, 2800,{.minSpeed=90,.earlyExitRange=7});
      intake.move_velocity(-600);
      ladybrown.move_relative(-1200, 200);
      chassis.moveToPose(0, 72, -45, 2800,{.forwards=false,.minSpeed=90});
      */
    }
#pragma once

#include "api.h"
#include "lemlib/api.hpp"
#include "pros/adi.hpp"
#include "pros/distance.hpp"

// general setup

inline pros::Controller master(pros::E_CONTROLLER_MASTER); //controller

// drivetrain
inline pros::MotorGroup left_dt({19, -18, -20}, pros::MotorGearset::blue);    // left side
inline pros::MotorGroup right_dt({-6, 7, 9}, pros::MotorGearset::blue);  // right side

// drivetrain config for movement functions
inline lemlib::Drivetrain drivetrain(&left_dt,
							  &right_dt,
							  10.25,
							  lemlib::Omniwheel::NEW_325,
							  450,
							  2
);

inline pros::Rotation horizontalEnc(-15);
inline pros::Rotation verticalEnc(-16);
inline pros::Imu imu(5);

inline lemlib::TrackingWheel horizontalTrackingWheel(&horizontalEnc, lemlib::Omniwheel::NEW_2 * 24/25.2, 2.125);
inline lemlib::TrackingWheel verticalTrackingWheel(&verticalEnc, lemlib::Omniwheel::NEW_2 * 24/25.2, -0.625);

inline lemlib::OdomSensors sensors(&verticalTrackingWheel,
							nullptr,
							&horizontalTrackingWheel,
							nullptr,
							&imu
);

inline lemlib::ControllerSettings lateral_controller(8,//oportional gain (kP)
                                            1, // integral gain (kI)
                                        47, // derivative gain (kD)
                                         1,//windup
                                           0.25, // small error range, in inches
                                          50, // small error range timeout, in milliseconds
                                           1, // large error1range, in inches
                                         200, // large error range timeout, in milliseconds
                                              9// maximum acceleration (slew)
);

// angular PID controller
inline lemlib::ControllerSettings angular_controller(3.5, // proportional gain (kP) was 3.5
                                              /*1.5*/0.7, // integral gain (kI)
                                              /*28.5*/23, // derivative gain (kD)
                                              /*1.0167*/1, // anti windup
                                              0.7, // small error range, in degrees
                                              50, // small error range timeout, in milliseconds
                                              1.5, // large error range, in degrees
                                              150, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

// input curve for throttle input during driver control
inline lemlib::ExpoDriveCurve
    throttle_curve(3,    // joystick deadband out of 127
                   0,   // minimum output where drivetrain will move out of 127
                   1.017 // expo curve gain
    );

// input curve for steer input during driver control
inline lemlib::ExpoDriveCurve
    steer_curve(3,    // joystick deadband out of 127
                0,   // minimum output where drivetrain will move out of 127
                1.017 // expo curve gain
    );


inline lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateral_controller, // lateral PID settings
                        angular_controller, // angular PID settings
                        sensors, // odometry sensors
                        &throttle_curve,
                        &steer_curve
);

inline pros::Motor intake(-10, pros::MotorGearset::blue);
inline pros::MotorGroup ladybrown({-12, 21});
inline pros::adi::DigitalOut mogo('E');
inline pros::adi::DigitalOut leftDoinker('D');
inline pros::adi::DigitalOut intakeRaise('B');
inline pros::adi::DigitalOut rightDoinker('C');
inline pros::Optical intakeOptical(1);
inline pros::Distance intakeDistance_1(4);
inline pros::Distance intakeDistance_2(8);
inline pros::adi::DigitalOut doinkerMogo('A');
inline pros::Distance distanceRight(2);
inline pros::Distance distanceLeft(3);
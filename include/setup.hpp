#pragma once

#include "api.h"
#include "lemlib/api.hpp"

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

inline lemlib::ControllerSettings lateral_controller(5, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              100, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in inches
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in inches
                                              0, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

// angular PID controller
inline lemlib::ControllerSettings angular_controller(4, // proportional gain (kP) was 3.5
                                              /*1.5*/0.5, // integral gain (kI)
                                              /*28.5*/29, // derivative gain (kD)
                                              /*1.0167*/2, // anti windup//3
                                              0.7, // small error range, in degrees//0.7
                                              50, // small error range timeout, in milliseconds//50
                                              1.5, // large error range, in degrees//1.5
                                              150, // large error range timeout, in milliseconds//150
                                              0 // maximum acceleration (slew)//15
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
inline pros::adi::DigitalOut mogo('A');
inline pros::adi::DigitalOut leftDoinker('C');
inline pros::adi::DigitalOut rightDoinker('B');
inline pros::Optical intakeOptical(10);

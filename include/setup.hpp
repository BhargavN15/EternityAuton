#pragma once

#include "api.h"
#include "lemlib/api.hpp"

// general setup

inline pros::Controller master(pros::E_CONTROLLER_MASTER); //controller

// drivetrain
inline pros::MotorGroup left_dt({-11, -12, 13}, pros::MotorGearset::blue);    // left side
inline pros::MotorGroup right_dt({20, 19, -18}, pros::MotorGearset::blue);  // right side

// drivetrain config for movement functions
inline lemlib::Drivetrain drivetrain(&left_dt,
							  &right_dt,
							  12,
							  lemlib::Omniwheel::NEW_325,
							  450,
							  2
);

inline pros::Rotation horizontalEnc(3);
inline pros::Rotation verticalEnc(-4);
inline pros::Imu imu(5);

inline lemlib::TrackingWheel horizontalTrackingWheel(&horizontalEnc, lemlib::Omniwheel::NEW_2 /** 24/25.35*/, -1);
inline lemlib::TrackingWheel verticalTrackingWheel(&verticalEnc, lemlib::Omniwheel::NEW_2 /** 24/25.35*/, -0.5);

inline lemlib::OdomSensors sensors(&verticalTrackingWheel,
							nullptr,
							&horizontalTrackingWheel,
							nullptr,
							&imu
);

inline lemlib::ControllerSettings lateral_controller(10, // proportional gain (kP)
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
inline lemlib::ControllerSettings angular_controller(3.5, // proportional gain (kP) was 3.5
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

inline pros::Motor intake(17, pros::MotorGearset::green);
inline pros::MotorGroup ladybrown({-15, 16});
inline pros::adi::DigitalOut mogo('A');
inline pros::adi::DigitalOut leftDoinker('C');
inline pros::adi::DigitalOut rightDoinker('B');
inline pros::Optical intakeOptical(10);

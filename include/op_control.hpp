#pragma once



// drive controls
#include "autons.hpp"
void handleArcade();
void handleTank();
//void handleDriveCommands();
void garyDrive();
void neelDrive();

// doinker controls
void handleDoinkerCommands();
void handleOtherDoinkerCommands();

// intake controls
void handleIntakeCommands();

// mogo controls
void handleMogoCommands();

// alliance color toggle controls
void handleAllianceColorToggle();

// color sort function and global boolean
void wrapHandleConveyor();
inline bool _isAllianceColorBlue = false;

// ladybrown PID funciton
void wrapHandleLbCommands();

void engageAutoClamp();

float wallDistance();

void doinkerMogoClamp();

void rumble();


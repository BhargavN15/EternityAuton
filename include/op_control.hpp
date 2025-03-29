#pragma once

// drive controls
void handleArcade();
void handleTank();
void handleDriveCommands();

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

/* ------------------------------------------------------------------------ */
/*																			*/
/*		Module:			robot-config.cpp									*/
/*		Author: 		Ayaan Goswami (285C)								*/
/*		Created: 		July 2, 2026										*/
/* 		Description:	Competition Template								*/
/*																			*/
/* ------------------------------------------------------------------------ */

#include "main.h"
#include "lemlib/api.hpp"
#include "robot/robot-config.h"

/* TODO: list every device and its port here so the whole team knows the wiring
    SENSORS:
    - 1 IMU --> __

    MOTORS:
    - _x 11W: drive --> __, __, __ (left); __, __, __ (right)
    - _x 11W: intake --> __
    - _x 11W: lift --> __, __

    PISTONS:
    - 1x single-acting: piston --> _
*/

/* initialization of the controllers */
pros::Controller controller(pros::E_CONTROLLER_MASTER);     // main driver
pros::Controller partner(pros::E_CONTROLLER_PARTNER);       // second driver (fine to leave unplugged)

/* initialization of motors */
// note that ports can be negative (positive = counterclockwise, negative = clockwise)
pros::MotorGroup intake({/* DEFINE YOUR PORTS HERE */}, pros::MotorGearset::blue);    // intake motors
pros::MotorGroup lift({/* DEFINE YOUR PORTS HERE */}, pros::MotorGearset::green);     // lift motors (also works for an arm)

/* initialization of pistons */
pros::adi::DigitalOut piston(/* PISTON PORT HERE, SET AS 'A' FOR NOW */ 'A');        // rename to what the piston does (wing, clamp, etc.)

/* global variables */
bool piston_activated = false;  // true = extended, false = retracted
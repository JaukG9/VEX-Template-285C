/* ------------------------------------------------------------------------ */
/*																			*/
/*		Module:			main.cpp											*/
/*		Author: 		Ayaan Goswami (285C)								*/
/*		Created: 		July 2, 2026										*/
/* 		Description:	Competition Template								*/
/*																			*/
/* ------------------------------------------------------------------------ */

// include files from PROS, LemLib, and our custom files
#include "main.h"
#include "lemlib/api.hpp"
#include "robot/robot-config.h"
#include "robot/drivetrain.h"
#include "robot/functions.h"
#include "robot/odometry.h"
#include "robot/autos.h"


/* ------------------------------------------------------------------------ */
/*                       Pre-Autonomous (Initialize)                        */
/*                                                                          */
/*  You may want to perform some actions before the main program starts.    */
/*  Do them in the following function. Specifically, you can calibrate		*/
/*  and initialize the brain, any sensors, the chassis, and pneumatics.		*/
/*	This function is only called once, after the progam has started.        */
/*																			*/
/* ------------------------------------------------------------------------ */

void initialize(){
	// initialize the brain screen
	pros::lcd::initialize();

	// calibrate sensors (keep the robot still while the IMU calibrates)
	chassis.calibrate();

	// set pistons to their starting states
	piston.set_value(piston_activated);

	// start the lift PID task (the lift should be all the way down when the program starts)
	pros::Task run_lift(lift_PID);

	/* initialize any other sensors, pistons, or tasks here */
}


/* ------------------------------------------------------------------------ */
/*                       			Disabled		                        */
/*                       							                        */
/*	Runs while the robot is in the disabled state of the Field Management	*/
/*	System or the VEX Competition Switch, following either autonomous or	*/
/*	opcontrol. When the robot is enabled, this task will exit. Use if you	*/
/*	want to update the screen or change any variables between autonomous	*/
/*	and driver control phases of the match.									*/
/*                       							                        */
/* ------------------------------------------------------------------------ */

void disabled(){}


/* ------------------------------------------------------------------------ */
/*                       	Competition Initialize                          */
/*                                                                          */
/*  You may want to perform some actions before the main program starts,    */
/*  but only in 'competition' mode. Do them in the following function		*/
/*	which will only run after initialize() and when connected with the		*/
/*	Field Management System or the VEX Competition Switch. You may want		*/
/*	to use this for competition-specific initialization routines, such		*/
/*	as an autonomous selector on the LCD.									*/
/*																			*/
/* ------------------------------------------------------------------------ */

void competition_initialize(){
	// runs the autonomous selector
	pros::Task selector(autonSelector);
}


/* ------------------------------------------------------------------------ */
/*                       	   Autonomous Task	                            */
/*                                                                          */
/* 	Runs the user autonomous code. This function will be started in its 	*/
/*	own task with the default priority and stack size whenever the robot 	*/
/*	is enabled via the Field Management System or the VEX Competition 		*/
/*	Switch in the autonomous mode. Alternatively, this function may be 		*/
/*	called in initialize or opcontrol for non-competition testing purposes.	*/
/*																			*/
/* 	You must modify the code to add your own robot specific commands here.	*/
/*																			*/
/* ------------------------------------------------------------------------ */

void autonomous(){
	// erase screen for autonomous start
	pros::screen::erase();

	// run the selected autonomous routine (numbers come from autonSelector() in autos.cpp)
	switch(autonomousSelection){
		case 0: skip(); break;					// Skip
		case 1: left_auton(); break;			// Left, button 1
		case 2: right_auton(); break;			// Right, button 1
		case 3: /* call your function here */ break;	// Left, button 2
		case 4: /* call your function here */ break;	// Right, button 2
		case 5: /* call your function here */ break;	// Left, button 3
		case 6: /* call your function here */ break;	// Right, button 3
		case 7: /* call your function here */ break;	// Left, button 4
		case 8: /* call your function here */ break;	// Right, button 4
		case 9: skills(); break;				// Skills
		default: skip(); break;
	}
}


/* ------------------------------------------------------------------------ */
/*                       	  User Control Task	                            */
/*                                                                          */
/* 	Runs the operator control code. This function will be started in its 	*/
/*	own task with the default priority and stack size whenever the robot 	*/
/*	is enabled via the Field Management System or the VEX Competition 		*/
/*	Switch in the operator control mode.									*/
/*																			*/
/* 	You must modify the code to add your own robot specific commands here.	*/
/*																			*/
/* ------------------------------------------------------------------------ */

void opcontrol() {
	/* initialize any opcontrol specific variables here */
	bool manual_lifting = false;	// whether the driver is moving the lift right now


	/* run any one-time, start of opcontrol() code here */
	do_lift_PID = false;	// lift stays still (brake mode) until the driver moves it


	// infinite loop for inputs and robot control
	while (true) {
		// tank drive (you can switch to arcade() or others)
		tank();

		// intake (hold R1 to intake, R2 to outtake)
		if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){
			intake_control(127);
		}else if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
			intake_control(-127);
		}else{
			intake_brake();
		}

		// lift (hold L2 to raise, L1 to lower, then the PID holds it where the driver let go)
		bool L1 = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1);
		bool L2 = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2);
		if(L1 != L2){
			manual_lifting = true;
			lift_manual(L2);
		}else if(manual_lifting){
			manual_lifting = false;
			lift_pos(get_lift_pos());
		}else if(!do_lift_PID){
			lift.brake();
		}

		// piston (press A to toggle)
		if(controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)){
			piston_change();
		}

		/* run any other necessary robot functions based on controller input here */


		// print the robot's pose to the brain (useful for finding auton coordinates)
		lemlib::Pose pose = chassis.getPose();
		pros::lcd::print(0, "X: %.2f  Y: %.2f  Theta: %.2f", pose.x, pose.y, pose.theta);

		// 20ms downtime to prevent CPU starvation & resource exhaustion
		pros::delay(20);
	}
}
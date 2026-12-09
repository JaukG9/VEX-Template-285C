/* ------------------------------------------------------------------------ */
/*																			*/
/*		Module:			functions.cpp										*/
/*		Author: 		Ayaan Goswami (285C)								*/
/*		Created: 		July 2, 2026										*/
/* 		Description:	Competition Template								*/
/*																			*/
/* ------------------------------------------------------------------------ */

#include "main.h"
#include "lemlib/api.hpp"
#include "robot/drivetrain.h"
#include "robot/robot-config.h"
#include "robot/odometry.h"
#include "robot/functions.h"

/**
 * @brief translates controller input to drivetrain movements (tank)
 *
 * This function detects vertical movements on the joysticks of the controller, and
 * based on how much each joystick is moved up or down, supplies voltage to the drivetrain
 * motors of the corresponding side. The left side of the drive train is controlled by the
 * left joystick, and the right side of the drive train is controlled by the right joystick.
 * Down reverses the wheels, and up moves them forward. When the joysticks have unequal
 * magnitudes, the robot will turn in the direction of the one with the greater magnitude.
 * The vertical directional buttons on the controller can be used to move the drivetrain
 * at 85% speed in the forward (up arrow) or backwards (down arrow) direction.
 */
void tank(){
    int axisL = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);  // Gets amount forward/backward from left joystick
    int axisR = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y); // Gets amount forward/backward from right joystick

    // Checks if either of the vertical directional buttons are being pressed
    if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_UP)){
        axisL = 127 * .85;
        axisR = 127 * .85;
    }else if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)){
        axisL = -127 * .85;
        axisR = -127 * .85;
    }

    chassis.tank(axisL, axisR); // tank drive
}

/**
 * @brief translates controller input to drivetrain movements (arcade)
 *
 * This function uses the left joystick's vertical movement to drive the robot forward
 * and backward, and the right joystick's horizontal movement to turn it. Use this
 * instead of tank() in opcontrol() if the driver prefers arcade. The vertical directional
 * buttons work the same way as they do in tank().
 */
void arcade(){
    int throttle = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);  // Gets amount forward/backward from left joystick
    int turn = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);     // Gets the turn left/right from right joystick

    // Checks if either of the vertical directional buttons are being pressed
    if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_UP)){
        throttle = 127 * .85;
        turn = 0;
    }else if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)){
        throttle = -127 * .85;
        turn = 0;
    }

    chassis.arcade(throttle, turn); // arcade drive
}

/**
 * @brief runs the motors attached to the intake.
 *
 * This function runs the intake motors at a specified speed, where positive speeds
 * intake and negative speeds outtake.
 *
 * @param speed the speed to run the intake at, from -127 to 127.
 */
void intake_control(int speed){
    intake.move(speed);
}

/**
 * @brief stops the motors attached to the intake.
 *
 * This function stops the intake motors using their brake mode.
 */
void intake_brake(){
    intake.brake();
}

/**
 * @brief switches the state of the piston.
 *
 * This function first changes the global boolean variable piston_activated to
 * its opposite state (true or false), and then sets the piston to the new value
 * of piston_activated (true = extended, false = retracted).
 *
 * Copy this function for every piston on the robot (and rename it to match).
 */
void piston_change(){
    piston_activated = !piston_activated;
    piston.set_value(piston_activated);
}

/**
 * @brief gets lift motor pos (deg)
 * @return the average position of the lift motors
 *
 * Avg. position of the lift motors in degrees (0 at bottom, + = up). Motors that
 * are unplugged get skipped.
 */
double get_lift_pos(){
    double total = 0;
    int count = 0;
    for(double pos : lift.get_position_all()){
        if(std::isfinite(pos)){
            total += pos;
            count++;
        }
    }
    if(count == 0) return 0;
    return total / count;
}

/**
 * @brief set lift to a designated position
 * @param[in] position the designated position (in motor degrees) to move to
 *
 * Turns on the lift PID and sets its target to the inputted position.
 */
void lift_pos(double position){
    do_lift_PID = true;
    lift_target = position;
}

/**
 * @brief manually run lift
 * @param[in] up whether to lift up (true) or down (false)
 *
 * Turns off the lift PID and moves the lift up or down (change the speeds as needed).
 */
void lift_manual(bool up){
    do_lift_PID = false;
    lift.move(up ? 127 : -127);
}

// IMPLEMENT ANY OTHER ROBOT FUNCTIONS HERE
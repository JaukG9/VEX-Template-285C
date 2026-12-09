/* ------------------------------------------------------------------------ */
/*																			*/
/*		Module:			odometry.cpp										*/
/*		Author: 		Ayaan Goswami (285C)								*/
/*		Created: 		July 2, 2026										*/
/* 		Description:	Competition Template								*/
/*																			*/
/* ------------------------------------------------------------------------ */

#include "main.h"
#include "lemlib/api.hpp"
#include "robot/robot-config.h"
#include "robot/drivetrain.h"
#include "robot/odometry.h"
#include "robot/functions.h"

/* ODOMETRY FOR THE DRIVETRAIN */
pros::Imu imu(/* IMU PORT HERE, SET AS 1 FOR NOW */ 1);

/* ADD TRACKING WHEELS AS NEEDED (uncomment and set ports, then swap them in for the nullptrs below) */
// offset = distance from the tracking center (left/behind = negative, right/in front = positive)
// pros::Rotation vertical_sensor(/* PORT */ 0);
// lemlib::TrackingWheel vertical_tracking_wheel(&vertical_sensor, lemlib::Omniwheel::NEW_2, /* offset */ 0);
// pros::Rotation horizontal_sensor(/* PORT */ 0);
// lemlib::TrackingWheel horizontal_tracking_wheel(&horizontal_sensor, lemlib::Omniwheel::NEW_2, /* offset */ 0);

// odometry settings
lemlib::OdomSensors sensors(
    nullptr,                    // vertical tracking wheel 1 (&vertical_tracking_wheel)
    nullptr,                    // vertical tracking wheel 2
    nullptr,                    // horizontal tracking wheel 1 (&horizontal_tracking_wheel)
    nullptr,                    // horizontal tracking wheel 2
    &imu                        // inertial sensor
);

/* TUNE LATERAL & ANGULAR PID THROUGH LEMLIB'S DOCS AT https://lemlib.readthedocs.io/en/stable/tutorials/4_pid_tuning.html */
//lateral PID controller
lemlib::ControllerSettings lateral_controller(0, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              0, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in inches
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in inches
                                              0, // large error range timeout, in milliseconds
                                              0  // maximum acceleration (slew)
);

// angular PID controller
lemlib::ControllerSettings angular_controller(0, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              0, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in degrees
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in degrees
                                              0, // large error range timeout, in milliseconds
                                              0  // maximum acceleration (slew)
);

// steering curve, change values until it feels right
lemlib::ExpoDriveCurve steer_curve(10,      // joystick deadband out of 127
                                   10,      // minimum output where drivetrain will move out of 127
                                   1.019    // expo curve gain
);

// chassis
CustomChassis chassis(drivetrain,           // drivetrain settings
                      lateral_controller,   // lateral PID settings
                      angular_controller,   // angular PID settings
                      sensors,              // odometry sensors
                      &steer_curve,         // throttle curve
                      &steer_curve          // steer curve
);

/* ODOMETRY FOR THE LIFT */
// PID constants (in mV), TUNE THESE FOR YOUR LIFT
const double kP = 0;        // mV per degree of error
const double kI = 0;        // mV per degree * second of leftover error (only counts within I_RANGE)
const double kD = 0;        // mV per deg/s of lift speed
const double kG = 0;        // constant mV to hold the lift up against gravity (0 if it doesn't fall)
const double I_RANGE = 0;   // degrees from the target where the integral starts counting

double lift_target = 0.0;
bool do_lift_PID = false;

/**
 * @brief run lift PID
 *
 * Use PID constants and math to hold the lift at lift_target (in motor degrees).
 * Only runs while do_lift_PID is true, so driver control can take over the motors.
 */
void lift_PID(void*){
    const int dt = 10;
    const double max_volts = 12000;

    // zero the encoders with the lift at the bottom, in degrees
    lift.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);
    lift.tare_position_all();
    pros::delay(20);

    // values to use in PID calculations
    double integral = 0.0;
    double prev_pos = get_lift_pos();

    while(true){
        double pos = get_lift_pos();
        double velocity = (pos - prev_pos) / (dt / 1000.0);
        prev_pos = pos;

        if(do_lift_PID){
            double error = lift_target - pos;

            // only build up the integral close to the target, so it doesn't wind up on big moves
            if(std::abs(error) < I_RANGE){
                integral += error * dt / 1000.0;
            }else{integral = 0;}

            // calc PID (derivative uses the lift's speed so a new target doesn't cause a jump)
            double output = kP * error + kI * integral - kD * velocity + kG;
            lift.move_voltage(std::clamp(output, -max_volts, max_volts));
        }else{
            integral = 0;
        }

        pros::delay(dt);
    }
}
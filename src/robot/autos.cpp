/* ------------------------------------------------------------------------ */
/*																			*/
/*		Module:			autos.cpp											*/
/*		Author: 		Ayaan Goswami (285C)								*/
/*		Created: 		July 2, 2026										*/
/* 		Description:	Competition Template								*/
/*																			*/
/* ------------------------------------------------------------------------ */

#include "main.h"
#include "lemlib/api.hpp"
#include "robot/robot-config.h"
#include "robot/odometry.h"
#include "robot/functions.h"
#include "robot/autos.h"

/**
 * @brief runs the skip autonomous.
 *
 * Moves the robot forward 6 inches while our alliance partner runs a solo AWP
 * autonomous, such that the robot is not touching the starting zone by the end
 * of the autonomous phase. Change this to fit the season's rules.
 */
void skip(){
    chassis.setPose(0, 0, 0);
    chassis.moveToPoint(0, 6, 1000);    // move off of the starting line
}

/**
 * @brief runs the programming skills autonomous.
 *
 * Write your skills autonomous code here.
 */
void skills(){
    // set the starting pose (x, y, heading) before moving
    chassis.setPose(0, 0, 0);

    /* write your skills route here, e.g.
    chassis.chainToPoint(0, 24, 1000);
    chassis.chainToHeading(90, 800);
    chassis.moveToPoint(24, 24, 1000, {.forwards = false});
    chassis.waitUntilDone();
    piston_change();
    */
}

/**
 * @brief runs the left side autonomous.
 *
 * Write your left side autonomous code here (copy this function for more left autons).
 */
void left_auton(){
    chassis.setPose(0, 0, 0);
}

/**
 * @brief runs the right side autonomous.
 *
 * Write your right side autonomous code here (copy this function for more right autons).
 */
void right_auton(){
    chassis.setPose(0, 0, 0);
}

/* write any other autonomous routines here */

/**
 * @brief displays auton selector so user can select autos from one program
 *
 * Uses custom Button object to display 4 buttons to the screen where the user can
 * choose which auton they use. The first screen displays options like (1) Left,
 * (2) Right, (3) Skip, and (4) Skills. Options (3) and (4) choose their respective
 * autonomous routines. Options (1) and (2) display up to 4 autons for that side, plus
 * a Back button to return to the first screen. Once an auton is picked, its name is
 * shown on the controller screen. Buttons with no text can't be picked.
 *
 * Change to accomodate your number and types of autonomous routines
 */
int autonomousSelection = 0;    // default autonomous selection if nothing gets picked (0 = skip)

void autonSelector(void*){
    // initialize variables
    int autonomousType = -1;            // left, right, skip, skills (-1 = none yet)
    bool autonSelected = false;         // initially unselected
    std::string autonName = "";         // name shown on the controller once picked

    Button autonType[] = {
        /*  Button(x, y, width, height, text, bg_color, text_color)  */
        Button(10, 10, 225, 105, "Left", pros::Color::pale_violet_red, pros::Color::black),
        Button(245, 10, 225, 105, "Right", pros::Color::cyan, pros::Color::black),
        Button(10, 125, 225, 105, "Skip", pros::Color::white, pros::Color::black),
        Button(245, 125, 225, 105, "Skills", pros::Color::light_green, pros::Color::black)
    }; // create a new selection of 4 auton types

    Button leftAutons[] = {
        // up to 4 left autons (leave the text empty for unused slots)
        Button(10, 10, 225, 90, "Left Auton", pros::Color::peach_puff, pros::Color::black),
        Button(245, 10, 225, 90, "", pros::Color::peach_puff, pros::Color::black),
        Button(10, 105, 225, 90, "", pros::Color::peach_puff, pros::Color::black),
        Button(245, 105, 225, 90, "", pros::Color::peach_puff, pros::Color::black)
    };
    Button rightAutons[] = {
        // up to 4 right autons (leave the text empty for unused slots)
        Button(10, 10, 225, 90, "Right Auton", pros::Color::peach_puff, pros::Color::black),
        Button(245, 10, 225, 90, "", pros::Color::peach_puff, pros::Color::black),
        Button(10, 105, 225, 90, "", pros::Color::peach_puff, pros::Color::black),
        Button(245, 105, 225, 90, "", pros::Color::peach_puff, pros::Color::black)
    };
    Button back(10, 200, 460, 30, "Back", pros::Color::dark_gray, pros::Color::white);

    // keep showing the selector until an auton is picked or the robot gets enabled
    while(!autonSelected && pros::competition::is_disabled()){
        // gray background
        pros::screen::set_pen(pros::Color::light_gray);
        pros::screen::fill_rect(0, 0, 480, 240);

        // render the buttons and check for presses on the screen
        autonomousType = -1;
        while(autonomousType < 0 && pros::competition::is_disabled()){
            for(int i = 0; i < 4; i++){
                autonType[i].render();
                if(autonType[i].isClicked()){
                    autonomousType = i;
                }
            }
            pros::delay(20);
        }
        pros::screen::erase();

        // based on the first selection, choose
        Button* auton = nullptr;
        switch(autonomousType){
            case 0: auton = leftAutons; break;                                                      // Left autons (for next selection)
            case 1: auton = rightAutons; break;                                                     // Right autons (for next selection)
            case 2: autonomousSelection = 0; autonName = "Skip"; autonSelected = true; break;       // Skip auton
            case 3: autonomousSelection = 9; autonName = "Skills"; autonSelected = true; break;     // Skills auton
            default: break;                                                                         // robot got enabled
        }

        // if auton hasn't already been selected, display the 4 autons for that side + Back
        bool goBack = false;
        while(auton != nullptr && !autonSelected && !goBack && pros::competition::is_disabled()){
            for(int i = 0; i < 4; i++){
                if(!auton[i].text.empty() && auton[i].isClicked()){
                    autonomousSelection = i * 2 + 1 + autonomousType;   // left = 1, 3, 5, 7 & right = 2, 4, 6, 8
                    autonName = auton[i].text;
                    auton[i].buttonColor = pros::Color::medium_violet_red;
                    autonSelected = true;
                }
                auton[i].render();
            }
            back.render();
            if(back.isClicked()){
                goBack = true;
            }

            pros::delay(20);
        }
    }

    // show the picked auton on the controller so the driver can double check it
    if(autonSelected){
        controller.print(0, 0, "Auton: %s", autonName.c_str());
    }

    /* ------------------------------------------------------------------------ */
    /*  BY THE END OF THIS FUNCTION, autonomousSelection SHOULD BE ASSIGNED     */
    /*  A VALUE FOR USE IN main.cpp                                             */
    /* ------------------------------------------------------------------------ */
}
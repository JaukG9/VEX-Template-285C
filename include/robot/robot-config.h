#pragma once

#include "main.h"
#include "lemlib/api.hpp"

extern pros::Controller controller;
extern pros::Controller partner;

extern pros::MotorGroup intake;
extern pros::MotorGroup lift;

extern pros::adi::DigitalOut piston;

extern bool piston_activated;
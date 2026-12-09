#pragma once

#include "main.h"
#include "lemlib/api.hpp"
#include "robot/robot-config.h"

void tank();
void arcade();

void intake_control(int speed);
void intake_brake();

void piston_change();

double get_lift_pos();
void lift_pos(double position);
void lift_manual(bool up);
# VEX V5 Template

![PROS 4.2.2](https://img.shields.io/badge/PROS-4.2.2-orange)
![LemLib 0.5.6](https://img.shields.io/badge/LemLib-0.5.6-blue)

A starting-point VEX V5 robot code template built by Team 285C (Discobots Chaos), using [PROS](https://pros.cs.purdue.edu/) as the runtime/build system and [LemLib](https://lemlib.readthedocs.io/en/stable/) for odometry and PID-based motion control.

This is a **template repo**, not a finished robot program. The goal is to skip re-writing the same competition boilerplate (lifecycle callbacks, drivetrain/odometry setup, an autonomous selector) at the start of every season and instead start from a working skeleton.

> **This README is a fill-in template too.** Once you start a new season, replace every `___` with your robot's real info, and delete this note and the [Starting a new season](#starting-a-new-season) section.

This is the code for **___**, the robot VEX team 285C is running in the 20__-__ V5RC season, *___*. It's C++ on PROS, and LemLib handles odometry and the basic drive motions.

On top of LemLib, the template comes with:

- A motion chaining layer that works out exit speeds from the robot's real top speed and braking
- A voltage-based PID task for a lift (or arm) with gravity feedforward
- A touchscreen auton selector on the V5 brain with a Back button, which shows the picked auton on the controller
- Tank and arcade drive, intake controls, and a piston toggle, all ready to rename for the season

## Contents

- [Starting a new season](#starting-a-new-season)
- [Season log](#season-log)
- [The robot](#the-robot)
- [Driver controls](#driver-controls)
- [Autonomous routines](#autonomous-routines)
- [How the code works](#how-the-code-works)
- [Project layout](#project-layout)
- [Building and uploading](#building-and-uploading)
- [Roadmap](#roadmap)
- [Credits](#credits)

## Starting a new season

Everything that needs a real number is set to `0` (or left blank) with a comment, so nothing moves until it's set up. Go through these in order:

1. **Make a copy.** Click **"Use this template"** on GitHub (or clone the repo) to start a new project from this base.
2. **Rename the project.** Change `project_name` in [project.pros](project.pros) (currently `"V5 Template"`) and the title of this README.
3. **Ports.** Fill in the drive motor ports in [drivetrain.cpp](src/robot/drivetrain.cpp), the intake, lift, and piston ports in [robot-config.cpp](src/robot/robot-config.cpp), and the IMU port in [odometry.cpp](src/robot/odometry.cpp). Negative ports reverse a motor. Write the full wiring in the TODO list at the top of `robot-config.cpp`.
4. **Drivetrain.** Set the track width, wheel size, drivetrain rpm, and horizontal drift in `drivetrain.cpp`.
5. **Tracking wheels (if any).** Uncomment them in `odometry.cpp` and swap them in for the `nullptr`s in `sensors`.
6. **Drive PID.** Tune the lateral and angular controllers in `odometry.cpp` with [LemLib's PID tuning guide](https://lemlib.readthedocs.io/en/stable/tutorials/4_pid_tuning.html).
7. **Motion chaining.** Set the four `CHAIN_` constants in [odometry.h](include/robot/odometry.h) (see [Motion chaining](#motion-chaining)). Until then, the `chainTo` functions act like the normal LemLib motions.
8. **Lift PID.** Tune `kP`, `kI`, `kD`, `kG`, and `I_RANGE` at the bottom of `odometry.cpp` (see [Lift PID](#lift-pid)). If the robot has no lift, delete the lift code and the `run_lift` task in `initialize()`.
9. **Mechanisms.** Rename `intake`, `lift`, and `piston` to match the robot. Copy `piston_change()` and `piston_activated` for every piston.
10. **Autons.** Write the routines in [autos.cpp](src/robot/autos.cpp), name their buttons in `autonSelector()`, and call them in the `switch` in [main.cpp](src/main.cpp).

## Season log

| Date | Event | Result |
| --- | --- | --- |
| ___ | ___ | ___ |

## The robot

___ runs a ___-motor drive, ___. Everything below matches what's set in [robot-config.cpp](src/robot/robot-config.cpp), [drivetrain.cpp](src/robot/drivetrain.cpp), and [odometry.cpp](src/robot/odometry.cpp).

### Drivetrain

| Spec | Value |
| --- | --- |
| Motors | ___x 11W, ___ cartridge (___ rpm) |
| Gearing | ___:___, for ___ rpm at the wheels |
| Wheels | ___" omnis |
| Track width | ___" |

### Ports

**Motors**

| Device | Port(s) | Notes |
| --- | --- | --- |
| Left drive | ___ | ___ cartridge |
| Right drive | ___ | ___ cartridge |
| Intake | ___ | ___ cartridge |
| Lift | ___ | ___ cartridge |

**Sensors**

| Device | Port | Notes |
| --- | --- | --- |
| Inertial sensor (IMU) | ___ | Heading for odometry |

**Pneumatics (3-wire ports)**

| Device | Port |
| --- | --- |
| ___ | ___ |

## Driver controls

The template uses tank drive on the main controller. To switch to arcade, call `arcade()` instead of `tank()` in `opcontrol()`.

| Input | What it does |
| --- | --- |
| Left stick (up/down) | Left side of the drive |
| Right stick (up/down) | Right side of the drive |
| Up arrow | Drive straight forward at 85% power |
| Down arrow | Drive straight backward at 85% power |
| R1 (hold) | Intake |
| R2 (hold) | Outtake |
| L2 (hold) | Raise the lift |
| L1 (hold) | Lower the lift |
| A (press) | Toggle the piston |

When the driver lets go of L1/L2, the lift PID holds the lift where it stopped.

The sticks go through LemLib's exponential drive curve with a deadband of 10 (out of 127). The robot's position (x, y, heading) prints on the brain screen during driver control, which helps when you're finding coordinates for autons.

## Autonomous routines

### Picking a routine

The selector shows up on the brain screen when the robot is plugged into a field controller or competition switch. The first page has four buttons: **Left**, **Right**, **Skip**, and **Skills**. Picking Left or Right opens a second page with up to four routines for that side and a **Back** button. Buttons with no name can't be picked. Once a routine is picked, its name shows on the controller screen. If nothing gets picked, the robot runs ___.

Each button maps to a number that the `switch` in `autonomous()` uses:

| Button | Number |
| --- | --- |
| Skip | 0 |
| Left page, buttons 1-4 | 1, 3, 5, 7 |
| Right page, buttons 1-4 | 2, 4, 6, 8 |
| Skills | 9 |

### Routines

| Routine | Starting pose (x, y, heading) | What it does |
| --- | --- | --- |
| Skip | (0, 0, 0°) | Drives forward 6" and stops. |
| ___ | (___, ___, ___°) | ___ |
| Skills | (___, ___, ___°) | ___ |

Coordinates are in inches using LemLib's field frame. All routines are in [autos.cpp](src/robot/autos.cpp).

## How the code works

### Motion chaining

When a robot stops all the way between moves, it wastes time. LemLib can carry speed from one motion into the next with `minSpeed` and `earlyExitRange`, but picking those numbers by hand for every move gets old fast. `CustomChassis` in [odometry.h](include/robot/odometry.h) works them out for each motion.

It adds `chainToPoint`, `chainToPose`, and `chainToHeading`. Each one waits for the last motion to finish, then calls the matching LemLib motion with the chaining values filled in:

```cpp
chassis.chainToPoint(48, -26, 1200);
chassis.chainToHeading(90, 800);
chassis.chainToPoint(64, -56, 1000, {.forwards = false, .maxSpeed = 90});
```

Pass `.chain = false` to make one motion stop all the way.

For a move of distance `d`, the code first finds how fast the robot can actually get before it has to start braking. It keeps a fraction of that speed (the carry) going into the next motion, then figures out how far ahead of the target it needs to exit to still slow down in time:

```text
reachable  = min( sqrt(2 * accel * d), topSpeed * maxSpeed / 127 )
carry      = reachable * carryFraction
minSpeed   = carry / topSpeed * 127
exitRange  = min( carry^2 / (2 * accel), d / 2 )
```

`topSpeed` comes from the drivetrain settings (rpm, wheel size, track width), so the numbers stay right if the drive changes. If any of them (or the constants below) are 0, chaining turns off and the robot stops at every point.

| Constant | Lateral | Angular |
| --- | --- | --- |
| Max deceleration | ___ in/s² | ___ °/s² |
| Carry fraction | ___ | ___ |

A good place to start is a carry of 0.5 (lateral) and 0.25 (angular), then raise the deceleration until the robot overshoots, and back off.

### Lift PID

The lift measures its position from the motor encoders in degrees, which get zeroed when the program starts. The PID loop runs every 10 ms in its own task and sends voltage straight to the motors:

| Term | Value | What it's for |
| --- | --- | --- |
| kP | ___ mV per degree | Main push toward the target |
| kI | ___ mV per degree-second | Fixes small leftover error, only counts within `I_RANGE` of the target |
| kD | ___ mV per deg/s | Damps against the lift's speed |
| kG | ___ mV | Constant hold against gravity |

To tune it, raise `kG` until the lift just barely holds itself up, then raise `kP` until it gets to the target quickly, add `kD` to stop overshoot, and only add `kI` if it keeps stopping short.

In autons, call `lift_pos(degrees)` to move the lift. In driver control, holding L1/L2 turns the PID off and drives the lift directly, and letting go turns it back on at the current position.

The PID task is in [odometry.cpp](src/robot/odometry.cpp), and the helpers are in [functions.cpp](src/robot/functions.cpp).

### Auton selector

The selector uses a small `Button` class in [autos.h](include/robot/autos.h). Each button draws itself on the brain and checks for touches. It waits for the finger to lift before counting the press, so one tap can't select two things. The selector stops on its own once the robot is enabled.

### Sharing code between files

Any new variables, objects, functions, or other things you want to use in other files should be externed in the corresponding `.h` file, using the framework `extern var_type var_name` or `extern function()`. For example, the `autonomousSelection` variable is already externed in [autos.h](include/robot/autos.h) through `extern int autonomousSelection` for use in the main file.

## Project layout

```text
template/
├── include/
│   ├── main.h
│   └── robot/
│       ├── robot-config.h   # controllers, motors, pistons
│       ├── drivetrain.h
│       ├── odometry.h       # CustomChassis with motion chaining
│       ├── functions.h      # driver helpers and lift helpers
│       └── autos.h          # routines and the Button class
├── src/
│   ├── main.cpp             # initialize, autonomous, opcontrol
│   └── robot/
│       ├── robot-config.cpp
│       ├── drivetrain.cpp   # drive motors and drivetrain settings
│       ├── odometry.cpp     # chassis setup, drive PID, lift PID
│       ├── functions.cpp
│       └── autos.cpp        # routines and the auton selector
├── firmware/                # PROS kernel and LemLib libraries
├── project.pros
└── Makefile
```

## Building and uploading

You need [VS Code](https://code.visualstudio.com/) with the [PROS extension](https://marketplace.visualstudio.com/items?itemName=sigbots.pros) (the standalone PROS CLI also works). The PROS kernel (4.2.2) and LemLib (0.5.6) are already in the repo, so there's nothing else to install. The V5 Brain and Controller need VEXos updated to match the PROS kernel this project targets (kernel 4.2.2, per `project.pros`). The template assumes you know the basics of C++, PROS, and LemLib; it isn't a tutorial for any of them.

1. Clone the repo and open the project folder in VS Code.
2. The PROS extension picks up `project.pros` on its own.
3. Plug the brain or controller into your computer over USB.
4. In the PROS sidebar, click **Build and Upload**. From the CLI, run `pros make` then `pros upload`.

Before a match:

- **Lift all the way down when the program starts.** The lift encoders zero on startup, so if the lift is up, every position after that is off.
- **Keep the robot still for the first couple of seconds.** The IMU calibrates in `initialize()`, and moving it during calibration throws off the heading.

## Roadmap

- ___

## Credits

Built by Ayaan Goswami for Team 285C, on top of [PROS](https://pros.cs.purdue.edu/) and [LemLib](https://lemlib.readthedocs.io/en/stable/).
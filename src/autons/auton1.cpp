#include "config.hpp"
#include "main.h"
#include "lemlib/api.hpp"
#include "autons/api.hpp"
#include <cmath>

constexpr double LIFT_MIN = 5;
constexpr double LIFT_MAX = 3000;
constexpr double BANSHEE_ANGLE = 380; // degrees from the start position

void run_outtake_reverse(int ms)
{
    outtake.move(127);
    pros::delay(ms);
    outtake.move(0);
}

void run_outtake(int ms)
{
    outtake.move(127); // same direction as your L2 button
    pros::delay(ms);
    outtake.move(0);
}

void run_banshee()
{
    banshee.move_absolute(-BANSHEE_ANGLE, 220);
}

void run_lift_up_to(int position)
{
    lift_mg.move(127);
    while (lift_mg.get_position() < position)
    {
        pros::delay(20);
    }
    lift_mg.brake();
}

void run_lift_down_to(int position)
{
    lift_mg.move(-127);
    while (lift_mg.get_position() > position)
    {
        pros::delay(20);
    }
    lift_mg.brake();
}

void autonomous()
{
    chassis.setPose(0, -60.6, 180);
    chassis.moveToPoint(0, -47.1, 3000, {.forwards = false}, false);
    chassis.moveToPoint(0, -70.6, 1000, {.forwards = true}, false);
    chassis.moveToPoint(0, -47.1, 3000, {.forwards = false}, false);
    chassis.moveToPoint(0, -70.6, 1000, {.forwards = true}, false);
    chassis.moveToPoint(0, -45.2, 3000, {.forwards = false}, false);
    run_banshee();
    chassis.moveToPoint(23.5, -47.1, 3000, {.forwards = false}, false);
    run_outtake_reverse(1000);
    run_outtake(1000);
    chassis.moveToPoint(23.5, -23.5, 3000, {.forwards = false}, false);
    run_lift_up_to(1000);
    run_banshee();
    run_lift_down_to(5);

    /*
    //programming skills
    void autonomous()
    {
        chassis.setPose(0, -60.6, 180);
        chassis.moveToPoint(0, -47.1, 3000, {.forwards = false}, false);
        chassis.moveToPoint(0, -70.6, 1000, {.forwards = true}, false);
        chassis.moveToPoint(0, -47.1, 3000, {.forwards = false}, false);
        chassis.moveToPoint(0, -70.6, 1000, {.forwards = true}, false);
        chassis.moveToPoint(0, -45.2, 3000, {.forwards = false}, false);
        run_banshee();
        chassis.moveToPoint(21.5, -47.1, 3000, {.forwards = false}, false);
        run_outtake_reverse(3000);
        run_outtake(1000);
        chassis.moveToPoint(0, 0, 3000, {.forwards = false}, false);

        /*
            chassis.setPose(0, -60.6, 180);
           run_banshee(1000); // move banshee
           drive(-12);        // forward 12 inches
           drive(12);
           drive(-12); // forward 12 inches
           drive(12);
           drive(-24);
           turn(90);   // turn right 90
           drive(-24); // forward 12 inches
           run_outtake(1000);
           */
}

/*
void show_auton()
{
    pros::lcd::print(6, "Auton: %s", auton_names[selected_auton]);
    pros::lcd::set_text(7, "<- prev          next ->");
}

void on_left_button() // left screen button = previous
{
    selected_auton = (selected_auton + AUTON_COUNT - 1) % AUTON_COUNT;
    show_auton();
}

void on_right_button() // right screen button = next
{
    selected_auton = (selected_auton + 1) % AUTON_COUNT;
    show_auton();
}
*/
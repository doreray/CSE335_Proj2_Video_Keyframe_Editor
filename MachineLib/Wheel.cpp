/**
 * @file Wheel.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "pulley.h"
#include "Wheel.h"

#include "Machine.h"

/// Ratio to scale down distance to be traveled
double const DistanceRatio = 0.5;

/**
 * Constructor
 * @param radius Radius of the wheel
 */
Wheel::Wheel(double radius) : Pulley(radius)
{
}

/**
 * Rotate wheel from pulley rotation
 * @param rotation Rotation of the wheel
 */
void Wheel::Rotate(double rotation)
{
    double delta = rotation - mLastRotation;
    mLastRotation = rotation;

    // Rotation logic from pulley
    Pulley::Rotate(rotation);

    // Move the machine
    double distance = delta * 2 * M_PI * GetRadius() * DistanceRatio;

    auto pos = GetMachine()->GetLocation();

    GetMachine()->SetLocation(wxPoint(pos.x + distance, pos.y));

    /// Store the rotation in machine
    GetMachine()->SetWheelRotation(rotation);
}

/**
 * Get rotation from the machine and spins the wheel that is not connected to another rotation source
 * @param elapsed Time that has passed
 */
void Wheel::Update(double elapsed)
{
    // get rotation from machine
    double rotation = GetMachine()->GetWheelRotation();

    // rotate visually (this spins the wheel)
    Pulley::Rotate(rotation);
}

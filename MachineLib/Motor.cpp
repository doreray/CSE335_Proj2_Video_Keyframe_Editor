/**
 * @file Motor.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Motor.h"
#include "Consts.h"
#include "Machine.h"

/// Constant for the shaft radius
const double BasicRotorRadius = 10.0;

/**
 * Constructor
 * @param imagesDir Image directory to get the motor image
 */
Motor::Motor(std::wstring imagesDir)
{
    SetImage(imagesDir + L"/motor3.png");

    Rectangle(0, 0, mSize, mSize);

    // Set up rotor(shaft)
    mRotor.SetImage(imagesDir + L"/shaft.png");
    mRotor.Circle(BasicRotorRadius);
}

/**
 * Update the movement of the motor
 * @param elapsed Elapsed time
 */
void Motor::Update(double elapsed)
{
    // Get rotation from elapsed time and speed
    mRotation += elapsed * mSpeed;

    // Rotate the rotation sink
    mRotationSource.Rotate(mRotation);
}

/**
 * Draw the motor
 * @param graphics Graphics context
 */
void Motor::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    ///Get machine location
    auto machineLocation = GetMachine()->GetLocation();
    int x = machineLocation.x + GetPosition().x;
    int y = machineLocation.y + GetPosition().y;

    //Draw the motor
    DrawPolygon(graphics, x, y, 0);

    //Draw the rotor
    mRotor.DrawPolygon(graphics, x + mSize/2, y - mSize/2, mRotation);
}

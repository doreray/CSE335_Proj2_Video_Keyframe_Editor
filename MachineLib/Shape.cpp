/**
 * @file Shape.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Shape.h"
#include "Component.h"
#include "IRotationSink.h"
#include "Machine.h"

/**
 * Constructor
 */
Shape::Shape()
{

}

/**
 * Handle rotation from the source
 * @param rotation New rotation value
 */
void Shape::Rotate(double rotation)
{
    mRotation = rotation;
}

/**
 * Draw the shape
 * @param graphics Graphics context
 */
void Shape::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    ///Get machine location
    auto machineLocation = GetMachine()->GetLocation();
    int x = machineLocation.x + GetPosition().x;
    int y = machineLocation.y + GetPosition().y;

    DrawPolygon(graphics, x, y, mRotation);
}
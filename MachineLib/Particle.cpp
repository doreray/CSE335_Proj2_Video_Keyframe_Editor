/**
 * @file Particle.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Particle.h"

/// Gravity in pixels per second
const float Gravity = 25;

/**
 * Constructor
 * @param x X position of particle
 * @param y Y position of particle
 * @param vx X velocity of particle
 * @param vy Y velocity of particle
 * @param lifetime Lifetime of particle
 * @param color color of particle
 */
Particle::Particle(double x, double y, double vx, double vy, double lifetime, wxColour color) :
mX(x), mY(y), mVelocityX(vx), mVelocityY(vy), mLifetime(lifetime), mColor(color)
{
    Circle(2);
}

/**
 * Draw the particle as a polygon circle
 * @param graphics Graphics used to draw
 */
void Particle::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    SetColor(mColor);
    DrawPolygon(graphics, mX, mY, 0);
}

/**
 * Update the particle state
 * @param elapsed Time that has passed
 */
void Particle::Update(double elapsed)
{
    mVelocityY += Gravity * elapsed;

    mX += mVelocityX * elapsed;
    mY += mVelocityY * elapsed;

    mLifetime -= elapsed;
}

/**
 * @file Rocket.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Rocket.h"
#include "RocketLauncher.h"
#include "Machine.h"
#include "Particle.h"

/// Gravity in pixels per second
const float Gravity = 25;

/// Width of rocket
const double Width = 10;

/// Height of rocket
const double Height = 36;

/// Particle velocity
const double ParticleVelocity = 30.0;

/// Minimum lifetime of particle in seconds
const double MinLifetime = 0.5;

/// Maximum lifetime of particle in seconds
const double MaxLifetime = 1.5;

/// Number of particles
const double NumberOfParticles = 30;

/**
 * MSU Green Color
 * @return Color in rgb value of MSU Signature green and white as a wxColour
 */
wxColour MSUGreen (40, 84, 20);

/**
 * Constructor
 * @param launcher Rocket Launcher that this rocket is being shot from
 */
Rocket::Rocket(RocketLauncher *launcher) : mRocketLauncher(launcher)
{
    mAngle = launcher->GetAngle();
    Rectangle(-Width/2,-Height/2,Width, Height);

    mState = RocketState::Flying;
}

/**
 * Draw the rocket as a polygon
 * @param graphics Graphics used to draw
 */
void Rocket::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    // Only draw the rocket if it is still flying
    if (mState == RocketState::Flying)
    {
        auto pos = GetPosition();
        DrawPolygon(graphics, pos.x, pos.y, mAngle);
    } else if (mState == RocketState::Exploded)
    {
        for (auto particle : mParticles)
        {
            particle->Draw(graphics);
        }
    }
}

/**
 * Set rocket velocity
 * @param velocityX New Velocity to set for x
 * @param velocityY New Velocity to set for y
 */
void Rocket::SetVelocity(double velocityX, double velocityY)
{
    mVelocityX = velocityX;
    mVelocityY = velocityY;
}

/**
 * Update the rocket state
 * @param elapsed Time that has passed
 */
void Rocket::Update(double elapsed)
{
    if (mState == RocketState::Flying)
    {
        // Rocket Physics
        mVelocityY += Gravity * elapsed;
        auto pos = GetPosition();
        SetPosition(pos.x + mVelocityX, pos.y + mVelocityY);

        // Check Explosion
        if (mVelocityY >= 0)
        {
            mState = RocketState::Exploded;
            CreateParticles();
        }
    } else if (mState == RocketState::Exploded)
    {
        // Update all particles
        for (auto it = mParticles.begin(); it != mParticles.end();)
        {
            (*it)->Update(elapsed);

            if ((*it)->GetLifetime() <= 0)
            {
                it = mParticles.erase(it);
            } else
            {
                ++it;
            }
        }
    }
}

/**
 * Helper function to choose a random number in between the 2 numbers provided
 * @param min Lower end
 * @param max Higher end
 * @return A random value between them
 */
double Rocket::Random(double min, double max)
{
    std::uniform_real_distribution<> dist(min, max);
    return dist(mRandom);
}

/**
 * Helper function to get a random color
 * @return Color for the particle
 */
wxColour Rocket::RandomColor() {
    if (mIsMSU)
    {
        int choice = (int)Random(0, 2);
        if (choice == 0) return MSUGreen;
        return *wxWHITE;
    } else
    {
        int choice = (int)Random(0, 3);
        if (choice == 0) return *wxRED;
        if (choice == 1) return *wxBLUE;
        return *wxWHITE;
    }
}

/**
 * Helper function to create particles for when rocket explodes
 */
void Rocket::CreateParticles() {
    auto pos = GetPosition();
    for (int i = 0; i < NumberOfParticles; ++i) {
        double vx = Random(-ParticleVelocity, ParticleVelocity);
        double vy = Random(-ParticleVelocity, ParticleVelocity);
        double life = Random(MinLifetime, MaxLifetime);
        auto particle = std::make_shared<Particle>(pos.x, pos.y, vx, vy, life, RandomColor());
        mParticles.push_back(particle);
    }
}
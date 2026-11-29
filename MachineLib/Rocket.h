/**
 * @file Rocket.h
 * @author Hoang Lam Pham
 *
 * Rocket being launched from RocketLauncher, explodes when reaching maximum height
 * Spawns particles when exploding
 */

#ifndef CANADIANEXPERIENCE_ROCKET_H
#define CANADIANEXPERIENCE_ROCKET_H
#include <random>

#include "Shape.h"

class Particle;

class RocketLauncher;

/**
 * States that rocket could exist in
 * When exploded, disappear and spawns in particles
 * Deleted when all particles are gone
 */
enum class RocketState {
    Flying,
    Exploded,
    Deleted
};

/**
 * Rocket being launched from RocketLauncher, explodes when reaching maximum height
 * Spawns particles when exploding
 */
class Rocket : public Shape
{
private:
    /// Rocket launcher firing this rocket
    RocketLauncher* mRocketLauncher;

    /// Angle at launch
    double mAngle = 0;

    /// Horizontal velocity at launch
    double mVelocityX = 15;

    /// Vertical velocity at launch
    double mVelocityY = -15;

    /// Current state of the rocket
    RocketState mState = RocketState::Flying;

    /// Random variable
    std::mt19937 mRandom;

    /// List of particles
    std::list<std::shared_ptr<Particle>> mParticles;

    /// True if this rocket is an MSU rocket
    bool mIsMSU = false;

public:
    Rocket(RocketLauncher *launcher);

    /// Copy constructor (disabled)
    Rocket(const Rocket &) = delete;

    /// Assignment operator
    void operator=(const Rocket &) = delete;

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    void SetVelocity(double velocityX, double velocityY);

    void Update(double elapsed) override;
    double Random(double min, double max);
    wxColour RandomColor();
    void CreateParticles();

    /**
     * Get the state of the rocket
     * @return State of the rocket
     */
    RocketState GetState() const { return mState; };

    /**
     * Set whether this is an MSU rocket
     * @param isMSU Is this an MSU rocket
     */
    void SetMSU (bool isMSU) { mIsMSU = isMSU; };
};


#endif //CANADIANEXPERIENCE_ROCKET_H
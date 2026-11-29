/**
 * @file Particle.h
 * @author Hoang Lam Pham
 *
 * Particle that appears when rocket explodes
 */

#ifndef CANADIANEXPERIENCE_PARTICLE_H
#define CANADIANEXPERIENCE_PARTICLE_H
#include "Shape.h"

/**
 * Particle that appears when rocket explodes
 */
class Particle : public Shape
{
private:
    /// X position of particle
    double mX = 0;

    /// Y position of particle
    double mY = 0;

    /// Horizontal velocity at launch
    double mVelocityX = 15;

    /// Vertical velocity at launch
    double mVelocityY = -15;

    /// lifetime of particle
    double mLifetime = 1.0;

    /// Color of the particle
    wxColour mColor = *wxWHITE;

public:
    Particle(double x, double y, double vx, double vy, double lifetime, wxColour color);

    /// Copy constructor (disabled)
    Particle(const Particle &) = delete;

    /// Assignment operator
    void operator=(const Particle &) = delete;

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    void Update(double elapsed) override;

    /**
     * get the lifetime of particle
     * @return The lifetime
     */
    double GetLifetime() const { return mLifetime; };
};


#endif //CANADIANEXPERIENCE_PARTICLE_H
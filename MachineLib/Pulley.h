/**
 * @file Pulley.h
 * @author Hoang Lam Pham
 *
 * A rotation sink and/or rotation source
 * Is also a component of the machine
 */

#ifndef CANADIANEXPERIENCE_PULLEY_H
#define CANADIANEXPERIENCE_PULLEY_H
#include "Component.h"
#include "IRotationSink.h"
#include "RotationSource.h"

/**
* A rotation sink and/or rotation source
 * Is also a component of the machine
 */
class Pulley : public Component, public IRotationSink
{
private:
    /// The current rotation received from the source
    double mRotation = 0;

    /// Speed of rotation, in turns (360 deg) per second
    double mSpeed = 1.0;

    /// The rotation source of this component
    RotationSource mRotationSource;

    /// Radius of the pulley
    double mRadius = 100.0;

    /// Other pulley being driven by this one
    std::shared_ptr<Pulley> mOtherPulley = nullptr;

    /// Time that have passed
    double mTime = 0;

public:
    ///constructor
    Pulley(double radius);

    /// Copy constructor (disabled)
    Pulley(const Pulley &) = delete;

    /// Assignment operator
    void operator=(const Pulley &) = delete;

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /**
     * update the shape for rotating
     * @param elapsed
     */
    void Update(double elapsed) override { mTime += elapsed; };

    void Rotate(double rotation) override;

    /**
     * Get the shape rotation
     * @return Rotation as a double
     */
    double GetRotation() const { return mRotation; };

    /**
     * Get the rotation sink interface
     * @return Pointer to this component as a IRotationSink
     */
    IRotationSink* GetSink() { return this; }

    /**
     * Get the rotation source for this pulley
     * @return Pointer to rotation source
     */
    RotationSource* GetSource() { return &mRotationSource; }

    /**
     * Get the radius of this pulley
     * @return Radius of this pulley as double
     */
    double GetRadius() const { return mRadius; }

    /**
     * Set Speed of rotation
     * @param speed New speed to be set
     */
    void SetSpeed(double speed) { mSpeed = speed; }

    /**
     * Set this pulley to drive another pulley
     * @param otherPulley Pointer to another pulley this connects to
     */
    void Drive(const std::shared_ptr<Pulley>& otherPulley);
};


#endif //CANADIANEXPERIENCE_PULLEY_H
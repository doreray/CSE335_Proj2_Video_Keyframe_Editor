/**
 * @file Motor.h
 * @author Hoang Lam Pham
 *
 * A motor component, one of the sources of rotation in our system
 */

#ifndef CANADIANEXPERIENCE_MOTOR_H
#define CANADIANEXPERIENCE_MOTOR_H
#include "Component.h"
#include "RotationSource.h"
/**
 * A motor component, one of the sources of rotation in our system
 */
class Motor : public Component
{
private:
    /// Speed of rotation, in turns (360 deg) per second
    double mSpeed = 1.0;

    /// Current rotation in turns
    double mRotation = 0.0;

    /// The rotation source of this component
    RotationSource mRotationSource;

    /// The Rotor (Shaft), which is a Polygon
    Polygon mRotor;

    /// Size of the motor
    double mSize = 75.0;
public:
    /// Constructor
    Motor(std::wstring imagesDir);

    /// Copy constructor (disabled)
    Motor(const Motor &) = delete;

    /// Assignment operator
    void operator=(const Motor &) = delete;

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;
    void Update(double elapsed) override;

    /**
     * Get the rotation source for this motor
     * @return Pointer to rotation source
     */
    RotationSource* GetSource() { return &mRotationSource; }

    /**
     * Set Speed of rotation
     * @param speed New speed to be set
     */
    void SetSpeed(double speed) { mSpeed = speed; }

    /**
     * Get size of the motor
     * @return Size of the motor (width = height)
     */
    double GetSize() const { return mSize; };
};


#endif //CANADIANEXPERIENCE_MOTOR_H
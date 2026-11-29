/**
 * @file Wheel.h
 * @author Hoang Lam Pham
 *
 * Wheel of the machine
 * Moves the entire machine
 */

#ifndef CANADIANEXPERIENCE_WHEEL_H
#define CANADIANEXPERIENCE_WHEEL_H


class Pulley;

/**
 * Wheel of the machine
 * Moves the entire machine
 */
class Wheel : public Pulley
{
private:
    /// Previous rotation
    double mLastRotation = 0;

public:
    Wheel(double radius);

    /// Copy constructor (disabled)
    Wheel(const Wheel &) = delete;

    /// Assignment operator
    void operator=(const Wheel &) = delete;

    void Rotate(double rotation) override;
    void Update(double elapsed) override;
};


#endif //CANADIANEXPERIENCE_WHEEL_H
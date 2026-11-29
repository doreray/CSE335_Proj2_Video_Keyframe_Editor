/**
 * @file Shape.h
 * @author Hoang Lam Pham
 *
 * A basic rotation sink that is also a component of the machine
 */

#ifndef CANADIANEXPERIENCE_SHAPE_H
#define CANADIANEXPERIENCE_SHAPE_H
#include "Component.h"
#include "IRotationSink.h"

/**
 * A basic rotation sink that is also a component of the machine
 */
class Shape : public Component, public IRotationSink
{
private:
    /// The current rotation received from the source
    double mRotation = 0;

public:
    ///constructor
    Shape();

    /// Copy constructor (disabled)
    Shape(const Shape &) = delete;

    /// Assignment operator
    void operator=(const Shape &) = delete;

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /**
     * update the shape for rotating
     * @param elapsed
     */
    void Update(double elapsed) override {};

    void Rotate(double rotation) override;

    /**
     * Get the shape rotation
     * @return Rotation as a double
     */
    double GetRotation() { return mRotation; };

    /**
     * Get the rotation sink interface
     * @return Pointer to this component as a IRotationSink
     */
    IRotationSink* GetSink() { return this; }
};


#endif //CANADIANEXPERIENCE_SHAPE_H
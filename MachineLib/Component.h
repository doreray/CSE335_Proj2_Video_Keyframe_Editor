/**
 * @file Component.h
 * @author Hoang Lam Pham
 *
 * Component base class of the machine
 */

#ifndef CANADIANEXPERIENCE_COMPONENT_H
#define CANADIANEXPERIENCE_COMPONENT_H
#include "Polygon.h"

class Machine;
/**
 * Component base class of the machine
 */
class Component : public cse335::Polygon
{
private:
    /// Machine this component belongs to
    Machine *mMachine = nullptr;

    /// Location of the component relative to the machine
    wxPoint mPosition = wxPoint(0,0);

    /// Size of the component
    double mSize = 100.0;
protected:
    /// Constructor
    Component() {SetInvertedY(false);};

public:
    virtual ~Component() {}

    /// Copy constructor (disabled)
    Component(const Component &) = delete;

    /// Assignment operator (disabled)
    void operator=(const Component &) = delete;

    /**
     * Draw this component
     * @param graphics Graphics object to draw on
     */
    virtual void Draw(std::shared_ptr<wxGraphicsContext> graphics) = 0;

    /**
     * Update this component
     * @param elapsed Time that has elapsed
     */
    virtual void Update(double elapsed) = 0;

    void SetMachine(Machine *machine);

    /**
     * Get the parent machine
     * @return Machine this component is a part of
     */
    Machine *GetMachine() const { return mMachine;}

    /**
     * Set the position of the component in machine
     * @param x New x position to be set
     * @param y New y position to be set
     */
    void SetPosition(double x, double y) { mPosition = wxPoint(x, y); }

    /**
     * Get the position of the component in the machine
     * @return Position of the component in the machine
     */
    wxPoint GetPosition() const { return mPosition; }
};


#endif //CANADIANEXPERIENCE_COMPONENT_H
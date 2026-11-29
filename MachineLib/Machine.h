/**
 * @file Machine.h
 * @author Hoang Lam Pham
 *
 * Actual machine to be made and chosen to display
 */

#ifndef CANADIANEXPERIENCE_MACHINE_H
#define CANADIANEXPERIENCE_MACHINE_H

class Component;

/**
 * Actual machine to be made and chosen to display
 */
class Machine
{
private:
    /// Location of the machine
    wxPoint mLocation = wxPoint(0, 0);

    /// Current frame
    int mFrame = 0;

    /// Machine number
    int mMachine = 1;

    /// The current time of the machine
    double mCurrentTime = 0.0;

    /// FrameRate of machine
    double mFrameRate = 30.0;

    /// The components in drawing order
    std::vector<std::shared_ptr<Component>> mComponentsInOrder;

    /// Wheel rotation
    double mWheelRotation = 0;
public:
    Machine(int machineNumber);

    /**
    * Set the position for the root of the machine
    * @param location X,Y location in pixels
    */
    void SetLocation(wxPoint location) { mLocation = location; }

    /**
     * Get the root position of the machine
     * @return location x,y in pixels as a point
     */
    wxPoint GetLocation() {return mLocation;}

    void DrawMachine(std::shared_ptr<wxGraphicsContext> graphics);
    void AddComponent(std::shared_ptr<Component> component);

    void SetMachineFrame(int frame);

    /**
     * Get the current machine animation frame
     * @return frame Animation frame
     */
    int GetMachineFrame() const { return mFrame; }

    /**
    * Set the machine number
    * @param machine An integer number. Each integer makes a different machine
    */
    void SetMachine(int machine) { mMachine = machine; }

    /**
    * Get the current machine number
    * @return Machine number
    */
    int GetMachine() { return mMachine; }

    /**
     * Set frame rate of actual machine
     * @param rate Frame rate to be set to
     */
    void SetFrameRate(double rate) { mFrameRate = rate; }

    /**
     * Set the wheels rotation
     * @param rotation New rotation of the wheels
     */
    void SetWheelRotation(double rotation) { mWheelRotation = rotation; }

    /**
     * Get the wheels rotation
     * @return Wheels rotation value
     */
    double GetWheelRotation() const { return mWheelRotation; }
};

#endif //CANADIANEXPERIENCE_MACHINE_H
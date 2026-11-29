/**
 * @file MachineSystem.h
 * @author Hoang Lam Pham
 *
 * A Machine System class that displays a machine
 */

#ifndef CANADIANEXPERIENCE_MACHINELIB_MACHINESYSTEM_H
#define CANADIANEXPERIENCE_MACHINELIB_MACHINESYSTEM_H

#include "IMachineSystem.h"

class Machine;
/**
 * A Machine System class that displays a machine
 */
class MachineSystem : public IMachineSystem
{
private:
    /**
     * Actual machine to be chosen and displayed
     */
    std::shared_ptr<Machine> mMachine = nullptr;

    /// Resource directory used for images
    std::wstring mResourcesDir;

    /// Frame rate of machines
    double mFrameRate = 30.0;

    /// Time of machine
    double mMachineTime = 0.0;

    /// The current frame the machine is on
    int mMachineFrame = 0;

public:
    /// Constructor
    MachineSystem(std::wstring resourcesDir);
    virtual void SetMachineNumber(int machine);

    /// Copy constructor (disabled)
    MachineSystem(const MachineSystem &) = delete;

    /// Assignment operator
    void operator=(const MachineSystem &) = delete;

    virtual void SetLocation(wxPoint location);
    virtual wxPoint GetLocation();

    virtual void DrawMachine(std::shared_ptr<wxGraphicsContext> graphics);
    virtual void SetMachineFrame(int frame);
    virtual void SetFrameRate(double rate);
    virtual void ChooseMachine(int machine);
    virtual int GetMachineNumber();
    virtual double GetMachineTime();

    /**
     * Set the flag from the control panel
     * @param flag Flag to set
     */
    virtual void SetFlag(int flag) {}
};


#endif //CANADIANEXPERIENCE_MACHINELIB_MACHINESYSTEM_H
/**
 * @file MachineSystem.cpp
 * @author hoang
 */

#include "pch.h"

#include "MachineSystem.h"
#include "Machine.h"
#include "Machine1Factory.h"
#include "Machine2Factory.h"

/**
 * Constructor
 * @param resourcesDir The directory to get the images for components
 */
MachineSystem::MachineSystem(std::wstring resourcesDir)
{
    mResourcesDir = resourcesDir;
    SetMachineNumber(1);
}

/**
 * Set the machine number, creating the appropriate machine
 * @param machine Machine number
 */
void MachineSystem::SetMachineNumber(int machine)
{
    if(machine == 2)
    {
        mMachine = Machine2Factory(mResourcesDir).CreateMachine();
    }
    else
    {
        mMachine = Machine1Factory(mResourcesDir).CreateMachine();
    }

    mMachine->SetFrameRate(mFrameRate);
}

/**
* Set the position for the root of the machine
* @param location The x,y location to place the machine
*/
void MachineSystem::SetLocation(wxPoint location)
{
    mMachine->SetLocation(location);
}

/**
 * Get the location of hte machine
 * @return Location x,y in pixels as a point
 */
wxPoint MachineSystem::GetLocation()
{
    return mMachine->GetLocation();
}

/**
 * Draw the machine
 * @param graphics Graphics context to draw on.
 */
void MachineSystem::DrawMachine(std::shared_ptr<wxGraphicsContext> graphics)
{
    mMachine->DrawMachine(graphics);
}

/**
* Set the current machine animation frame
* @param frame Frame number
*/
void MachineSystem::SetMachineFrame(int frame)
{
    mMachineFrame = frame;

    //Get the time from frame and frame rate
    mMachineTime = mMachineFrame / mFrameRate;

    mMachine->SetMachineFrame(frame);
}

/**
 * Set the expected frame rate in frames per second
 * @param rate Frame rate in frames per second
 */
void MachineSystem::SetFrameRate(double rate)
{
    mFrameRate = rate;
    if (mMachine != nullptr) {
        mMachine->SetFrameRate(rate);
    }
}

/**
* Set the machine number
* @param machine An integer number. Each number makes a different machine
*/
void MachineSystem::ChooseMachine(int machine)
{
    SetMachineNumber(machine);
}

/**
 * Get the current machine number
 * @return Machine number integer
 */
int MachineSystem::GetMachineNumber()
{
    return mMachine->GetMachine();
}

/**
 * Get the current machine time.
 * @return Machine time in seconds
 */
double MachineSystem::GetMachineTime()
{
    return mMachineTime;
}
/**
 * @file Machine.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Machine.h"

#include "Component.h"

/**
 * Constructor
 * @param machineNumber the type of machine to create
 */
Machine::Machine(int machineNumber) : mMachine(machineNumber)
{
}

/**
* Draw the machine components at the currently specified location
* @param graphics Graphics object to render to
*/
void Machine::DrawMachine(std::shared_ptr<wxGraphicsContext> graphics)
{
    for (auto component : mComponentsInOrder)
    {
        component->Draw(graphics);
    }
}

/**
 * Add the component so it belongs to this machine
 * @param component Component to be added
 */
void Machine::AddComponent(std::shared_ptr<Component> component)
{
    mComponentsInOrder.push_back(component);
    component->SetMachine(this);
}

/**
* Set the current machine animation frame
* @param frame Frame number
*/
void Machine::SetMachineFrame(int frame)
{
    double newTime = frame / mFrameRate;

    // Time elapsed since last call
    double elapsed = newTime - mCurrentTime;
    mCurrentTime = newTime;

    // Update the components
    for (auto component : mComponentsInOrder)
    {
        component->Update(elapsed);
    }
}
/**
 * @file Component.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Component.h"

/**
 * Set the machine this component belongs to
 * @param machine Machine using this component
 */
void Component::SetMachine(Machine* machine)
{
    mMachine = machine;
}

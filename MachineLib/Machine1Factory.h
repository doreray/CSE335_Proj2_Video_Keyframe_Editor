/**
 * @file Machine1Factory.h
 * @author Hoang Lam Pham
 *
 * Factory to create machine 1
 */

#ifndef CANADIANEXPERIENCE_MACHINE1FACTORY_H
#define CANADIANEXPERIENCE_MACHINE1FACTORY_H
#include <complex.h>

#include "Machine.h"

/**
 * Factory to create machine 1
 */
class Machine1Factory
{
private:
    /// Resource Directory to be used for images
    std::wstring mResourcesDir;

    /// Image Directory
    std::wstring mImagesDir;

public:
    Machine1Factory(std::wstring resourcesDir);
    std::shared_ptr<Machine> CreateMachine();
};


#endif //CANADIANEXPERIENCE_MACHINE1FACTORY_H
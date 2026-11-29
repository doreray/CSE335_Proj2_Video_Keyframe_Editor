/**
 * @file Machine2Factory.h
 * @author Hoang Lam Pham
 *
 * Factory to create machine 2
 */

#ifndef CANADIANEXPERIENCE_MACHINE2FACTORY_H
#define CANADIANEXPERIENCE_MACHINE2FACTORY_H
#include <complex.h>

#include "Machine.h"

/**
 * Factory to create machine 2
 */
class Machine2Factory
{
private:
    /// Resource Directory to be used for images
    std::wstring mResourcesDir;

    /// Image Directory
    std::wstring mImagesDir;

public:
    Machine2Factory(std::wstring resourcesDir);
    std::shared_ptr<Machine> CreateMachine();
};


#endif //CANADIANEXPERIENCE_MACHINE2FACTORY_H
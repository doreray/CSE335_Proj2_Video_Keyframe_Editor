/**
 * @file RotationSource.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "RotationSource.h"

#include "IRotationSink.h"

/**
 * Update the rotation and rotate the sink
 * @param rotation The new rotation in turns
 */
void RotationSource::Rotate(double rotation)
{
    mRotation = rotation;

    for (auto sink : mSinks)
    {
        sink->Rotate(rotation);
    }
}

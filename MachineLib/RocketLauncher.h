/**
 * @file RocketLauncher.h
 * @author Hoang Lam Pham
 *
 * Rocket Launcher that is a component and a rotation sink
 * Oscillates at a -45deg to 45deg angle and shoots rockets based on rotation from source
 */

#ifndef CANADIANEXPERIENCE_ROCKETLAUNCHER_H
#define CANADIANEXPERIENCE_ROCKETLAUNCHER_H
#include "Component.h"
#include "IRotationSink.h"
#include <random>

class Rocket;

/**
 * Rocket Launcher that is a component and a rotation sink
 * Oscillates at a -45deg to 45deg angle and shoots rockets based on rotation from source
 */
class RocketLauncher : public Component, public IRotationSink
{
private:
    /// The current rotation received from the source
    double mRotation = 0;

    /// Angle of the head of the rocket launcher
    double mAngle = 0;

    /// Base of the rocket launcher
    Polygon mBase;

    /// Actual launcher head
    Polygon mLauncherHead;

    /// Width of base
    double mBaseWidth = 258.0/3;

    /// Height of base
    double mBaseHeight = 211.0/3;

    /// Width of launcher
    double mLauncherWidth = 117.0/3;

    /// Height of launcher
    double mLauncherHeight = 376.0/3;

    /// Time that has elapsed
    double mTime = 0;

    /// Vectors of rockets being shot
    std::list<std::shared_ptr<Rocket>> mRockets;

    /// Image directory to get the rocket launcher image
    std::wstring mImagesDir;

    /// Random variable
    std::mt19937 mRandom;

    /// Previous rotation, used to calculate delta
    double mPrevRotation = 0.0;

    /// Accumulated amount of rockets per rotation
    double mAccumulatedRotation = 0;
public:
    /// Copy constructor (disabled)
    RocketLauncher(const RocketLauncher &) = delete;
    RocketLauncher(std::wstring imagesDir);

    /// Assignment operator
    void operator=(const RocketLauncher &) = delete;

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    void Update(double elapsed) override;
    void SpawnRocket();

    void Rotate(double rotation) override;

    /**
     * Get the rocket launcher rotation
     * @return Rotation as a double
     */
    double GetRotation() const { return mRotation; };

    /**
     * Get the rotation sink interface
     * @return Pointer to this component as a IRotationSink
     */
    IRotationSink* GetSink() { return this; }

    /**
     * Get this rocket launcher base width
     * @return Width of base
     */
    double GetBaseWidth() const { return mBaseWidth; }

    /**
     * Get this rocket launcher base height
     * @return Height of base
     */
    double GetBaseHeight() const { return mBaseHeight; }

    /**
     * Get this rocket launcher head width
     * @return Width of launcher head
     */
    double GetLauncherWidth() const { return mLauncherWidth; }

    /**
     * Get this rocket launcher head height
     * @return Height of launcher head
     */
    double GetLauncherHeight() const { return mLauncherHeight; }

    /**
     * Get current angle of the head of the rocket launcher
     * Used to find the angle that the rocket should fly at
     * @return Current angle of the head of the rocket launcher
     */
    double GetAngle() const { return mAngle; }

    double Random(double min, double max);
};


#endif //CANADIANEXPERIENCE_ROCKETLAUNCHER_H
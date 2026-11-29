/**
 * @file RocketLauncher.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "RocketLauncher.h"
#include "Rocket.h"
#include "Machine.h"

/// Angle range for the end of the rocket launcher in radians.
const double RocketLaucnherAngleRange = 0.15;

/// Random variance in the rocket launcher offset
const double RocketLauncherOffsetVariance = 10;

/// Minimum rocket velocity
const double RocketinimumVelocity = 10;

/// Maximum rocket velocity
const double RocketMaximumVelocity = 20;

/// Average amount of rockets launched per rotation
const double RocketsPerRotation = 5;

/// Variance in how many rockets are launched
const double RocketVariancePerSecond = 10;

/// Probability of a rocket being an MSU rocket
const double MSURocketProbability = 0.2;

/**
 * Constructor
 * @param imagesDir Image directory to get the rocket launcher image
 */
RocketLauncher::RocketLauncher(std::wstring imagesDir) : mImagesDir(imagesDir)
{
    std::random_device rd;
    mRandom.seed(rd());

    mBase.SetImage(mImagesDir + L"/launcherBase.png");
    mBase.SetInvertedY(false);
    mBase.Rectangle(0,0, mBaseWidth, mBaseHeight);

    mLauncherHead.SetImage(mImagesDir + L"/launcher.png");
    mLauncherHead.SetInvertedY(false);
    mLauncherHead.Rectangle(-mLauncherWidth/2, 0, mLauncherWidth, mLauncherHeight);
}

/**
 * Spawn rockets based on rotation from source
 * @param rotation Rotation from source
 */
void RocketLauncher::Rotate(double rotation)
{
    double delta = rotation - mPrevRotation;
    // If the delta is large and negative, the machine likely reset
    if (delta < -1.0)
    {
        mPrevRotation = rotation;
        return;
    }
    mPrevRotation = rotation;

    // Compute how many rockets to launch for this amount of rotation.
    mAccumulatedRotation += delta * (RocketsPerRotation + Random(-RocketVariancePerSecond, RocketVariancePerSecond));

    // if we have accumulated 1 rocket, spawn it
    while (mAccumulatedRotation >= 1.0)
    {
        SpawnRocket();
        mAccumulatedRotation -= 1.0;
    }
}

/**
 * Draw the rocket launcher, including the base and head
 * @param graphics Graphics context
 */
void RocketLauncher::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    auto machineLocation = GetMachine()->GetLocation();
    int x = machineLocation.x + GetPosition().x;
    int y = machineLocation.y + GetPosition().y;

    mBase.DrawPolygon(graphics, x, y, 0);

    mLauncherHead.DrawPolygon(graphics, x + mBaseWidth/2, y - mBaseHeight, mAngle);

    for (auto& rocket : mRockets)
    {
        rocket->Draw(graphics);
    }
}

/**
 * Helper function to choose a random number in between the 2 numbers provided
 * @param min Lower end
 * @param max Higher end
 * @return A random value between them
 */
double RocketLauncher::Random(double min, double max)
{
    std::uniform_real_distribution<> dist(min, max);
    return dist(mRandom);
}

/**
 * Oscillate the rocket launcher from -45deg to 45deg
 * Erase rockets from list if they have finished exploding (all particles have disappeared)
 * @param elapsed Time that has passed
 */
void RocketLauncher::Update(double elapsed)
{
    mTime += elapsed;
    // Oscillate between -45 deg and +45 deg
    mAngle = std::sin(mTime) * 0.125;

    // Update rockets and check to see if its state has changed to Deleted
    for (auto it = mRockets.begin(); it != mRockets.end();)
    {
        (*it)->Update(elapsed);

        if ((*it)->GetState() == RocketState::Deleted)
        {
            it = mRockets.erase(it);
        } else
        {
            ++it;
        }
    }
}

/**
 * Spawn a rocket at the tip of the rocket launcher
 * Randomize velocity, position (within a range near the tip), angle (within a range near the tip)
 * 20% chance of it being an MSU rocket that releases green and white particles when exploding
 */
void RocketLauncher::SpawnRocket()
{
    double angleInRadians = mAngle * 2.0 * M_PI;

    // Apply randomness in range
    angleInRadians += Random(-RocketLaucnherAngleRange, RocketLaucnherAngleRange);

    double cosAngle = cos(angleInRadians);
    double sinAngle = sin(angleInRadians);

    // tip of arc, randomize the offset
    double xOffset = Random(-RocketLauncherOffsetVariance, RocketLauncherOffsetVariance);
    double yOffset = mLauncherHeight * 0.75 + Random(-RocketLauncherOffsetVariance, RocketLauncherOffsetVariance);
    wxPoint2DDouble tip(xOffset, -yOffset);

    // A bit of trig to find the tip
    double tipX = tip.m_x * cosAngle - tip.m_y * sinAngle;
    double tipY = tip.m_x * sinAngle + tip.m_y * cosAngle;

    auto machine = GetMachine()->GetLocation();

    double baseX = machine.x + GetPosition().x + mBaseWidth / 2.0;
    double baseY = machine.y + GetPosition().y - mBaseHeight;

    auto rocket = std::make_shared<Rocket>(this);

    double chance = Random(0, 1);

    if (chance <= MSURocketProbability)
    {
        rocket->SetImage(mImagesDir + L"/rocketMSU.png");
        rocket->SetMSU(true);
    } else
    {
        rocket->SetImage(mImagesDir + L"/rocket.png");
    }

    rocket->SetPosition(baseX + tipX, baseY + tipY);

    // Random velocity
    double velocity = Random(RocketinimumVelocity, RocketMaximumVelocity);
    rocket->SetVelocity(sin(angleInRadians) * velocity, -cos(angleInRadians) * velocity);

    mRockets.push_back(rocket);
}
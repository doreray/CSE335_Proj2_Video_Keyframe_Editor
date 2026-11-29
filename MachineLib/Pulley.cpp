/**
 * @file Pulley.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Pulley.h"

#include <complex>
#include <valarray>

#include "Machine.h"

/// Maximum amount to rock the belt
const double BeltRockAmount = 0.01;

/// How quickly to rock the belt in radians per second
/// This is divided by the length to get the actual rate
const double BeltRockBaseRate = M_PI * 1000;

/**
 * Constructor
 * @param radius Radius of the pulley
 */
Pulley::Pulley(double radius) : mRadius(radius)
{
    Circle(mRadius);
}

/**
 * Handle rotation from the source
 * @param rotation New rotation value
 */
void Pulley::Rotate(double rotation)
{
    mRotation = rotation;

    if (mOtherPulley != nullptr)
    {
        mRotationSource.Rotate(rotation * mRadius / mOtherPulley->GetRadius());
    }
    else
    {
        // No next pulley, but still pass rotation to sinks
        mRotationSource.Rotate(rotation);
    }
}

/**
 * Draw the pulley
 * @param graphics Graphics context
 */
void Pulley::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    ///Get machine location
    auto machineLocation = GetMachine()->GetLocation();
    double x1 = machineLocation.x + GetPosition().x;
    double y1 = machineLocation.y + GetPosition().y;

    if (mOtherPulley != nullptr)
    {
        double x2 = machineLocation.x + mOtherPulley->GetPosition().x;
        double y2 = machineLocation.y + mOtherPulley->GetPosition().y;

        double r1 = mRadius;
        double r2 = mOtherPulley->GetRadius();

        // tan(theta) = (y2 - y1)/(x2 - x1)
        double theta = std::atan2(y2 - y1,x2 - x1);
        // sin(phi) = (r2 - r1)/|p2 - p1| (magnitude)
        double length = std::sqrt(pow(x2 - x1,2) + pow(y2 - y1,2));
        double phi = std::asin((r2 - r1)/length);

        // Find beta angle of each belt
        double beta1 = theta + phi + M_PI/2.0;
        double beta2 = theta - phi - M_PI/2.0;

        // Belt endpoints
        wxPoint2DDouble b1s(x1 + r1 * std::cos(beta1), y1 + r1 * std::sin(beta1));
        wxPoint2DDouble b1e(x2 + r2 * std::cos(beta1), y2 + r2 * std::sin(beta1));
        wxPoint2DDouble b2s(x1 + r1 * std::cos(beta2), y1 + r1 * std::sin(beta2));
        wxPoint2DDouble b2e(x2 + r2 * std::cos(beta2), y2 + r2 * std::sin(beta2));

        // Flapping math
        double rockRate = BeltRockBaseRate / length;
        double rock = std::sin(mTime * rockRate) * BeltRockAmount * length;

        // Normal vector for flapping (perpendicular to belt line)
        double dx = b1e.m_x - b1s.m_x;
        double dy = b1e.m_y - b1s.m_y;
        double nx = -dy / length;
        double ny = dx / length;

        // Draw belts as Bezier curves
        graphics->SetPen(wxPen(*wxBLACK, 2));

        auto path1 = graphics->CreatePath();
        path1.MoveToPoint(b1s);
        path1.AddCurveToPoint(b1s.m_x + nx * rock, b1s.m_y + ny * rock,
                              b1e.m_x + nx * rock, b1e.m_y + ny * rock,
                              b1e.m_x, b1e.m_y);
        graphics->StrokePath(path1);

        auto path2 = graphics->CreatePath();
        path2.MoveToPoint(b2s);
        // Second belt flaps in opposite direction
        path2.AddCurveToPoint(b2s.m_x + nx * rock, b2s.m_y- ny * rock,
                              b2e.m_x - nx * rock, b2e.m_y + ny * rock,
                              b2e.m_x, b2e.m_y);
        graphics->StrokePath(path2);
    }

    DrawPolygon(graphics, x1, y1, mRotation);
}

void Pulley::Drive(const std::shared_ptr<Pulley>& otherPulley)
{
    mOtherPulley = otherPulley;

    mRotationSource.AddSink(otherPulley->GetSink());
}
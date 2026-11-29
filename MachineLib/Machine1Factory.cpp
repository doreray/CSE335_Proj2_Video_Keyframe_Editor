/**
 * @file Machine1Factory.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "Machine1Factory.h"

#include "Machine.h"
#include "Motor.h"
#include "Pulley.h"
#include "RocketLauncher.h"
#include "Shape.h"

/// The images directory in resources
const std::wstring ImagesDirectory = L"/images";

/**
 * Constructor
 * @param resourcesDir Path to the resources directory
 */
Machine1Factory::Machine1Factory(std::wstring resourcesDir) : mResourcesDir(resourcesDir)
{
    mImagesDir = mResourcesDir + ImagesDirectory;
}

/**
 * Factory method to create machine #1
 * @return
 */
std::shared_ptr<Machine> Machine1Factory::CreateMachine()
{
    // The machine itself
    auto machine = std::make_shared<Machine>(1);

    // Width and height of the base
    const int BaseWidth = 395;
    const int BaseHeight = 77;

    // Motor's position along the x-axis
    const int MotorX = 70;

    // Flag's dimension
    const int FlagWidth = 50;
    const int FlagHeight = 80;

    // Bar Dimension
    const int BarWidth = 20;
    const int BarHeight = 200;

    //
    // The rocket launcher
    //
    auto rocketLauncher = std::make_shared<RocketLauncher>(mImagesDir);
    rocketLauncher->SetPosition(int(-BaseWidth/2)+50, - BaseHeight + 20);
    machine->AddComponent(rocketLauncher);

    //
    // The base
    //
    auto base = std::make_shared<Shape>();

    base->Rectangle(int(-BaseWidth/2), 0, BaseWidth, BaseHeight);
    base->SetImage(mImagesDir + L"/base.png");
    machine->AddComponent(base);

    //
    // The motor
    //
    auto motor =  std::make_shared<Motor>(mImagesDir);
    motor->SetPosition(MotorX, -BaseHeight);
    motor->SetSpeed(1.0);
    machine->AddComponent(motor);

    //
    // The pulley driven by the motor
    //
    auto pulley1 = std::make_shared<Pulley>(15);
    pulley1->SetImage(mImagesDir + L"/pulley3.png");
    pulley1->SetPosition(MotorX + motor->GetSize()/2, -BaseHeight - motor->GetSize() / 2);
    pulley1->Rotate(0.1); // Rotate it a little bit
    machine->AddComponent(pulley1);

    //
    // Other pulley
    //
    auto pulley2 = std::make_shared<Pulley>(40);
    pulley2->SetImage(mImagesDir + L"/pulley4.png");
    pulley2->SetPosition(rocketLauncher->GetPosition().x + rocketLauncher->GetBaseWidth()/2, rocketLauncher->GetPosition().y - rocketLauncher->GetBaseHeight());
    pulley2->Rotate(0.1); // Rotate it a little bit
    machine->AddComponent(pulley2);

    // Connection from a source to a sink.
    // This is the case where they are both driven at the same speed.
    motor->GetSource()->AddSink(pulley1->GetSink());
    pulley1->Drive(pulley2);

    pulley2->GetSource()->AddSink(rocketLauncher->GetSink());

    auto pulley3 = std::make_shared<Pulley>(10);
    pulley3->SetImage(mImagesDir + L"/pulley3.png");
    pulley3->SetPosition(pulley2->GetPosition().x, pulley2->GetPosition().y);
    pulley3->Rotate(0.1); // Rotate it a little bit
    machine->AddComponent(pulley3);

    pulley2->GetSource()->AddSink(pulley3->GetSink());

    //
    // Vertical bar
    //
    auto bar = std::make_shared<Shape>();
    bar->Rectangle(0, 0, BarWidth, BarHeight);
    bar->SetPosition(base->GetPosition().x + BaseWidth/3 + 20, -BaseHeight);
    bar->SetColor(*wxBLACK);
    machine->AddComponent(bar);

    //
    // Pulley 4
    //
    auto pulley4 = std::make_shared<Pulley>(40);
    pulley4->SetImage(mImagesDir + L"/pulley4.png");
    pulley4->SetPosition(bar->GetPosition().x + BarWidth/2, bar->GetPosition().y - BarHeight);
    pulley4->Rotate(0.1); // Rotate it a little bit
    machine->AddComponent(pulley4);

    pulley3->Drive(pulley4);

    //
    // Pulley 5, on top of pulley 4
    //
    auto pulley5 = std::make_shared<Pulley>(10);
    pulley5->SetImage(mImagesDir + L"/pulley3.png");
    pulley5->SetPosition(pulley4->GetPosition().x, pulley4->GetPosition().y);
    pulley5->Rotate(0.1); // Rotate it a little bit
    machine->AddComponent(pulley5);

    pulley4->GetSource()->AddSink(pulley5->GetSink());

    //
    // The flag
    //
    auto flag = std::make_shared<Shape>();

    flag->Rectangle(int(-FlagWidth), 0, FlagWidth, FlagHeight);
    flag->SetImage(mImagesDir + L"/flag.png");
    flag->SetPosition(pulley5->GetPosition().x, pulley5->GetPosition().y);
    machine->AddComponent(flag);

    pulley5->GetSource()->AddSink(flag->GetSink());

    return machine;
}
/**
 * @file Machine2Factory.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"
#include "Machine2Factory.h"
#include "Machine.h"
#include "Motor.h"
#include "Pulley.h"
#include "RocketLauncher.h"
#include "Shape.h"
#include "Wheel.h"

/// The images directory in resources
const std::wstring ImagesDirectory = L"/images";

/**
 * Constructor
 * @param resourcesDir Path to the resources directory
 */
Machine2Factory::Machine2Factory(std::wstring resourcesDir) : mResourcesDir(resourcesDir)
{
    mImagesDir = mResourcesDir + ImagesDirectory;
}

/**
 * Factory method to create machine #2
 * @return Machine object
 */
std::shared_ptr<Machine> Machine2Factory::CreateMachine()
{
    auto machine = std::make_shared<Machine>(2);

    const int BaseWidth = 395;
    const int BaseHeight = 77;
    const int BarWidth = 20;

    //
    // The base
    //
    auto base = std::make_shared<Shape>();
    base->Rectangle(int(-BaseWidth / 2), 0, BaseWidth, BaseHeight);
    base->SetImage(mImagesDir + L"/base.png");
    machine->AddComponent(base);

    //
    // Wheels
    //
    auto wheel1 = std::make_shared<Wheel>(32);
    wheel1->SetImage(mImagesDir + L"/wheel.png");
    wheel1->SetPosition(-42, -BaseHeight/2 + 8);
    machine->AddComponent(wheel1);

    auto wheel2 = std::make_shared<Wheel>(32);
    wheel2->SetImage(mImagesDir + L"/wheel.png");
    wheel2->SetPosition(36, -BaseHeight/2 + 8);
    machine->AddComponent(wheel2);

    auto wheel3 = std::make_shared<Wheel>(32);
    wheel3->SetImage(mImagesDir + L"/wheel.png");
    wheel3->SetPosition(114, -BaseHeight/2 + 8);
    machine->AddComponent(wheel3);

    //
    // The rocket launcher
    //
    auto rocketLauncher = std::make_shared<RocketLauncher>(mImagesDir);
    rocketLauncher->SetPosition(90, -BaseHeight);
    machine->AddComponent(rocketLauncher);

    //
    // Vertical bars
    //
    auto bar2 = std::make_shared<Shape>();
    bar2->Rectangle(0, 0, BarWidth, 80);
    bar2->SetPosition(-70 - BarWidth / 2, -BaseHeight);
    bar2->SetColor(*wxBLACK);
    machine->AddComponent(bar2);

    auto bar3 = std::make_shared<Shape>();
    bar3->Rectangle(0, 0, BarWidth, 200);
    bar3->SetPosition(20 - BarWidth / 2, -BaseHeight);
    bar3->SetColor(*wxBLACK);
    machine->AddComponent(bar3);

    //
    // The motor
    //
    auto motor = std::make_shared<Motor>(mImagesDir);
    motor->SetPosition(-180, -BaseHeight);
    motor->SetSpeed(1.0);
    machine->AddComponent(motor);

    //
    // Create 5 Pulleys with different images
    //
    auto p1 = std::make_shared<Pulley>(20);
    p1->SetImage(mImagesDir + L"/pulley1.png");
    p1->SetPosition(motor->GetPosition().x + motor->GetSize()/2, motor->GetPosition().y - motor->GetSize()/2);

    auto p2 = std::make_shared<Pulley>(30);
    p2->SetImage(mImagesDir + L"/pulley2.png");
    p2->SetPosition(-70, -BaseHeight - 80);

    auto p3 = std::make_shared<Pulley>(25);
    p3->SetImage(mImagesDir + L"/pulley3.png");
    p3->SetPosition(20, -BaseHeight - 40);

    auto p4 = std::make_shared<Pulley>(35);
    p4->SetImage(mImagesDir + L"/pulley4.png");
    p4->SetPosition(20, -BaseHeight - 200);

    auto p5 = std::make_shared<Pulley>(20);
    p5->SetImage(mImagesDir + L"/pulley.png");
    p5->SetPosition(rocketLauncher->GetPosition().x + rocketLauncher->GetBaseWidth()/2, rocketLauncher->GetPosition().y - rocketLauncher->GetBaseHeight());

    machine->AddComponent(p1);
    machine->AddComponent(p2);
    machine->AddComponent(p3);
    machine->AddComponent(p4);
    machine->AddComponent(p5);

    //
    // Connection chain
    //
    motor->GetSource()->AddSink(p1->GetSink());
    p1->Drive(p2);
    p2->Drive(p3);
    p3->Drive(p4);
    p4->Drive(p5);
    p5->GetSource()->AddSink(rocketLauncher->GetSink());
    p5->Drive(wheel3);

    return machine;
}
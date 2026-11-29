/**
 * @file PictureFactory.cpp
 * @author Charles Owen
 */

#include "pch.h"
#include "PictureFactory.h"
#include "Picture.h"
#include "HaroldFactory.h"
#include "SpartyFactory.h"
#include "Actor.h"
#include "ImageDrawable.h"
#include "MachineAdapter.h"
#include "PropFactory.h"


/// Directory within resources that contains the images.
const std::wstring ImagesDirectory = L"/images";


/**
 * Factory method to create a new picture.
 * @param resourcesDir Directory that contains the resources for this application
 * @return The created picture
 */
std::shared_ptr<Picture> PictureFactory::Create(std::wstring resourcesDir)
{
    auto imagesDir = resourcesDir + ImagesDirectory;

    auto picture = std::make_shared<Picture>();
    picture->SetResourceDir(resourcesDir);

    // Create the background and add it
    auto background = std::make_shared<Actor>(L"Background");
    background->SetClickable(false);
    background->SetPosition(wxPoint(0, 0));
    auto backgroundI =
            std::make_shared<ImageDrawable>(L"Background", imagesDir + L"/Background.jpg");
    background->AddDrawable(backgroundI);
    background->SetRoot(backgroundI);
    picture->AddActor(background);

    // Create and add Harold
    HaroldFactory haroldFactory;
    auto harold = haroldFactory.Create(imagesDir);

    // This is where Harold will start out.
    harold->SetPosition(wxPoint(300, 600));
    picture->AddActor(harold);

    // Create and add Sparty
    SpartyFactory spartyFactory;
    auto sparty = spartyFactory.Create(imagesDir);

    sparty->SetPosition(wxPoint(550, 620));
    picture->AddActor(sparty);

    // Create and add Prop
    PropFactory propFactory;
    auto prop = propFactory.Create(imagesDir);

    prop->SetPosition(wxPoint(100, 400));
    picture->AddActor(prop);

    // Create and add Machine
    auto machineActor = std::make_shared<Actor>(L"Machine");
    auto machine = std::make_shared<MachineAdapter>(L"Machine", resourcesDir, 1);

    auto machineActor2 = std::make_shared<Actor>(L"Machine2");
    auto machine2 = std::make_shared<MachineAdapter>(L"Machine2", resourcesDir, 2);

    machine->SetPosition(wxPoint(900, 600));
    machine2->SetPosition(wxPoint(1200, 600));

    // Add machine to the actor of the machine
    machineActor->AddDrawable(machine);
    machineActor->SetRoot(machine);

    machineActor2->AddDrawable(machine2);
    machineActor2->SetRoot(machine2);


    // Add to this picture
    picture->AddActor(machineActor);
    picture->AddActor(machineActor2);
    return picture;
}


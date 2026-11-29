/**
 * @file PropFactory.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "PropFactory.h"

#include "Actor.h"
#include "ImageDrawable.h"

/**
 * This is a factory method that creates our Prop actor.
 * @param imagesDir Directory that contains the images for this application
 * @return Pointer to an actor object.
 */
std::shared_ptr<Actor> PropFactory::Create(std::wstring imagesDir)
{
    std::shared_ptr<Actor> actor = std::make_shared<Actor>(L"Prop");

    auto prop = std::make_shared<ImageDrawable>(L"Prop", imagesDir + L"/drumstick.png");
    prop->SetCenter(wxPoint(100, 100));
    prop->SetPosition(wxPoint(0, 0));

    actor->SetRoot(prop);
    actor->AddDrawable(prop);

    return actor;
}
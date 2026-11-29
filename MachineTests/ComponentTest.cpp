/**
 * @file ComponentTest.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"
#include "gtest/gtest.h"

#include <Component.h>
#include <Shape.h>

#include <Machine.h>

#include "MachineSystemFactory.h"

class ComponentMock : public Component
{
public:
    // Constructor
    ComponentMock() : Component() {}

    /** Draw dummy function
     * @param graphics Graphics object to draw on */
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override {}

    void Update(double elapsed) override {};
};

TEST(ComponentTest, Association)
{
    Machine machine(1);

    // Make and add component to machine
    auto component = std::make_shared<ComponentMock>();

    ASSERT_EQ(nullptr, component->GetMachine());

    machine.AddComponent(component);

    ASSERT_EQ(&machine, component->GetMachine());
}

/**
 * Shape Tests
 */
TEST(ComponentTest, ShapeConstructor)
{
    Shape shape;
}

TEST(ComponentTest, ShapeRotation)
{
    Shape shape;

    // Default rotation should be 0
    ASSERT_NEAR(0, shape.GetRotation(), 0.0001);

    // Set a rotation
    shape.Rotate(0.25);
    ASSERT_NEAR(0.25, shape.GetRotation(), 0.0001);

    // Set another rotation
    shape.Rotate(-0.5);
    ASSERT_NEAR(-0.5, shape.GetRotation(), 0.0001);
}

TEST(ComponentTest, ShapeAssociation)
{
    Machine machine(1);
    auto shape = std::make_shared<Shape>();

    ASSERT_EQ(nullptr, shape->GetMachine());

    machine.AddComponent(shape);

    // Verify the shape now knows about the machine
    ASSERT_EQ(&machine, shape->GetMachine());
}
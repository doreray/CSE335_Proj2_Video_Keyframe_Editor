/**
 * @file MachineAdapter.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"

#include "MachineAdapter.h"

#include "Timeline.h"

/**
 * Constructor
 * @param name Name of machine adapter
 * @param resourcesDir Directory to images
 * @param machineIndex The current machine index (1 or 2)
 */
MachineAdapter::MachineAdapter(const std::wstring &name, const std::wstring resourcesDir, int machineIndex) : Drawable(name), mResourcesDir(resourcesDir), mMachineIndex(machineIndex)
{
    MachineSystemFactory factory(mResourcesDir);
    mMachine = factory.CreateMachineSystem();

    mMachine->SetMachineFrame(0);

}

/**
 * Draw the machine adapter as a drawable
 * @param graphics
 */
void MachineAdapter::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    double scale = 0.75f;

    graphics->PushState();

    graphics->Translate(mPlacedPosition.x, mPlacedPosition.y);
    graphics->Scale(scale, scale);
    mMachine->DrawMachine(graphics);

    graphics->PopState();
}

/** Test to see if we hit this object with a mouse click
 * @param pos Click position
 * @return true it hit
 */
bool MachineAdapter::HitTest(wxPoint pos)
{
    double x = pos.x;
    double y = pos.y;

    // Translate(-mPlacedPosition)
    x -= mPlacedPosition.x;
    y -= mPlacedPosition.y;

    double sn = sin(mPlacedR);
    double cs = cos(mPlacedR);

    // Rotate(mPlacedR)
    double x1 = cs * x - sn * y;
    double y1 = sn * x + cs * y;

    int wid = 400;
    int hit = 225;

    // Translate
    x = x1 + wid/2;
    y = y1 + hit;

    if (x < 0 || y < 0 || x >= wid || y >= hit)
    {
        // We are outside the image
        return false;
    }
    return true;
}

/**
 * Add the channels for this drawable to a timeline
 * @param timeline The timeline class.
 */
void MachineAdapter::SetTimeline(Timeline *timeline)
{
    Drawable::SetTimeline(timeline);

    mTimeline = timeline;

    mMachine->SetFrameRate(timeline->GetFrameRate());
}

/**
 * Get a keyframe update from the animation system.
 */
void MachineAdapter::GetKeyframe()
{
    Drawable::GetKeyframe();

    if (mTimeline == nullptr) return;

    int currentFrame = mTimeline->GetCurrentFrame();
    int startFrame = 0;

    // Pull the correct start frame from the timeline
    if (mMachineIndex == 1)
    {
        startFrame = mTimeline->GetMachine1StartingFrame();
    }
    else if (mMachineIndex == 2)
    {
        startFrame = mTimeline->GetMachine2StartingFrame();
    }

    // Calculate the offset
    int machineFrame = currentFrame - startFrame;

    // If we are before the start frame, we force the machine to frame 0
    if (machineFrame < 0)
    {
        mMachine->SetMachineFrame(0);
    }
    else
    {
        mMachine->SetMachineFrame(machineFrame);
    }
}

/**
     * Display the machine selection dialog box
     * @param parent Parent window for the dialog box
     * @return True if OK pressed
     */
bool MachineAdapter::ChooseMachine(wxFrame* parent) const
{
    MachineDialog dialog(parent, mMachine);
    return (dialog.ShowModal() == wxID_OK);
}

/**
 * Save the machine adapter to XML
 * @param node The node we are saving to
 */
void MachineAdapter::XmlSave(wxXmlNode* node)
{
    auto machineNode = new wxXmlNode(wxXML_ELEMENT_NODE, L"machine");
    node->AddChild(machineNode);

    machineNode->AddAttribute(L"machinenumber",
        wxString::Format(wxT("%i"), mMachine->GetMachineNumber()));

    machineNode->AddAttribute(L"machineindex",
    wxString::Format(wxT("%i"), mMachineIndex));
}

/**
 * Load the machine adapter from XML
 * @param node The node we are loading from
 */
void MachineAdapter::XmlLoad(wxXmlNode* node)
{
    if (node->GetName() == L"machine")
    {
        int machineNum = wxAtoi(node->GetAttribute(L"machinenumber", L"1"));
        int machineIndex = wxAtoi(node->GetAttribute(L"machineindex", L"1"));

        mMachineIndex = machineIndex;
        mMachine->ChooseMachine(machineNum);
    }
}
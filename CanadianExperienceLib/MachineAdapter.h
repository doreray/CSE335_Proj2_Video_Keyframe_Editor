/**
 * @file MachineAdapter.h
 * @author Hoang Lam Pham
 *
 * Adapter for our machine systems
 */

#ifndef CANADIANEXPERIENCE_MACHINEADAPTER_H
#define CANADIANEXPERIENCE_MACHINEADAPTER_H
#include "Drawable.h"
#include <machine-api.h>

/**
 * Adapter for our machine systems
 */
class MachineAdapter : public Drawable
{
private:
    /// Machine to be adapted into the Canadian Experience
    std::shared_ptr<IMachineSystem> mMachine;

    /// Machine chosen
    int mMachineNumber = 1;

    /// Starting frame of the machine
    int mStartFrame = 0;

    /// Resource Directory to be used for images
    std::wstring mResourcesDir;

    /// Timeline machine is using
    Timeline* mTimeline = nullptr;

    /// Machine index, 1 or 2, used to determine the starting frame
    int mMachineIndex;
public:
    /// Constructor
    MachineAdapter(const std::wstring& name, const std::wstring resourcesDir, int machineIndex);

    /// Copy constructor (disabled)
    MachineAdapter(const MachineAdapter &) = delete;

    /// Assignment operator
    void operator=(const MachineAdapter &) = delete;

    bool HitTest(wxPoint pos) override;
    void SetTimeline(Timeline* timeline) override;
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    void GetKeyframe() override;
    bool ChooseMachine(wxFrame* parent) const;
    void XmlSave(wxXmlNode* node) override;
    void XmlLoad(wxXmlNode* node) override;
};


#endif //CANADIANEXPERIENCE_MACHINEADAPTER_H
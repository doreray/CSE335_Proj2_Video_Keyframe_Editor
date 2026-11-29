/**
 * @file MachineDlg.cpp
 * @author Hoang Lam Pham
 */

#include "pch.h"
#include <wx/xrc/xmlres.h>
#include <wx/valnum.h>

#include "MachineDlg.h"

#include "Timeline.h"

/**
 * Constructor
 * @param parent The parent window we will center in
 * @param timeline Pointer to the timeline we are editing
 */
MachineDlg::MachineDlg(wxWindow* parent, Timeline* timeline) : mTimeline(timeline)
{
    wxXmlResource::Get()->LoadDialog(this, parent, L"MachineDlg");

    mMachine1StartingFrame = timeline->GetMachine1StartingFrame();
    mMachine2StartingFrame = timeline->GetMachine2StartingFrame();

    Bind(wxEVT_BUTTON, &MachineDlg::OnOK, this, wxID_OK);

    auto machine1Ctrl = XRCCTRL(*this, "MachineDlgMachine1Start", wxTextCtrl);
    wxIntegerValidator<int> machine1Validator(&mMachine1StartingFrame);
    machine1Validator.SetRange(0, 300);
    machine1Ctrl->SetValidator(machine1Validator);

    auto machine2Ctrl = XRCCTRL(*this, "MachineDlgMachine2Start", wxTextCtrl);
    wxIntegerValidator<int> machine2Validator(&mMachine2StartingFrame);
    machine2Validator.SetRange(0, 300);
    machine2Ctrl->SetValidator(machine2Validator);
}

/**
 * Handle an OK button press
 * @param event Button event
 */
void MachineDlg::OnOK(wxCommandEvent& event)
{
    if ( Validate() && TransferDataFromWindow() )
    {
        // Success! Set values in the class
        mTimeline->SetMachine1StartingFrame(mMachine1StartingFrame);
        mTimeline->SetMachine2StartingFrame(mMachine2StartingFrame);

        EndModal(wxID_OK);
    }
}
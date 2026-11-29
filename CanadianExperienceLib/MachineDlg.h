/**
 * @file MachineDlg.h
 * @author Hoang Lam Pham
 *
 * Machine Dialog box to set the starting frame
 */

#ifndef CANADIANEXPERIENCE_MACHINEDLG_H
#define CANADIANEXPERIENCE_MACHINEDLG_H

class Timeline;

/**
 * Machine Dialog box to set the starting frame
 */
class MachineDlg final : public wxDialog
{
private:
    void OnOK(wxCommandEvent& event);

    /// The pointer to the Timeline
    Timeline *mTimeline;

    /// Machine 1 Starting Frame
    int mMachine1StartingFrame;

    /// Machine 2 Starting Frame
    int mMachine2StartingFrame;

public:
    MachineDlg(wxWindow *parent, Timeline *timeline);
};


#endif //CANADIANEXPERIENCE_MACHINEDLG_H
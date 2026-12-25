#pragma once

#include <wx/wx.h>

class CircleButton;
class wxColourPickerCtrl;
class wxColourPickerEvent;

// Demo dialog for the CircleButton control. It shows:
//   - different shapes and sizes (circle, ellipse, small, large)
//   - different body and text colours
//   - automatic label fitting, a bold font and the disabled state
//   - classes derived from CircleButton that override the virtual hooks
//   - a playground that changes one button through all of its setters
//   - a live log of every event the buttons send
class CircleButtonExampleDialog : public wxDialog
{
public:
    explicit CircleButtonExampleDialog(wxWindow* parent);

private:
    // ---- Building the sections --------------------------------------------
    wxSizer* CreateShapesSection();
    wxSizer* CreateColoursSection();
    wxSizer* CreateLabelsSection();
    wxSizer* CreateDerivedSection();
    wxSizer* CreatePlaygroundSection();
    wxSizer* CreateLogSection();

    // ---- Event handlers -----------------------------------------------------
    void OnCircleButtonEvent(wxCommandEvent& event);   // all three event types
    void OnPlaygroundText(wxCommandEvent& event);
    void OnPlaygroundColour(wxColourPickerEvent& event);
    void OnPlaygroundTextColour(wxColourPickerEvent& event);
    void OnPlaygroundWidth(wxCommandEvent& event);
    void OnPlaygroundHeight(wxCommandEvent& event);
    void OnPlaygroundOptions(wxCommandEvent& event);

    void ApplyPlaygroundSize();
    void Log(const wxString& line);

    // ---- Controls -----------------------------------------------------------
    CircleButton*       m_disabledButton  = nullptr;
    CircleButton*       m_playButton      = nullptr;
    wxTextCtrl*         m_playText        = nullptr;
    wxColourPickerCtrl* m_playColour      = nullptr;
    wxColourPickerCtrl* m_playTextColour  = nullptr;
    wxSlider*           m_playWidth       = nullptr;
    wxSlider*           m_playHeight      = nullptr;
    wxCheckBox*         m_playRound       = nullptr;
    wxCheckBox*         m_playEnabled     = nullptr;
    wxCheckBox*         m_playBold        = nullptr;
    wxStaticText*       m_stateLabel      = nullptr;
    wxTextCtrl*         m_log             = nullptr;
};

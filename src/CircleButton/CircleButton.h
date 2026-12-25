#pragma once

#include <wx/wx.h>

// ---------------------------------------------------------------------------
// Events sent by CircleButton (in addition to the virtual hooks below).
// Bind them like any other command event:
//     btn->Bind(wxEVT_CIRCLEBUTTON_CLICKED,  &MyFrame::OnPressed,  this);
//     btn->Bind(wxEVT_CIRCLEBUTTON_RELEASED, &MyFrame::OnReleased, this);
// A standard wxEVT_BUTTON is also sent when the mouse button is released
// while the pointer is still over the button (a complete "click").
// ---------------------------------------------------------------------------
wxDECLARE_EVENT(wxEVT_CIRCLEBUTTON_CLICKED,  wxCommandEvent);
wxDECLARE_EVENT(wxEVT_CIRCLEBUTTON_RELEASED, wxCommandEvent);

// A round (or, for a non-square size, elliptical) push button with a 3D look.
class CircleButton : public wxControl
{
public:
    enum class State
    {
        RELEASED,
        CLICKED
    };

    CircleButton() = default;

    CircleButton(wxWindow*        parent,
                 wxWindowID       id    = wxID_ANY,
                 const wxString&  text  = "Button",
                 const wxPoint&   pos   = wxDefaultPosition,
                 const wxSize&    size  = wxDefaultSize,
                 long             style = wxBORDER_NONE,
                 const wxString&  name  = "CircleButton");

    // Releases the mouse capture if the button is destroyed while held down
    // (e.g. its dialog is closed with Esc while the mouse button is pressed).
    ~CircleButton() override;

    bool Create(wxWindow*        parent,
                wxWindowID       id    = wxID_ANY,
                const wxString&  text  = "Button",
                const wxPoint&   pos   = wxDefaultPosition,
                const wxSize&    size  = wxDefaultSize,
                long             style = wxBORDER_NONE,
                const wxString&  name  = "CircleButton");

    // ---- Properties -------------------------------------------------------
    void setColor(const wxColour& color);       // body colour of the knob
    void setSize(const wxSize& size);           // equal width/height -> circle, else ellipse
    void setText(const wxString& text);         // label, always shown on one line
    void setTextColor(const wxColour& color);   // label colour (default: black)

    const wxColour& getColor()     const { return m_color; }
    const wxString& getText()      const { return m_text; }
    const wxColour& getTextColor() const { return m_textColor; }
    State           getState()     const { return m_state; }

protected:
    // ---- Hooks for derived classes ----------------------------------------
    // Called when the left mouse button goes down on the button
    // (state RELEASED -> CLICKED).
    virtual void onButtonClicked() {}

    // Called when the left mouse button is released again
    // (state CLICKED -> RELEASED), wherever the pointer is at that moment.
    virtual void onButtonReleased() {}

    wxSize DoGetBestSize() const override;

private:
    void Init();

    void OnPaint(wxPaintEvent& event);
    void OnLeftDown(wxMouseEvent& event);
    void OnLeftUp(wxMouseEvent& event);
    void OnCaptureLost(wxMouseCaptureLostEvent& event);
    void OnSize(wxSizeEvent& event);

    bool HitTestEllipse(const wxPoint& pt) const;
    void Press();
    void Release(bool insideButton);
    void SendEvent(wxEventType type);

    wxColour m_color     = wxColour(70, 130, 200);
    wxColour m_textColor = *wxBLACK;
    wxString m_text      = "Button";
    State    m_state     = State::RELEASED;

    wxDECLARE_DYNAMIC_CLASS(CircleButton);
};

#include "CircleButton.h"

#include <wx/dcbuffer.h>
#include <wx/graphics.h>

#include <algorithm>
#include <cmath>
#include <memory>

wxDEFINE_EVENT(wxEVT_CIRCLEBUTTON_CLICKED,  wxCommandEvent);
wxDEFINE_EVENT(wxEVT_CIRCLEBUTTON_RELEASED, wxCommandEvent);

wxIMPLEMENT_DYNAMIC_CLASS(CircleButton, wxControl);

namespace
{
    // Shade a colour: < 100 darker, > 100 lighter (100 = unchanged).
    wxColour Shade(const wxColour& c, int lightness)
    {
        return c.ChangeLightness(lightness);
    }
}

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------
CircleButton::CircleButton(wxWindow* parent, wxWindowID id, const wxString& text,
                           const wxPoint& pos, const wxSize& size,
                           long style, const wxString& name)
{
    Create(parent, id, text, pos, size, style, name);
}

CircleButton::~CircleButton()
{
    if (HasCapture())
        ReleaseMouse();
}

bool CircleButton::Create(wxWindow* parent, wxWindowID id, const wxString& text,
                          const wxPoint& pos, const wxSize& size,
                          long style, const wxString& name)
{
    // Must be set before the native window is created (required by GTK).
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    if (!wxControl::Create(parent, id, pos, size, style, wxDefaultValidator, name))
        return false;

    m_text = text;
    SetLabel(text);
    Init();
    SetInitialSize(size);
    return true;
}

void CircleButton::Init()
{
    Bind(wxEVT_PAINT,              &CircleButton::OnPaint,       this);
    Bind(wxEVT_LEFT_DOWN,          &CircleButton::OnLeftDown,    this);
    // A fast second click arrives as a double-click event on some platforms.
    Bind(wxEVT_LEFT_DCLICK,        &CircleButton::OnLeftDown,    this);
    Bind(wxEVT_LEFT_UP,            &CircleButton::OnLeftUp,      this);
    Bind(wxEVT_MOUSE_CAPTURE_LOST, &CircleButton::OnCaptureLost, this);
    Bind(wxEVT_SIZE,               &CircleButton::OnSize,        this);
}

// ---------------------------------------------------------------------------
// Properties
// ---------------------------------------------------------------------------
void CircleButton::setColor(const wxColour& color)
{
    if (!color.IsOk())
        return;
    m_color = color;
    Refresh();
}

void CircleButton::setSize(const wxSize& size)
{
    // Becomes the minimum and best size, so sizers keep this size too.
    SetInitialSize(size);
    if (GetParent())
        GetParent()->Layout();
    Refresh();
}

void CircleButton::setText(const wxString& text)
{
    m_text = text;
    SetLabel(text);
    Refresh();
}

void CircleButton::setTextColor(const wxColour& color)
{
    if (!color.IsOk())
        return;
    m_textColor = color;
    Refresh();
}

wxSize CircleButton::DoGetBestSize() const
{
    return FromDIP(wxSize(80, 80));
}

// ---------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------
void CircleButton::OnPaint(wxPaintEvent&)
{
    wxAutoBufferedPaintDC dc(this);

    // The corners outside the ellipse take the parent's background.
    const wxWindow* bgWin = GetParent() ? GetParent() : this;
    dc.SetBackground(wxBrush(bgWin->GetBackgroundColour()));
    dc.Clear();

    std::unique_ptr<wxGraphicsContext> gc(wxGraphicsContext::Create(dc));
    if (!gc)
        return;
    gc->SetAntialiasMode(wxANTIALIAS_DEFAULT);

    const wxSize client = GetClientSize();
    const double x0 = 0.5, y0 = 0.5;            // half pixel for crisp anti-aliasing
    const double w  = client.x - 1.0;
    const double h  = client.y - 1.0;
    if (w < 4 || h < 4)
        return;

    const bool     pressed = (m_state == State::CLICKED);
    const wxColour base    = IsEnabled() ? m_color : wxColour(m_color).MakeDisabled();

    // ---- 1. Bezel: a ring lit from the top left (inverted when pressed) ---
    const wxColour bezelLight = Shade(base, 165);
    const wxColour bezelDark  = Shade(base, 45);
    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->SetBrush(gc->CreateLinearGradientBrush(
        x0, y0, x0 + w, y0 + h,
        pressed ? bezelDark  : bezelLight,
        pressed ? bezelLight : bezelDark));
    gc->DrawEllipse(x0, y0, w, h);

    // ---- 2. Knob: a dome with a radial gradient ---------------------------
    const double bezel = std::max(2.0, std::min(w, h) * 0.07);
    const double kw = w - 2 * bezel;
    const double kh = h - 2 * bezel;
    const double cx = x0 + w / 2;
    const double cy = y0 + h / 2;

    if (kw > 0 && kh > 0)
    {
        // Draw in a unit-circle coordinate system scaled to the knob, so the
        // gradient follows the ellipse shape for non-square sizes.
        gc->PushState();
        gc->Translate(cx, cy);
        gc->Scale(kw / 2, kh / 2);

        wxGraphicsGradientStops stops;
        if (pressed)
        {
            // Pushed in: darker, light comes from the lower right
            stops = wxGraphicsGradientStops(Shade(base, 95), Shade(base, 55));
            stops.Add(Shade(base, 80), 0.6f);
            gc->SetBrush(gc->CreateRadialGradientBrush(0.25, 0.3, 0.0, 0.0, 1.15, stops));
        }
        else
        {
            // Raised: bright spot at the upper left, darker towards the rim
            stops = wxGraphicsGradientStops(Shade(base, 150), Shade(base, 65));
            stops.Add(base, 0.55f);
            gc->SetBrush(gc->CreateRadialGradientBrush(-0.35, -0.4, 0.0, 0.0, 1.0, stops));
        }
        gc->DrawEllipse(-1.0, -1.0, 2.0, 2.0);

        // Glossy highlight on the upper half of a raised knob
        if (!pressed)
        {
            gc->SetBrush(gc->CreateLinearGradientBrush(
                0.0, -0.9, 0.0, -0.1,
                wxColour(255, 255, 255, 120), wxColour(255, 255, 255, 0)));
            gc->DrawEllipse(-0.62, -0.9, 1.24, 0.8);
        }
        gc->PopState();
    }

    // ---- 3. Thin outline ---------------------------------------------------
    gc->SetBrush(*wxTRANSPARENT_BRUSH);
    gc->SetPen(wxPen(Shade(base, 35), 1));
    gc->DrawEllipse(x0, y0, w, h);

    // ---- 4. Label: largest font that fits on one line inside the knob -----
    if (m_text.empty() || kw <= 0 || kh <= 0)
        return;

    const double a = kw / 2 * 0.88;     // usable semi-axes, with some padding
    const double b = kh / 2 * 0.88;

    wxFont font = GetFont();
    auto fits = [&](int pt, double& tw, double& th)
    {
        font.SetPointSize(pt);
        gc->SetFont(font, m_textColor);
        gc->GetTextExtent(m_text, &tw, &th);
        const double halfH = th / 2;
        if (halfH >= b)
            return false;
        // Half the width available at the text's top/bottom edge
        const double halfW = a * std::sqrt(1.0 - (halfH / b) * (halfH / b));
        return tw / 2 <= halfW;
    };

    // Binary search for the largest point size that fits
    double tw = 0, th = 0;
    int lo = 1;
    int hi = std::max(2, static_cast<int>(kh));
    while (lo < hi)
    {
        const int mid = (lo + hi + 1) / 2;
        if (fits(mid, tw, th))
            lo = mid;
        else
            hi = mid - 1;
    }
    fits(lo, tw, th);   // select the final font and measure it

    wxColour textColor = m_textColor;
    if (!IsEnabled())
        textColor = textColor.MakeDisabled();
    gc->SetFont(font, textColor);

    const double offset = pressed ? 1.0 : 0.0;  // label moves in with the knob
    gc->DrawText(m_text, cx - tw / 2 + offset, cy - th / 2 + offset);
}

void CircleButton::OnSize(wxSizeEvent& event)
{
    Refresh();      // the whole drawing depends on the size
    event.Skip();
}

// ---------------------------------------------------------------------------
// Mouse handling
// ---------------------------------------------------------------------------
bool CircleButton::HitTestEllipse(const wxPoint& pt) const
{
    const wxSize sz = GetClientSize();
    const double a = sz.x / 2.0;
    const double b = sz.y / 2.0;
    if (a <= 0 || b <= 0)
        return false;
    const double dx = (pt.x + 0.5 - a) / a;
    const double dy = (pt.y + 0.5 - b) / b;
    return dx * dx + dy * dy <= 1.0;
}

void CircleButton::OnLeftDown(wxMouseEvent& event)
{
    // Clicks in the corners outside the ellipse are ignored.
    if (!IsEnabled() || m_state == State::CLICKED || !HitTestEllipse(event.GetPosition()))
    {
        event.Skip();
        return;
    }

    if (!HasCapture())
        CaptureMouse();     // get the button-up even when it happens outside
    Press();
}

void CircleButton::OnLeftUp(wxMouseEvent& event)
{
    if (m_state != State::CLICKED)
    {
        event.Skip();
        return;
    }

    if (HasCapture())
        ReleaseMouse();
    Release(HitTestEllipse(event.GetPosition()));
}

void CircleButton::OnCaptureLost(wxMouseCaptureLostEvent&)
{
    // E.g. a dialog popped up while the button was held: no complete click.
    if (m_state == State::CLICKED)
        Release(false);
}

void CircleButton::Press()
{
    m_state = State::CLICKED;
    Refresh();
    Update();

    onButtonClicked();
    SendEvent(wxEVT_CIRCLEBUTTON_CLICKED);
}

void CircleButton::Release(bool insideButton)
{
    m_state = State::RELEASED;
    Refresh();
    Update();

    onButtonReleased();
    SendEvent(wxEVT_CIRCLEBUTTON_RELEASED);
    if (insideButton)
        SendEvent(wxEVT_BUTTON);
}

void CircleButton::SendEvent(wxEventType type)
{
    wxCommandEvent evt(type, GetId());
    evt.SetEventObject(this);
    evt.SetString(m_text);
    ProcessWindowEvent(evt);
}

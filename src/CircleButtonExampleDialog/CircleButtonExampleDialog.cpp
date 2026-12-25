#include "CircleButtonExampleDialog.h"

#include "CircleButton/CircleButton.h"

#include <wx/clrpicker.h>
#include <wx/datetime.h>
#include <wx/statline.h>
#include <wx/stopwatch.h>

namespace
{
    // =======================================================================
    // Example classes derived from CircleButton
    // =======================================================================

    // Counts complete clicks and shows the count as its label.
    // Turns orange while it is held down (virtual hooks).
    class CounterButton : public CircleButton
    {
    public:
        explicit CounterButton(wxWindow* parent)
            : CircleButton(parent, wxID_ANY, "0")
        {
            setColor(m_idle);
            setTextColor(*wxWHITE);
            setSize(wxSize(90, 90));

            // Count only complete clicks (released inside the button).
            Bind(wxEVT_BUTTON, [this](wxCommandEvent& event) {
                setText(wxString::Format("%d", ++m_count));
                event.Skip();               // let the dialog log it too
            });
        }

    protected:
        void onButtonClicked()  override { setColor(m_active); }
        void onButtonReleased() override { setColor(m_idle); }

    private:
        wxColour m_idle   = wxColour(70, 130, 200);
        wxColour m_active = wxColour(240, 150, 40);
        int      m_count  = 0;
    };

    // Measures how long it was held down and shows the time as its label.
    class HoldTimerButton : public CircleButton
    {
    public:
        explicit HoldTimerButton(wxWindow* parent)
            : CircleButton(parent, wxID_ANY, "Hold me")
        {
            setColor(wxColour(130, 90, 190));
            setTextColor(*wxWHITE);
            setSize(wxSize(90, 90));
        }

    protected:
        void onButtonClicked() override
        {
            m_watch.Start();
            setText("holding...");
        }

        void onButtonReleased() override
        {
            setText(wxString::Format("%.2f s", m_watch.Time() / 1000.0));
        }

    private:
        wxStopWatch m_watch;
    };

    // Switches between ON and OFF on every complete click.
    class PowerButton : public CircleButton
    {
    public:
        explicit PowerButton(wxWindow* parent)
            : CircleButton(parent, wxID_ANY, "OFF")
        {
            setTextColor(*wxWHITE);
            setSize(wxSize(90, 90));
            SetFont(GetFont().Bold());
            Apply();

            Bind(wxEVT_BUTTON, [this](wxCommandEvent& event) {
                m_on = !m_on;
                Apply();
                event.Skip();
            });
        }

    private:
        void Apply()
        {
            setColor(m_on ? wxColour(50, 170, 80) : wxColour(110, 110, 115));
            setText(m_on ? "ON" : "OFF");
        }

        bool m_on = false;
    };

    // =======================================================================
    // Layout helpers
    // =======================================================================

    // Puts a button with a small grey caption below it into a row.
    void AddWithCaption(wxSizer* row, wxWindow* parent, wxWindow* button,
                        const wxString& caption)
    {
        auto* column = new wxBoxSizer(wxVERTICAL);
        column->Add(button, wxSizerFlags().CenterHorizontal());

        auto* text = new wxStaticText(parent, wxID_ANY, caption,
                                      wxDefaultPosition, wxDefaultSize,
                                      wxALIGN_CENTRE_HORIZONTAL);
        text->SetFont(text->GetFont().Smaller());
        text->SetForegroundColour(wxColour(100, 100, 110));
        column->Add(text, wxSizerFlags().CenterHorizontal().Border(wxTOP, 3));

        row->Add(column, wxSizerFlags().Bottom().Border(wxALL, 6));
    }

    // Creates a CircleButton with the given look in one call.
    CircleButton* MakeButton(wxWindow* parent, const wxString& text,
                             const wxColour& color, const wxColour& textColor,
                             const wxSize& size)
    {
        auto* button = new CircleButton(parent, wxID_ANY, text);
        button->setColor(color);
        button->setTextColor(textColor);
        button->setSize(size);
        return button;
    }

    wxString StateName(CircleButton::State state)
    {
        return state == CircleButton::State::CLICKED ? "CLICKED" : "RELEASED";
    }
}

// ===========================================================================
// Construction
// ===========================================================================
CircleButtonExampleDialog::CircleButtonExampleDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, "CircleButton examples",
               wxDefaultPosition, wxDefaultSize,
               wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER)
{
    auto* intro = new wxStaticText(this, wxID_ANY,
        "Press and hold any of the round buttons. Each button shows a different "
        "use of the CircleButton control, and the log on the right shows every "
        "event the buttons send.");
    intro->Wrap(FromDIP(900));

    // Left column: fixed examples
    auto* left = new wxBoxSizer(wxVERTICAL);
    left->Add(CreateShapesSection(),  wxSizerFlags().Expand());
    left->Add(CreateColoursSection(), wxSizerFlags().Expand().Border(wxTOP));
    left->Add(CreateLabelsSection(),  wxSizerFlags().Expand().Border(wxTOP));
    left->Add(CreateDerivedSection(), wxSizerFlags().Expand().Border(wxTOP));

    // Right column: playground and log
    auto* right = new wxBoxSizer(wxVERTICAL);
    right->Add(CreatePlaygroundSection(), wxSizerFlags().Expand());
    right->Add(CreateLogSection(), wxSizerFlags(1).Expand().Border(wxTOP));

    auto* columns = new wxBoxSizer(wxHORIZONTAL);
    columns->Add(left,  wxSizerFlags().Expand());
    columns->Add(right, wxSizerFlags(1).Expand().Border(wxLEFT));

    auto* main = new wxBoxSizer(wxVERTICAL);
    main->Add(intro,   wxSizerFlags().Expand().Border(wxALL));
    main->Add(columns, wxSizerFlags(1).Expand().Border(wxLEFT | wxRIGHT));
    main->Add(new wxStaticLine(this), wxSizerFlags().Expand().Border(wxALL));
    main->Add(CreateStdDialogButtonSizer(wxCLOSE),
              wxSizerFlags().Expand().Border(wxLEFT | wxRIGHT | wxBOTTOM));
    SetSizerAndFit(main);
    SetEscapeId(wxID_CLOSE);        // the Close button and Esc close the dialog

    // CircleButton events are command events: they travel up to the dialog,
    // so one handler here sees the events of every button.
    Bind(wxEVT_CIRCLEBUTTON_CLICKED,  &CircleButtonExampleDialog::OnCircleButtonEvent, this);
    Bind(wxEVT_CIRCLEBUTTON_RELEASED, &CircleButtonExampleDialog::OnCircleButtonEvent, this);
    Bind(wxEVT_BUTTON,                &CircleButtonExampleDialog::OnCircleButtonEvent, this);

    Centre();
}

// ===========================================================================
// Sections
// ===========================================================================
wxSizer* CircleButtonExampleDialog::CreateShapesSection()
{
    auto* box = new wxStaticBoxSizer(wxHORIZONTAL, this, "Shapes and sizes  (setSize)");
    wxWindow* p = box->GetStaticBox();
    const wxColour blue(70, 130, 200);

    AddWithCaption(box, p, MakeButton(p, "S",      blue, *wxBLACK, wxSize(44, 44)),   "44 x 44");
    AddWithCaption(box, p, new CircleButton(p),                                       "default 80 x 80");
    AddWithCaption(box, p, MakeButton(p, "Large",  blue, *wxBLACK, wxSize(120, 120)), "120 x 120");
    AddWithCaption(box, p, MakeButton(p, "Wide",   blue, *wxBLACK, wxSize(150, 75)),  "150 x 75");
    AddWithCaption(box, p, MakeButton(p, "Tall",   blue, *wxBLACK, wxSize(65, 120)),  "65 x 120");
    return box;
}

wxSizer* CircleButtonExampleDialog::CreateColoursSection()
{
    auto* box = new wxStaticBoxSizer(wxHORIZONTAL, this, "Colours  (setColor, setTextColor)");
    wxWindow* p = box->GetStaticBox();
    const wxSize size(72, 72);

    AddWithCaption(box, p, MakeButton(p, "Stop",  wxColour(210, 50, 50),   *wxWHITE, size), "red / white");
    AddWithCaption(box, p, MakeButton(p, "Wait",  wxColour(245, 195, 40),  *wxBLACK, size), "yellow / black");
    AddWithCaption(box, p, MakeButton(p, "Go",    wxColour(50, 170, 80),   *wxWHITE, size), "green / white");
    AddWithCaption(box, p, MakeButton(p, "Info",  wxColour(40, 170, 190),  wxColour(10, 40, 60), size), "teal / navy");
    AddWithCaption(box, p, MakeButton(p, "Metal", wxColour(160, 165, 175), *wxBLACK, size), "grey / black");
    AddWithCaption(box, p, MakeButton(p, "Night", wxColour(45, 50, 70),    wxColour(250, 210, 90), size), "dark / gold");
    return box;
}

wxSizer* CircleButtonExampleDialog::CreateLabelsSection()
{
    auto* box = new wxStaticBoxSizer(wxHORIZONTAL, this, "Labels, fonts and states  (setText)");
    wxWindow* p = box->GetStaticBox();
    const wxColour orange(240, 160, 40);

    AddWithCaption(box, p, MakeButton(p, "OK", orange, *wxBLACK, wxSize(80, 80)), "short label");
    AddWithCaption(box, p, MakeButton(p, "A much longer label", orange, *wxBLACK, wxSize(80, 80)),
                   "long label shrinks");

    auto* bold = MakeButton(p, "Bold", orange, *wxBLACK, wxSize(80, 80));
    bold->SetFont(bold->GetFont().Bold().Italic());
    AddWithCaption(box, p, bold, "bold italic font");

    m_disabledButton = MakeButton(p, "Disabled", orange, *wxBLACK, wxSize(80, 80));
    m_disabledButton->Disable();
    AddWithCaption(box, p, m_disabledButton, "Disable()");

    auto* toggle = new wxCheckBox(p, wxID_ANY, "Enable it");
    toggle->Bind(wxEVT_CHECKBOX, [this](wxCommandEvent& event) {
        m_disabledButton->Enable(event.IsChecked());
        m_disabledButton->setText(event.IsChecked() ? "Enabled" : "Disabled");
    });
    box->Add(toggle, wxSizerFlags().CenterVertical().Border(wxALL, 6));
    return box;
}

wxSizer* CircleButtonExampleDialog::CreateDerivedSection()
{
    auto* box = new wxStaticBoxSizer(wxHORIZONTAL, this,
                                     "Derived classes  (onButtonClicked, onButtonReleased)");
    wxWindow* p = box->GetStaticBox();

    AddWithCaption(box, p, new CounterButton(p),   "CounterButton:\ncounts clicks,\norange while held");
    AddWithCaption(box, p, new HoldTimerButton(p), "HoldTimerButton:\nshows how long\nit was held");
    AddWithCaption(box, p, new PowerButton(p),     "PowerButton:\nON / OFF\non every click");
    return box;
}

wxSizer* CircleButtonExampleDialog::CreatePlaygroundSection()
{
    auto* box = new wxStaticBoxSizer(wxHORIZONTAL, this, "Playground: change one button live");
    wxWindow* p = box->GetStaticBox();

    // The button sits on its own "stage" panel with a fixed size, so changing
    // its size does not resize the dialog. The stage has a different colour
    // to show that the corners take the parent's background colour.
    auto* stage = new wxPanel(p, wxID_ANY, wxDefaultPosition, FromDIP(wxSize(230, 230)));
    stage->SetBackgroundColour(wxColour(225, 230, 238));
    stage->SetMinSize(FromDIP(wxSize(230, 230)));

    m_playButton = MakeButton(stage, "Play", wxColour(200, 60, 60), *wxWHITE, wxSize(120, 120));
    auto* stageSizer = new wxBoxSizer(wxVERTICAL);
    stageSizer->AddStretchSpacer();
    stageSizer->Add(m_playButton, wxSizerFlags().CenterHorizontal());
    stageSizer->AddStretchSpacer();
    stage->SetSizer(stageSizer);

    // Controls
    m_playText       = new wxTextCtrl(p, wxID_ANY, m_playButton->getText());
    m_playColour     = new wxColourPickerCtrl(p, wxID_ANY, m_playButton->getColor());
    m_playTextColour = new wxColourPickerCtrl(p, wxID_ANY, m_playButton->getTextColor());
    m_playWidth      = new wxSlider(p, wxID_ANY, 120, 30, 220, wxDefaultPosition,
                                    FromDIP(wxSize(150, -1)), wxSL_HORIZONTAL | wxSL_VALUE_LABEL);
    m_playHeight     = new wxSlider(p, wxID_ANY, 120, 30, 220, wxDefaultPosition,
                                    FromDIP(wxSize(150, -1)), wxSL_HORIZONTAL | wxSL_VALUE_LABEL);
    m_playRound      = new wxCheckBox(p, wxID_ANY, "Keep it round");
    m_playEnabled    = new wxCheckBox(p, wxID_ANY, "Enabled");
    m_playBold       = new wxCheckBox(p, wxID_ANY, "Bold font");
    m_playRound->SetValue(true);
    m_playEnabled->SetValue(true);

    auto* grid = new wxFlexGridSizer(2, wxSize(FromDIP(8), FromDIP(4)));
    grid->AddGrowableCol(1);
    auto addRow = [&](const wxString& label, wxWindow* ctrl) {
        grid->Add(new wxStaticText(p, wxID_ANY, label), wxSizerFlags().CenterVertical());
        grid->Add(ctrl, wxSizerFlags().Expand().CenterVertical());
    };
    addRow("setText:",      m_playText);
    addRow("setColor:",     m_playColour);
    addRow("setTextColor:", m_playTextColour);
    addRow("Width:",        m_playWidth);
    addRow("Height:",       m_playHeight);
    grid->AddSpacer(0);
    grid->Add(m_playRound);
    grid->AddSpacer(0);
    grid->Add(m_playEnabled);
    grid->AddSpacer(0);
    grid->Add(m_playBold);

    m_stateLabel = new wxStaticText(p, wxID_ANY, "getState(): RELEASED");
    m_stateLabel->SetFont(m_stateLabel->GetFont().Bold());

    auto* controls = new wxBoxSizer(wxVERTICAL);
    controls->Add(grid, wxSizerFlags().Expand());
    controls->Add(m_stateLabel, wxSizerFlags().Border(wxTOP, FromDIP(10)));

    box->Add(stage,    wxSizerFlags().Border(wxALL, 6));
    box->Add(controls, wxSizerFlags(1).Expand().Border(wxALL, 6));

    // Bindings
    m_playText->Bind(wxEVT_TEXT, &CircleButtonExampleDialog::OnPlaygroundText, this);
    m_playColour->Bind(wxEVT_COLOURPICKER_CHANGED,
                       &CircleButtonExampleDialog::OnPlaygroundColour, this);
    m_playTextColour->Bind(wxEVT_COLOURPICKER_CHANGED,
                           &CircleButtonExampleDialog::OnPlaygroundTextColour, this);
    m_playWidth->Bind(wxEVT_SLIDER,  &CircleButtonExampleDialog::OnPlaygroundWidth,  this);
    m_playHeight->Bind(wxEVT_SLIDER, &CircleButtonExampleDialog::OnPlaygroundHeight, this);
    m_playRound->Bind(wxEVT_CHECKBOX,   &CircleButtonExampleDialog::OnPlaygroundOptions, this);
    m_playEnabled->Bind(wxEVT_CHECKBOX, &CircleButtonExampleDialog::OnPlaygroundOptions, this);
    m_playBold->Bind(wxEVT_CHECKBOX,    &CircleButtonExampleDialog::OnPlaygroundOptions, this);
    return box;
}

wxSizer* CircleButtonExampleDialog::CreateLogSection()
{
    auto* box = new wxStaticBoxSizer(wxVERTICAL, this, "Event log");
    wxWindow* p = box->GetStaticBox();

    m_log = new wxTextCtrl(p, wxID_ANY, wxEmptyString, wxDefaultPosition,
                           FromDIP(wxSize(-1, 160)),
                           wxTE_MULTILINE | wxTE_READONLY | wxTE_DONTWRAP);
    m_log->SetFont(wxFontInfo(9).Family(wxFONTFAMILY_TELETYPE));

    auto* clear = new wxButton(p, wxID_ANY, "Clear log");
    clear->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { m_log->Clear(); });

    box->Add(m_log, wxSizerFlags(1).Expand().Border(wxALL, 4));
    box->Add(clear, wxSizerFlags().Right().Border(wxLEFT | wxRIGHT | wxBOTTOM, 4));
    return box;
}

// ===========================================================================
// Event handlers
// ===========================================================================
void CircleButtonExampleDialog::OnCircleButtonEvent(wxCommandEvent& event)
{
    // wxEVT_BUTTON also comes from ordinary buttons (Close, Clear log):
    // pass those on so they keep working.
    auto* button = wxDynamicCast(event.GetEventObject(), CircleButton);
    if (!button)
    {
        event.Skip();
        return;
    }

    wxString what;
    if (event.GetEventType() == wxEVT_CIRCLEBUTTON_CLICKED)
        what = "CIRCLEBUTTON_CLICKED ";
    else if (event.GetEventType() == wxEVT_CIRCLEBUTTON_RELEASED)
        what = "CIRCLEBUTTON_RELEASED";
    else
        what = "BUTTON (full click)  ";

    Log(wxString::Format("%s  %s  \"%s\"",
                         wxDateTime::UNow().Format("%H:%M:%S.%l"), what, event.GetString()));
    m_stateLabel->SetLabel(wxString::Format("getState() of \"%s\": %s",
                                            button->getText(), StateName(button->getState())));
}

void CircleButtonExampleDialog::OnPlaygroundText(wxCommandEvent&)
{
    m_playButton->setText(m_playText->GetValue());
}

void CircleButtonExampleDialog::OnPlaygroundColour(wxColourPickerEvent& event)
{
    m_playButton->setColor(event.GetColour());
}

void CircleButtonExampleDialog::OnPlaygroundTextColour(wxColourPickerEvent& event)
{
    m_playButton->setTextColor(event.GetColour());
}

void CircleButtonExampleDialog::OnPlaygroundWidth(wxCommandEvent&)
{
    if (m_playRound->IsChecked())
        m_playHeight->SetValue(m_playWidth->GetValue());
    ApplyPlaygroundSize();
}

void CircleButtonExampleDialog::OnPlaygroundHeight(wxCommandEvent&)
{
    if (m_playRound->IsChecked())
        m_playWidth->SetValue(m_playHeight->GetValue());
    ApplyPlaygroundSize();
}

void CircleButtonExampleDialog::OnPlaygroundOptions(wxCommandEvent&)
{
    if (m_playRound->IsChecked())
    {
        m_playHeight->SetValue(m_playWidth->GetValue());
        ApplyPlaygroundSize();
    }

    m_playButton->Enable(m_playEnabled->IsChecked());

    wxFont font = m_playButton->GetParent()->GetFont();
    if (m_playBold->IsChecked())
        font.MakeBold();
    m_playButton->SetFont(font);
    m_playButton->Refresh();
}

void CircleButtonExampleDialog::ApplyPlaygroundSize()
{
    // setSize() also re-runs the layout of the stage panel (the parent),
    // which keeps the button centred.
    m_playButton->setSize(wxSize(m_playWidth->GetValue(), m_playHeight->GetValue()));
}

void CircleButtonExampleDialog::Log(const wxString& line)
{
    m_log->AppendText(line + "\n");
}

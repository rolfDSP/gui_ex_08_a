#include "App.h"
#include "MainFrame.h"

wxIMPLEMENT_APP(App);

bool App::OnInit()
{
    if (!wxApp::OnInit())
        return false;

    SetAppName("WxSimpleApp");

    auto* frame = new MainFrame("wxWidgets Simple App");
    frame->Show(true);
    SetTopWindow(frame);
    return true;
}

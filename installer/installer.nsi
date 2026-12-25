; ===========================================================================
; Windows installer for WxSimpleApp (NSIS 3, Modern UI 2)
;
; Built by CMake, which passes the product data as defines:
;     cmake --build --preset windows-release --target installer
; or simply:
;     ./build.sh installer
;
; Required defines (-D on Linux, /D on Windows):
;   APP_NAME          internal name, e.g. WxSimpleApp (registry keys)
;   APP_DISPLAY_NAME  name shown to the user
;   APP_PUBLISHER     publisher shown in "Installed apps"
;   APP_COPYRIGHT     copyright string
;   APP_VERSION       version as MAJOR.MINOR.PATCH
;   APP_EXE           full path of the Release .exe to install
;   APP_EXE_NAME      file name of the .exe on the target system
;   APP_ICON          full path of res/app.ico
;   OUTPUT_FILE       full path of the setup .exe to create
; ===========================================================================

!ifndef APP_NAME
    !error "APP_NAME is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef APP_DISPLAY_NAME
    !error "APP_DISPLAY_NAME is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef APP_PUBLISHER
    !error "APP_PUBLISHER is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef APP_COPYRIGHT
    !error "APP_COPYRIGHT is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef APP_VERSION
    !error "APP_VERSION is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef APP_EXE
    !error "APP_EXE is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef APP_EXE_NAME
    !error "APP_EXE_NAME is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef APP_ICON
    !error "APP_ICON is not defined. Build the installer through CMake (target 'installer')."
!endif
!ifndef OUTPUT_FILE
    !error "OUTPUT_FILE is not defined. Build the installer through CMake (target 'installer')."
!endif

Unicode true
ManifestDPIAware true               ; sharp text on high-DPI screens
ManifestSupportedOS all             ; Windows 10/11 aware, no compatibility mode
RequestExecutionLevel admin         ; installs for all users into Program Files
SetCompressor /SOLID lzma

!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "x64.nsh"
!include "WinVer.nsh"
!include "FileFunc.nsh"

!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\${APP_NAME}"
!define SETTINGS_KEY  "Software\${APP_NAME}"

Name          "${APP_DISPLAY_NAME}"
OutFile       "${OUTPUT_FILE}"
InstallDir    "$PROGRAMFILES64\${APP_DISPLAY_NAME}"
InstallDirRegKey HKLM "${SETTINGS_KEY}" "InstallDir"   ; reuse the folder on updates
BrandingText  "${APP_DISPLAY_NAME} ${APP_VERSION}"
ShowInstDetails   show
ShowUninstDetails show

; ---- Version information of the setup .exe (Properties > Details) ---------
VIProductVersion                 "${APP_VERSION}.0"
VIFileVersion                    "${APP_VERSION}.0"
VIAddVersionKey ProductName      "${APP_DISPLAY_NAME}"
VIAddVersionKey ProductVersion   "${APP_VERSION}"
VIAddVersionKey FileVersion      "${APP_VERSION}"
VIAddVersionKey CompanyName      "${APP_PUBLISHER}"
VIAddVersionKey LegalCopyright   "${APP_COPYRIGHT}"
VIAddVersionKey FileDescription  "${APP_DISPLAY_NAME} Setup"

; ---- Look and pages -------------------------------------------------------
!define MUI_ICON   "${APP_ICON}"
!define MUI_UNICON "${APP_ICON}"
!define MUI_ABORTWARNING
!define MUI_UNABORTWARNING
!define MUI_COMPONENTSPAGE_SMALLDESC

!define MUI_WELCOMEPAGE_TEXT "Setup will install ${APP_DISPLAY_NAME} ${APP_VERSION} on your computer.$\r$\n$\r$\nClick Next to continue."
!define MUI_FINISHPAGE_RUN
!define MUI_FINISHPAGE_RUN_TEXT "Start ${APP_DISPLAY_NAME} now"
!define MUI_FINISHPAGE_RUN_FUNCTION LaunchApp

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "English"

; ---- Checks before installing ---------------------------------------------
Function .onInit
    ${IfNot} ${RunningX64}
        MessageBox MB_OK|MB_ICONSTOP "${APP_DISPLAY_NAME} needs a 64-bit version of Windows."
        Abort
    ${EndIf}
    ${IfNot} ${AtLeastWin10}
        MessageBox MB_OK|MB_ICONSTOP "${APP_DISPLAY_NAME} needs Windows 10 or Windows 11."
        Abort
    ${EndIf}
    SetRegView 64
    SetShellVarContext all          ; shortcuts for all users
FunctionEnd

; The installer runs elevated. Starting the program through Explorer gives it
; the user's normal rights instead of administrator rights.
Function LaunchApp
    Exec '"$WINDIR\explorer.exe" "$INSTDIR\${APP_EXE_NAME}"'
FunctionEnd

; ---- Components -----------------------------------------------------------
Section "${APP_DISPLAY_NAME} (required)" SecProgram
    SectionIn RO

    SetOutPath "$INSTDIR"
    File "/oname=${APP_EXE_NAME}" "${APP_EXE}"
    WriteUninstaller "$INSTDIR\Uninstall.exe"

    ; Remember the folder for updates
    WriteRegStr HKLM "${SETTINGS_KEY}" "InstallDir" "$INSTDIR"

    ; Entry in Settings > Apps > Installed apps
    WriteRegStr   HKLM "${UNINSTALL_KEY}" "DisplayName"          "${APP_DISPLAY_NAME}"
    WriteRegStr   HKLM "${UNINSTALL_KEY}" "DisplayVersion"       "${APP_VERSION}"
    WriteRegStr   HKLM "${UNINSTALL_KEY}" "Publisher"            "${APP_PUBLISHER}"
    WriteRegStr   HKLM "${UNINSTALL_KEY}" "DisplayIcon"          "$\"$INSTDIR\${APP_EXE_NAME}$\",0"
    WriteRegStr   HKLM "${UNINSTALL_KEY}" "InstallLocation"      "$INSTDIR"
    WriteRegStr   HKLM "${UNINSTALL_KEY}" "UninstallString"      "$\"$INSTDIR\Uninstall.exe$\""
    WriteRegStr   HKLM "${UNINSTALL_KEY}" "QuietUninstallString" "$\"$INSTDIR\Uninstall.exe$\" /S"
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoModify" 1
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoRepair" 1
    ${GetSize} "$INSTDIR" "/S=0K" $0 $1 $2
    IntFmt $0 "0x%08X" $0
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "EstimatedSize" "$0"
SectionEnd

Section "Start menu shortcut" SecStartMenu
    CreateShortcut "$SMPROGRAMS\${APP_DISPLAY_NAME}.lnk" "$INSTDIR\${APP_EXE_NAME}"
SectionEnd

Section /o "Desktop shortcut" SecDesktop
    CreateShortcut "$DESKTOP\${APP_DISPLAY_NAME}.lnk" "$INSTDIR\${APP_EXE_NAME}"
SectionEnd

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
    !insertmacro MUI_DESCRIPTION_TEXT ${SecProgram}   "The program itself."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecStartMenu} "Adds ${APP_DISPLAY_NAME} to the Start menu."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecDesktop}   "Puts a shortcut on the desktop of all users."
!insertmacro MUI_FUNCTION_DESCRIPTION_END

; ---- Uninstaller ----------------------------------------------------------
Function un.onInit
    SetRegView 64
    SetShellVarContext all
FunctionEnd

Section "Uninstall"
    Delete "$SMPROGRAMS\${APP_DISPLAY_NAME}.lnk"
    Delete "$DESKTOP\${APP_DISPLAY_NAME}.lnk"

    Delete "$INSTDIR\${APP_EXE_NAME}"
    Delete "$INSTDIR\Uninstall.exe"
    RMDir  "$INSTDIR"               ; only removed if empty

    DeleteRegKey HKLM "${UNINSTALL_KEY}"
    DeleteRegKey HKLM "${SETTINGS_KEY}"
SectionEnd

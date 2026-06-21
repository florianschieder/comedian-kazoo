!include "MUI2.nsh"

Name "Comedian Kazoo"
OutFile "setup-comedian-kazoo.exe"
Unicode True

InstallDir "$PROGRAMFILES64\Comedian Kazoo"

RequestExecutionLevel admin

!define MUI_ABORTWARNING

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

!insertmacro MUI_LANGUAGE "English"

!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_BITMAP "${NSISDIR}\Contrib\Graphics\Header\nsis3-metro.bmp"

Section "Install"

    ; Create installation directory
    SetOutPath "$INSTDIR"

    ; Install main executable
    File "comedian-kazoo.exe"

    ; Install assets directory recursively
    SetOutPath "$INSTDIR\assets"
    File /r "assets\*.wav"

    ; Add user autorun entry
    WriteRegStr HKCU \
        "Software\Microsoft\Windows\CurrentVersion\Run" \
        "Comedian Kazoo" \
        '"$INSTDIR\comedian-kazoo.exe"'

    ; Create uninstaller
    WriteUninstaller "$INSTDIR\uninstall-comedian-kazoo.exe"

SectionEnd

Section "Uninstall"

    ; Remove autorun entry
    DeleteRegValue HKCU \
        "Software\Microsoft\Windows\CurrentVersion\Run" \
        "Comedian Kazoo"

    ; Remove installed files
    Delete "$INSTDIR\comedian-kazoo.exe"
    Delete "$INSTDIR\uninstall-comedian-kazoo.exe"

    ; Remove assets directory recursively
    RMDir /r "$INSTDIR\assets"

    ; Remove installation directory
    RMDir "$INSTDIR"

SectionEnd

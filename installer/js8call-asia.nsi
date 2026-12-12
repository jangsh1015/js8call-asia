; JS8Call Asia - Windows installer (NSIS / MUI2)
; UI languages: English, Korean, Japanese, Simplified Chinese
; GPLv3 - see COPYING in the installed folder.

Unicode true

!ifndef STAGE
  !error "STAGE must be defined (path to the staged application folder)"
!endif
!ifndef OUTFILE
  !define OUTFILE "JS8Call-Asia-Setup.exe"
!endif

!define APP_NAME "JS8Call Asia"
!define APP_VERSION "1.0.5"
!define APP_BASE "2.3.2"
!define APP_PUBLISHER "Seokhoon Jang (DS2YTO)"
!define APP_URL "https://github.com/jangsh1015/js8call-asia"
!define APP_EXE "js8call.exe"
!define UNINST_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\JS8CallAsia"

SetCompressor /SOLID lzma
Name "${APP_NAME} ${APP_VERSION}"
OutFile "${OUTFILE}"
InstallDir "$PROGRAMFILES64\JS8Call Asia"
InstallDirRegKey HKLM "${UNINST_KEY}" "InstallLocation"
RequestExecutionLevel admin
BrandingText "${APP_NAME} ${APP_VERSION}"

VIProductVersion "1.0.5.0"
VIAddVersionKey /LANG=0 "ProductName" "${APP_NAME}"
VIAddVersionKey /LANG=0 "FileDescription" "${APP_NAME} ${APP_VERSION} (JS8Call ${APP_BASE})"
VIAddVersionKey /LANG=0 "FileVersion" "${APP_VERSION}"
VIAddVersionKey /LANG=0 "ProductVersion" "${APP_VERSION}"
VIAddVersionKey /LANG=0 "LegalCopyright" "GPLv3 - JS8Call by Jordan Sherer KN4CRD, JS8Call Asia build"

!include "MUI2.nsh"
!include "FileFunc.nsh"

!define MUI_ABORTWARNING

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "${STAGE}\COPYING"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\${APP_EXE}"
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Korean"
!insertmacro MUI_LANGUAGE "Japanese"
!insertmacro MUI_LANGUAGE "SimpChinese"

; Shown before the interface so the setup itself speaks the user's language.
Function .onInit
  !insertmacro MUI_LANGDLL_DISPLAY
FunctionEnd

Function .onGUIEnd
FunctionEnd

Section "Install"
  SetOutPath "$INSTDIR"
  File /r "${STAGE}\*.*"

  WriteUninstaller "$INSTDIR\Uninstall.exe"

  CreateDirectory "$SMPROGRAMS\JS8Call Asia"
  CreateShortcut "$SMPROGRAMS\JS8Call Asia\JS8Call Asia.lnk" "$INSTDIR\${APP_EXE}" "" "$INSTDIR\${APP_EXE}" 0
  CreateShortcut "$SMPROGRAMS\JS8Call Asia\Setup guide (한국어).lnk" "$INSTDIR\doc\setup_ko.html"
  CreateShortcut "$SMPROGRAMS\JS8Call Asia\Setup guide (日本語).lnk" "$INSTDIR\doc\setup_ja.html"
  CreateShortcut "$SMPROGRAMS\JS8Call Asia\Setup guide (中文).lnk" "$INSTDIR\doc\setup_zh.html"
  CreateShortcut "$SMPROGRAMS\JS8Call Asia\Setup guide (English).lnk" "$INSTDIR\doc\setup_en.html"
  CreateShortcut "$SMPROGRAMS\JS8Call Asia\Uninstall.lnk" "$INSTDIR\Uninstall.exe"

  WriteRegStr HKLM "${UNINST_KEY}" "DisplayName" "${APP_NAME}"
  WriteRegStr HKLM "${UNINST_KEY}" "DisplayVersion" "${APP_VERSION}"
  WriteRegStr HKLM "${UNINST_KEY}" "Publisher" "${APP_PUBLISHER}"
  WriteRegStr HKLM "${UNINST_KEY}" "URLInfoAbout" "${APP_URL}"
  WriteRegStr HKLM "${UNINST_KEY}" "DisplayIcon" "$INSTDIR\${APP_EXE}"
  WriteRegStr HKLM "${UNINST_KEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKLM "${UNINST_KEY}" "UninstallString" '"$INSTDIR\Uninstall.exe"'
  WriteRegDWORD HKLM "${UNINST_KEY}" "NoModify" 1
  WriteRegDWORD HKLM "${UNINST_KEY}" "NoRepair" 1

  ${GetSize} "$INSTDIR" "/S=0K" $0 $1 $2
  IntFmt $0 "0x%08X" $0
  WriteRegDWORD HKLM "${UNINST_KEY}" "EstimatedSize" "$0"
SectionEnd

Section "Uninstall"
  Delete "$INSTDIR\Uninstall.exe"
  RMDir /r "$INSTDIR"
  Delete "$SMPROGRAMS\JS8Call Asia\*.*"
  RMDir "$SMPROGRAMS\JS8Call Asia"
  DeleteRegKey HKLM "${UNINST_KEY}"
SectionEnd

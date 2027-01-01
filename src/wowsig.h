/* written by tools/dev/mkwow.py from the MinGW-w64 headers: how 32-bit programs call Windows functions (wow.c). Do not edit. */
static const u8 wow_pool[]={
  0,1,1,7,1,0,2,4,2,1,2,2,0,1,9,3,3,3,3,1,1,2,2,2,0,1,1,2,0,1,2,2,2,0,1,4,2,2,2,2,0,1,4,2,2,1,2,0,0,1,2,0,1,3,7,39,2,6,0,0,
  1,7,43,0,0,3,2,2,1,0,0,3,1,1,7,5,0,0,2,2,1,0,1,4,2,1,2,2,0,1,1,1,0,0,4,2,1,2,1,0,0,3,2,1,1,0,0,4,1,1,7,5,1,1,1,1,7,77,1,0,
  1,2,1,0,0,1,0,5,2,2,2,1,2,1,1,0,0,0,3,2,1,2,1,1,2,2,2,1,1,3,2,2,2,1,0,1,1,0,0,1,7,0,0,1,4,2,1,1,2,0,1,5,2,1,1,1,2,0,2,2,
  1,9,0,0,1,6,2,1,2,1,2,2,0,1,3,2,1,1,0,1,4,2,1,1,1,0,1,5,2,1,1,1,1,0,1,11,2,1,1,1,1,1,1,1,1,1,6,0,1,11,2,1,1,1,1,2,1,1,1,1,
  1,0,1,9,2,1,1,1,1,1,1,1,1,0,1,0,0,2,2,2,2,0,1,2,2,1,0,1,4,2,2,1,1,0,1,2,1,1,0,2,2,2,7,2,0,1,9,2,1,1,1,1,2,1,1,1,0,2,1,2,
  0,0,2,7,3,2,0,0,2,7,4,2,0,2,5,9,1,2,1,2,2,0,1,2,2,7,5,0,1,3,2,2,2,0,2,2,2,3,0,1,1,7,6,0,1,1,7,7,0,1,5,2,2,1,2,6,0,1,6,2,
  2,1,7,8,1,7,9,0,0,0,0,1,5,2,1,2,2,6,0,1,1,6,0,1,9,2,1,7,10,2,1,1,2,1,2,0,1,8,2,1,1,2,1,1,2,1,0,1,4,2,2,2,1,0,6,2,2,2,0,1,
  6,1,1,2,1,2,1,0,1,9,2,1,2,1,2,1,2,2,2,0,1,5,2,1,2,1,1,0,1,2,1,2,0,1,2,2,6,0,1,4,2,1,6,2,0,1,3,2,2,1,0,1,6,2,2,9,2,2,2,1,
  0,2,5,2,1,1,1,1,0,1,3,1,2,2,0,2,2,2,1,0,2,5,1,1,1,1,2,0,2,1,8,11,0,2,1,8,12,0,2,3,2,1,1,0,2,4,2,2,2,2,0,2,6,2,2,1,6,2,1,0,
  2,6,2,2,1,2,2,1,0,2,6,2,2,2,1,1,7,13,0,2,5,2,2,2,9,1,2,0,1,2,2,7,13,0,2,4,1,1,1,1,0,2,4,7,13,1,1,2,0,2,4,7,13,2,1,1,0,2,7,2,
  1,1,7,13,1,1,2,0,2,6,2,7,13,1,1,1,2,0,2,14,1,1,1,1,1,1,1,1,1,1,1,1,1,2,0,2,2,1,1,0,2,7,2,1,1,1,1,2,2,0,2,4,2,1,1,1,0,2,7,2,
  1,1,1,1,1,1,0,2,1,7,14,0,2,4,2,2,2,1,0,2,2,7,13,2,0,2,0,0,2,3,7,13,1,2,0,2,8,2,1,1,1,1,1,1,7,13,0,2,3,1,1,1,0,1,4,6,6,7,13,1,
  0,1,10,2,2,7,13,7,13,1,1,2,2,7,15,7,16,0,1,11,2,2,2,7,13,7,13,1,1,2,2,7,17,7,16,0,1,10,2,2,7,13,7,13,1,1,2,2,7,17,7,16,0,2,7,2,7,13,2,9,
  3,2,1,2,0,2,8,2,7,13,2,9,3,2,1,2,2,0,1,9,2,1,1,7,18,1,2,1,7,18,6,0,2,6,1,1,1,1,1,1,0,2,6,7,13,1,1,2,1,1,0,2,1,1,0,2,6,7,13,2,
  9,3,2,1,2,0,1,4,1,2,2,2,0,2,12,1,2,2,1,1,1,1,1,2,2,2,2,0,2,4,2,1,1,7,13,0,1,5,6,2,2,1,1,0,1,5,2,1,1,2,2,0,1,3,2,1,2,0,1,7,
  2,1,1,2,2,2,2,0,0,1,7,19,0,1,8,2,1,2,1,2,1,2,7,5,0,2,1,8,20,0,1,9,2,1,1,2,1,1,1,2,1,0,1,5,2,2,1,2,1,0,1,6,2,2,1,2,1,2,0,1,
  7,2,2,2,6,1,1,1,0,1,3,2,1,6,0,1,6,2,1,7,13,1,1,6,0,1,2,2,8,2,0,1,3,2,9,4,2,0,1,4,2,1,2,1,0,1,4,2,2,9,5,2,0,1,4,2,2,9,6,2,
  0,1,5,2,2,9,6,2,1,0,1,2,9,3,1,0,1,3,9,4,1,2,0,0,1,1,0,2,5,1,1,8,12,1,2,0,1,8,2,1,1,1,2,2,1,2,0,2,3,2,2,2,0,2,3,2,2,1,0,1,
  5,2,1,6,6,1,0,2,6,2,1,2,1,2,1,0,1,1,7,21,0,1,1,9,7,0,1,7,1,2,1,1,2,1,6,0,1,5,2,2,2,1,1,0,0,1,7,22,0,1,5,1,1,2,7,23,2,0,1,4,
  2,2,8,22,6,0,1,6,2,2,1,1,7,24,1,0,1,3,2,2,7,25,0,1,3,2,2,7,26,0,1,3,2,2,7,27,0,1,3,2,2,7,28,0,1,3,1,2,1,1,2,0,0,0,2,6,6,0,1,7,
  2,2,1,1,2,2,1,0,1,6,1,1,2,2,2,1,0,1,5,2,2,2,2,2,0,1,3,2,7,3,2,0,1,4,2,1,2,6,0,1,2,2,7,14,0,1,2,1,6,0,1,5,2,1,2,1,2,0,1,4,
  1,1,2,1,0,1,3,1,7,29,2,0,1,4,2,1,1,7,30,0,1,4,2,1,1,7,31,0,1,4,7,20,2,1,1,0,1,3,1,2,6,0,1,7,2,2,2,2,2,2,1,0,1,8,2,1,1,6,6,6,
  6,6,0,0,1,7,32,0,1,1,7,33,0,1,1,7,34,0,1,3,2,1,7,35,0,1,4,2,7,5,2,1,0,1,5,2,7,5,2,1,1,0,1,6,2,2,2,2,1,2,0,1,3,2,6,6,0,1,4,2,
  6,6,2,0,1,5,1,1,1,1,2,0,1,5,2,2,2,2,1,0,1,5,2,2,6,6,1,0,1,6,2,7,36,1,2,1,1,0,1,4,2,2,6,2,0,1,3,2,6,2,0,0,1,7,15,0,0,1,7,17,
  0,1,5,1,1,2,1,2,0,1,4,1,2,1,2,0,1,7,2,2,1,1,2,2,2,0,3,0,0,1,8,2,2,1,2,2,2,2,1,0,2,2,1,2,0,0,1,7,37,0,1,6,2,2,1,2,1,1,0,2,
  3,2,1,2,0,2,3,1,2,2,0,1,5,2,1,2,2,2,0,1,8,2,1,2,1,7,38,2,1,1,0,2,5,1,1,1,1,1,0,2,4,1,2,2,2,0,1,4,7,39,1,2,6,0,1,3,7,39,1,2,
  0,1,4,7,39,9,8,2,6,0,0,1,7,39,0,0,1,7,40,0,1,2,7,19,1,0,1,3,7,19,1,1,0,1,4,2,1,1,6,0,1,4,2,1,1,8,30,0,1,4,2,1,1,8,31,0,3,3,2,3,
  3,0,2,2,2,7,41,0,2,4,2,7,41,7,41,1,0,2,5,2,1,2,2,1,0,2,6,2,2,2,1,1,2,0,1,2,2,7,20,0,1,4,2,6,1,2,0,1,3,2,7,42,1,0,1,4,1,2,1,1,
  0,2,6,2,2,1,1,1,1,0,1,6,2,1,1,1,1,7,5,0,2,5,2,1,1,1,2,0,2,6,2,1,1,1,2,2,0,1,3,1,1,2,0,1,1,8,44,0,2,2,3,1,0,1,5,2,2,9,2,2,
  1,0,1,6,2,1,1,1,1,1,0,1,5,1,15,1,1,1,0,1,3,1,1,1,0,1,5,1,9,10,2,1,6,0,1,6,2,7,45,1,2,2,2,0,1,5,2,7,46,2,1,1,0,2,3,1,1,2,0,1,
  5,7,20,2,1,1,1,0,1,6,2,2,1,2,2,2,0,1,4,2,1,2,7,5,0,1,4,1,1,2,2,0,1,4,2,2,7,47,1,0,1,8,2,1,1,1,6,2,1,1,0,1,2,2,7,48,0,1,2,2,
  7,49,0,1,2,2,3,0,1,6,1,2,2,2,2,2,0,1,3,9,7,2,2,0,0,4,1,1,1,15,0,0,3,7,50,2,1,0,1,5,2,2,1,2,2,0,1,5,2,2,1,2,7,5,0,1,5,2,2,1,
  7,5,9,11,0,1,3,2,2,6,0,1,9,2,2,1,2,1,1,7,13,6,2,0,1,8,2,1,2,2,2,2,2,2,0,1,7,2,2,2,1,2,2,2,0,1,5,2,1,1,2,1,0,1,5,2,2,1,1,6,
  0,1,12,2,2,2,2,2,2,2,2,2,2,2,2,0,1,6,2,2,2,2,2,2,0,1,6,2,2,2,1,2,1,0,1,6,2,2,1,1,2,1,0,1,1,8,25,0,1,1,8,26,0,1,1,8,27,0,1,1,
  8,28,0,1,6,6,2,9,12,2,1,1,0,1,6,2,2,2,1,2,2,0,1,7,2,1,1,1,1,1,1,0,0,1,7,51,0,0,3,2,2,2,0,0,2,7,51,2,0,2,2,2,6,0,0,2,1,2,0,2,
  2,1,7,52,0,2,1,7,53,0,2,1,7,54,0,0,4,1,1,2,2,0,1,3,2,2,8,13,0,1,4,2,2,2,6,0,1,1,7,55,0,1,1,7,56,0,2,5,2,1,7,57,1,1,0,2,5,2,1,7,
  58,1,1,0,1,5,2,1,2,1,6,0,1,3,1,1,7,59,0,1,5,2,2,2,1,2,0,1,6,2,2,2,1,2,6,0,2,5,2,1,1,2,2,0,2,7,2,1,2,2,1,1,6,0,1,2,9,14,1,0,
  1,12,2,1,1,1,1,1,1,1,1,2,2,1,0,1,4,1,7,60,2,6,0,1,4,1,7,61,2,6,0,1,4,2,3,2,1,0,1,2,2,8,62,0,2,4,2,2,1,9,15,0,2,1,9,0,0,1,6,2,
  2,1,9,16,2,1,0,1,7,2,2,1,9,16,2,7,63,1,0,1,7,2,2,1,1,1,1,1,0,1,3,2,1,7,64,0,1,5,2,7,64,2,1,7,65,0,2,6,2,2,2,2,2,1,0,1,1,7,66,0,
  1,1,7,67,0,1,2,1,7,68,0,1,2,8,69,2,0,1,2,1,7,70,0,1,3,7,40,7,19,1,0,1,4,7,40,7,0,1,1,0,1,13,2,1,1,1,1,1,1,1,1,2,2,1,1,0,1,2,6,2,
  0,1,5,1,1,2,1,1,0,1,6,1,1,2,2,1,2,0,1,6,1,1,2,2,1,1,0,1,7,1,1,2,2,1,1,2,0,1,1,7,71,0,1,7,2,1,1,1,1,2,2,0,1,6,2,1,1,1,2,2,
  0,1,3,2,2,7,20,0,1,1,8,20,0,1,1,7,0,0,1,1,7,19,0,1,5,2,1,1,1,7,5,0,1,7,2,1,2,2,2,2,6,0,1,1,7,72,0,0,1,7,72,0,3,3,3,1,1,0,1,3,
  2,1,3,0,2,4,2,2,1,1,0,2,7,2,2,2,1,1,7,73,1,0,2,5,2,2,2,1,1,0,2,3,2,7,74,2,0,2,4,2,2,7,74,2,0,1,9,2,1,2,1,2,1,2,7,5,9,17,0,2,
  6,1,1,1,2,1,1,0,1,2,1,7,75,0,1,4,1,15,1,1,0,1,8,1,1,2,1,2,1,2,2,0,2,1,3,0,1,2,2,7,76,1,14,1,1,1,14,0,1,1,1,1,1,6,0,1,0,1,9,18,
  1,1,5,3,14,2,7,78,2,1,1,7,3,2,2,2,2,7,78,2,1,1,6,3,2,2,2,7,78,2,1,3,1,3,1,1,2,2,1,1,2,2,2,2,1,2,3,2,2,2,1,0,3,2,2,1,1,3,1,2,
  1,2,3,9,19,1,2,0,2,6,2,1,9,3,2,1,2,1,1,1,2,1,5,1,5,1,1,2,1,1,1,1,2,1,3,1,1,3,2,1,1,1,5,2,5,5,1,4,2,4,4,1,2,2,1,2,1,1,1,9,
  20,1,2,1,2,1,1,1,5,1,5,2,1,1,1,5,2,3,3,1,1,3,6,6,2,1,1,1,7,79,1,1,1,4,1,14,2,1,2,1,1,1,14,1,3,1,1,1,1,2,1,14,1,2,4,2,2,2,14,1,
  0,1,7,78,1,1,3,14,1,1,1,1,3,14,3,1,1,14,3,2,2,1,1,1,2,1,2,1,3,1,14,1,2,1,1,1,1,1,6,1,1,4,6,2,2,1,1,2,2,2,1,1,2,3,1,2,1,1,2,3,
  3,2,1,1,1,4,3,2,2,1,1,0,2,6,6,1,1,2,6,6,1,1,3,1,1,7,78,1,1,4,1,2,2,1,1,0,1,14,1,1,3,1,1,1,1,3,3,1,3,1,1,1,6,6,2,2,2,2,7,78,
  1,2,1,9,22,1,1,3,1,2,1,1,1,2,7,79,9,22,0,0,1,9,23,1,5,2,5,1,1,2,1,9,21,1,1,4,2,2,2,10,1,1,4,2,2,2,11,1,1,4,2,1,1,1,1,1,5,2,2,1,
  1,1,1,1,3,2,2,7,78,1,5,3,2,6,7,78,1,3,3,2,6,1,1,1,2,1,7,78,1,1,4,2,2,2,2,1,1,3,2,2,1,1,2,3,2,1,2,1,2,4,2,2,2,7,78,1,14,2,2,2,
  1,1,3,6,2,2,1,14,3,2,2,14,1,1,4,6,2,2,14,1,1,4,6,2,2,2,1,5,1,2,1,4,1,4,1,2,5,2,2,2,2,9,24,1,3,2,1,1,1,1,2,14,2,1,2,3,2,1,14,1,
  5,3,5,5,5,1,4,3,4,4,4,1,1,3,14,2,10,1,1,2,2,14,0,0,1,7,80,1,5,2,5,2,1,4,2,4,2,1,1,3,14,2,11,0,1,4,2,2,8,80,6,1,4,2,4,1,1,3,1,5,
  1,3,1,4,1,2,4,2,2,2,2,1,2,4,2,6,2,2,1,1,5,6,2,2,2,2,1,1,2,2,10,1,0,4,2,2,2,9,24,1,0,5,2,2,2,9,25,2,0,1,6,2,2,1,1,2,2,0,1,5,
  1,7,76,7,76,7,76,2,1,0,2,14,2,1,1,4,14,2,1,2,1,2,2,1,9,26,1,1,3,2,2,10,1,5,2,2,6,1,4,2,2,6,1,2,3,2,2,6,1,1,3,2,6,1,1,1,3,2,2,11,
  1,1,3,14,2,2,0,1,6,6,1,2,2,2,1,0,1,3,2,7,83,1,1,1,2,2,11,
};
static const struct { const char *name; u16 sig; } wow_sigs[]={      /* sorted */
  {"AcquireSRWLockExclusive",157},{"AcquireSRWLockShared",157},{"AddAccessAllowedAce",162},{"AddAccessAllowedAceEx",169},{"AddAccessDeniedAce",162},
  {"AddAccessDeniedAceEx",169},{"AddMandatoryAce",169},{"AddVectoredContinueHandler",177},{"AddVectoredExceptionHandler",177},{"AdjustTokenPrivileges",183},
  {"AdjustWindowRect",192},{"AdjustWindowRectEx",198},{"AdjustWindowRectExForDpi",205},{"AllocateAndInitializeSid",213},{"AlphaBlend",227},{"AppendMenuA",81},
  {"AppendMenuW",81},{"Arc",241},{"AreDpiAwarenessContextsEqual",28},{"AreFileApisANSI",253},{"AssignProcessToJobObject",28},{"AttachConsole",88},
  {"AvRevertMmThreadCharacteristics",24},{"AvSetMmThreadCharacteristicsA",256},{"AvSetMmThreadCharacteristicsW",256},{"AvSetMmThreadPriority",261},
  {"BCryptGenRandom",266},{"Beep",273},{"BeginPaint",278},{"BitBlt",284},{"BrandingFormatString",296},{"BuildTrusteeWithNameW",300},{"BuildTrusteeWithSidA",306},
  {"BuildTrusteeWithSidW",300},{"CLSIDFromString",28},{"CallWindowProcA",312},{"CallWindowProcW",312},{"CancelIo",24},{"CancelIoEx",321},
  {"CancelMibChangeNotify2",24},{"CancelSynchronousIo",24},{"CancelWaitableTimer",24},{"ChangeWindowMessageFilterEx",162},{"CharLowerA",296},{"CharLowerW",296},
  {"CharNextA",296},{"CharNextW",296},{"CharPrevA",256},{"CharPrevW",256},{"CharUpperA",296},{"CharUpperBuffW",261},{"CharUpperW",296},{"CheckDlgButton",192},
  {"CheckMenuItem",192},{"CheckMenuRadioItem",205},{"CheckRadioButton",198},{"CheckTokenMembership",327},{"ChildWindowFromPoint",333},{"ChooseColorA",338},
  {"ChooseFontA",343},{"Chord",241},{"ClearCommBreak",24},{"ClientToScreen",28},{"CloseClipboard",253},{"CloseDesktop",24},{"CloseHandle",24},
  {"CloseWindowStation",24},{"CoCreateGuid",24},{"CoCreateInstance",348},{"CoCreateInstanceEx",356},{"CoDecrementMTAUsage",24},{"CoFreeUnusedLibraries",367},
  {"CoGetApartmentType",28},{"CoGetClassObject",370},{"CoIncrementMTAUsage",378},{"CoInitialize",24},{"CoInitializeEx",261},{"CoInitializeSecurity",382},
  {"CoSetProxyBlanket",395},{"CoTaskMemAlloc",296},{"CoTaskMemFree",47},{"CoTaskMemRealloc",256},{"CoUninitialize",367},{"CombineRgn",406},
  {"CommandLineToArgvW",413},{"CompareFileTime",28},{"CompareStringA",418},{"CompareStringEx",427},{"CompareStringOrdinal",439},{"CompareStringW",418},
  {"ConnectNamedPipe",321},{"ConvertInterfaceIndexToLuid",447},{"ConvertInterfaceLuidToGuid",28},{"ConvertSidToStringSidA",452},{"ConvertSidToStringSidW",452},
  {"ConvertStringSecurityDescriptorToSecurityDescriptorA",457},{"ConvertStringSecurityDescriptorToSecurityDescriptorW",457},{"ConvertStringSidToSidA",452},
  {"ConvertStringSidToSidW",452},{"CopyAcceleratorTableA",464},{"CopyAcceleratorTableW",464},{"CopyFileA",464},{"CopyFileExA",470},{"CopyFileExW",470},
  {"CopyFileW",464},{"CopyIcon",296},{"CopyImage",480},{"CopyRect",28},{"CopySid",488},{"CreateAcceleratorTableA",494},{"CreateAcceleratorTableW",494},
  {"CreateBitmap",499},{"CreateBitmapIndirect",507},{"CreateBrushIndirect",512},{"CreateCaret",266},{"CreateCompatibleBitmap",517},{"CreateCompatibleDC",296},
  {"CreateDCA",523},{"CreateDCW",523},{"CreateDIBSection",530},{"CreateDIBitmap",539},{"CreateDesktopW",548},{"CreateDialogIndirectParamA",558},
  {"CreateDialogIndirectParamW",558},{"CreateDialogParamA",558},{"CreateDialogParamW",558},{"CreateDirectoryA",567},{"CreateDirectoryW",567},
  {"CreateEllipticRgn",573},{"CreateEllipticRgnIndirect",296},{"CreateEventA",580},{"CreateEventExA",588},{"CreateEventExW",588},{"CreateEventW",580},
  {"CreateFileA",596},{"CreateFileMappingA",607},{"CreateFileMappingW",607},{"CreateFileW",596},{"CreateFontA",617},{"CreateFontIndirectA",296},
  {"CreateFontIndirectW",296},{"CreateFontW",617},{"CreateHatchBrush",634},{"CreateICA",523},{"CreateICW",523},{"CreateIcon",639},{"CreateIconFromResource",649},
  {"CreateIconFromResourceEx",656},{"CreateIconIndirect",666},{"CreateIoCompletionPort",671},{"CreateJobObjectA",678},{"CreateJobObjectW",678},{"CreateMenu",684},
  {"CreateMutexA",687},{"CreateMutexExA",588},{"CreateMutexExW",588},{"CreateMutexW",687},{"CreateNamedPipeA",694},{"CreateNamedPipeW",694},{"CreatePalette",296},
  {"CreatePatternBrush",296},{"CreatePen",706},{"CreatePenIndirect",296},{"CreatePipe",712},{"CreatePolygonRgn",517},{"CreatePopupMenu",684},
  {"CreateProcessA",720},{"CreateProcessAsUserW",737},{"CreateProcessW",755},{"CreateRectRgn",573},{"CreateRectRgnIndirect",296},{"CreateRemoteThread",772},
  {"CreateRemoteThreadEx",784},{"CreateRestrictedToken",797},{"CreateRoundRectRgn",811},{"CreateSemaphoreA",580},{"CreateSemaphoreExW",820},
  {"CreateSemaphoreW",580},{"CreateSolidBrush",830},{"CreateSymbolicLinkW",464},{"CreateThread",834},{"CreateToolhelp32Snapshot",634},
  {"CreateWaitableTimerA",687},{"CreateWaitableTimerExA",588},{"CreateWaitableTimerExW",588},{"CreateWaitableTimerW",687},{"CreateWellKnownSid",845},
  {"CreateWindowExA",852},{"CreateWindowExW",852},{"CreateWindowStationW",867},{"CryptAcquireContextA",875},{"CryptAcquireContextW",875},
  {"CryptBinaryToStringA",883},{"CryptBinaryToStringW",883},{"CryptGenRandom",891},{"CryptReleaseContext",261},{"CryptStringToBinaryA",897},
  {"CryptStringToBinaryW",897},{"DebugBreak",367},{"DecodePointer",296},{"DefDlgProcA",5},{"DefDlgProcW",5},{"DefWindowProcA",5},{"DefWindowProcW",5},
  {"DeleteCriticalSection",907},{"DeleteDC",24},{"DeleteFileA",24},{"DeleteFileW",24},{"DeleteMenu",192},{"DeleteObject",24},{"DeleteProcThreadAttributeList",47},
  {"DestroyAcceleratorTable",24},{"DestroyCaret",253},{"DestroyIcon",24},{"DestroyMenu",24},{"DestroyWindow",24},{"DeviceIoControl",912},
  {"DialogBoxIndirectParamA",558},{"DialogBoxIndirectParamW",558},{"DialogBoxParamA",558},{"DialogBoxParamW",558},{"DisableThreadLibraryCalls",24},
  {"DiscardVirtualMemory",28},{"DisconnectNamedPipe",24},{"DispatchMessageA",924},{"DispatchMessageW",924},{"DisplayConfigGetDeviceInfo",24},{"DrawEdge",266},
  {"DrawFocusRect",28},{"DrawIcon",162},{"DrawIconEx",929},{"DrawMenuBar",24},{"DrawTextA",941},{"DrawTextExA",949},{"DrawTextExW",949},{"DrawTextW",941},
  {"DuplicateHandle",958},{"DuplicateIcon",256},{"DuplicateToken",968},{"DuplicateTokenEx",974},{"Ellipse",205},{"EmptyClipboard",253},{"EnableMenuItem",192},
  {"EnableWindow",261},{"EncodePointer",296},{"EndDialog",28},{"EndPaint",984},{"EnterCriticalSection",907},{"EnumChildWindows",990},{"EnumDisplayDevicesA",997},
  {"EnumDisplayDevicesW",997},{"EnumDisplayMonitors",1004},{"EnumDisplaySettingsA",891},{"EnumDisplaySettingsExW",997},{"EnumDisplaySettingsW",891},
  {"EnumDynamicTimeZoneInformation",447},{"EnumFontFamiliesA",1012},{"EnumFontFamiliesExA",1020},{"EnumFontFamiliesExW",1020},{"EnumFontFamiliesW",1012},
  {"EnumProcesses",891},{"EnumSystemLocalesW",1029},{"EnumUILanguagesW",1035},{"EqualPrefixSid",28},{"EqualRect",28},{"EqualRgn",28},{"EqualSid",28},
  {"ExcludeClipRect",205},{"ExitProcess",1042},{"ExitThread",1042},{"ExitWindowsEx",273},{"ExpandEnvironmentStringsA",464},{"ExpandEnvironmentStringsW",464},
  {"ExtCreatePen",1046},{"ExtSelectClipRgn",464},{"ExtTextOutA",1055},{"ExtTextOutW",1055},{"ExtractAssociatedIconA",1066},{"ExtractAssociatedIconW",1066},
  {"ExtractIconA",1072},{"ExtractIconExA",1078},{"ExtractIconExW",1078},{"ExtractIconW",1072},{"FileTimeToSystemTime",28},{"FillConsoleOutputAttribute",169},
  {"FillConsoleOutputCharacterA",169},{"FillRect",327},{"FillRgn",327},{"FindClose",24},{"FindFirstFileA",256},{"FindFirstFileExW",1086},{"FindFirstFileW",256},
  {"FindNextFileA",28},{"FindNextFileW",28},{"FindResourceA",1066},{"FindResourceExA",671},{"FindResourceExW",671},{"FindResourceW",1066},{"FindWindowA",256},
  {"FindWindowExA",523},{"FindWindowExW",523},{"FlashWindow",261},{"FlashWindowEx",1095},{"FlsAlloc",1100},{"FlsFree",88},{"FlsGetValue",830},{"FlsSetValue",447},
  {"FlushConsoleInputBuffer",24},{"FlushFileBuffers",24},{"FlushInstructionCache",327},{"FlushViewOfFile",28},{"FormatMessageA",1105},{"FormatMessageW",1105},
  {"FrameRect",327},{"FrameRgn",1115},{"FreeAddrInfoW",1123},{"FreeConsole",253},{"FreeEnvironmentStringsA",24},{"FreeEnvironmentStringsW",24},{"FreeLibrary",24},
  {"FreeLibraryAndExitThread",76},{"FreeMibTable",47},{"FreeSid",296},{"GdiFlush",253},{"GetACP",253},{"GetAce",968},{"GetAclInformation",266},
  {"GetActiveWindow",684},{"GetAdaptersAddresses",1128},{"GetAddrInfoW",1137},{"GetAncestor",494},{"GetAsyncKeyState",88},
  {"GetAwarenessFromDpiAwarenessContext",24},{"GetBestInterface",447},{"GetBestInterfaceEx",28},{"GetBinaryTypeW",28},{"GetBitmapBits",891},{"GetBkColor",24},
  {"GetBkMode",24},{"GetCPInfo",447},{"GetCapture",684},{"GetCaretBlinkTime",253},{"GetCharABCWidthsFloatA",162},{"GetCharWidth32A",162},{"GetCharWidth32W",162},
  {"GetCharWidthA",162},{"GetCharWidthW",162},{"GetCharacterPlacementW",1145},{"GetClassInfoA",1155},{"GetClassInfoExA",1162},{"GetClassInfoExW",1169},
  {"GetClassInfoW",1176},{"GetClassLongA",261},{"GetClassLongW",261},{"GetClientRect",28},{"GetClipBox",28},{"GetClipRgn",28},{"GetClipboardData",830},
  {"GetClipboardFormatNameA",1183},{"GetClipboardFormatNameW",1183},{"GetClipboardOwner",684},{"GetCommState",28},{"GetCommandLineA",684},{"GetCommandLineW",684},
  {"GetComputerNameA",28},{"GetComputerNameExW",488},{"GetComputerNameW",28},{"GetConsoleCP",253},{"GetConsoleCursorInfo",28},{"GetConsoleMode",28},
  {"GetConsoleOutputCP",253},{"GetConsoleScreenBufferInfo",28},{"GetConsoleWindow",684},{"GetCurrentDirectoryA",447},{"GetCurrentDirectoryW",447},
  {"GetCurrentObject",494},{"GetCurrentProcess",684},{"GetCurrentProcessExplicitAppUserModelID",378},{"GetCurrentProcessId",253},{"GetCurrentProcessToken",1189},
  {"GetCurrentProcessorNumber",253},{"GetCurrentThread",684},{"GetCurrentThreadId",253},{"GetCurrentThreadStackLimits",1192},{"GetCursorPos",24},{"GetDC",296},
  {"GetDIBits",1197},{"GetDateFormatW",1207},{"GetDesktopWindow",684},{"GetDeviceCaps",261},{"GetDialogBaseUnits",253},{"GetDiskFreeSpaceA",1216},
  {"GetDiskFreeSpaceExA",33},{"GetDiskFreeSpaceExW",33},{"GetDiskFreeSpaceW",1216},{"GetDisplayConfigBufferSizes",488},{"GetDlgCtrlID",24},{"GetDlgItem",494},
  {"GetDlgItemInt",997},{"GetDlgItemTextA",997},{"GetDlgItemTextW",997},{"GetDoubleClickTime",253},{"GetDpiForMonitor",81},{"GetDpiForSystem",253},
  {"GetDpiForWindow",24},{"GetDriveTypeA",24},{"GetDriveTypeW",24},{"GetDynamicTimeZoneInformation",24},{"GetEffectiveRightsFromAclW",1224},
  {"GetEnvironmentStrings",684},{"GetEnvironmentStringsA",684},{"GetEnvironmentStringsW",684},{"GetEnvironmentVariableA",464},{"GetEnvironmentVariableW",464},
  {"GetExitCodeProcess",28},{"GetExitCodeThread",28},{"GetFileAttributesA",24},{"GetFileAttributesExA",891},{"GetFileAttributesExW",891},
  {"GetFileAttributesW",24},{"GetFileInformationByHandle",28},{"GetFileInformationByHandleEx",997},{"GetFileInformationByName",997},{"GetFileSize",28},
  {"GetFileSizeEx",28},{"GetFileTime",33},{"GetFileType",24},{"GetFinalPathNameByHandleA",266},{"GetFinalPathNameByHandleW",266},{"GetFocus",684},
  {"GetForegroundWindow",684},{"GetFullPathNameA",1231},{"GetFullPathNameW",1231},{"GetHandleInformation",28},{"GetIconInfo",1238},{"GetIfEntry2",24},
  {"GetIpForwardTable2",1244},{"GetIpInterfaceTable",1244},{"GetKernelObjectSecurity",1249},{"GetKeyState",88},{"GetKeyboardLayout",830},
  {"GetKeyboardLayoutList",1244},{"GetKeyboardState",24},{"GetLastError",253},{"GetLayout",24},{"GetLengthSid",24},{"GetLocalTime",47},{"GetLocaleInfoA",1257},
  {"GetLocaleInfoEx",997},{"GetLocaleInfoW",1257},{"GetLogicalDriveStringsA",447},{"GetLogicalDriveStringsW",447},{"GetLogicalDrives",253},
  {"GetLogicalProcessorInformationEx",1264},{"GetLongPathNameA",464},{"GetLongPathNameW",464},{"GetMenu",296},{"GetMenuItemCount",24},{"GetMenuItemID",261},
  {"GetMenuItemInfoA",1271},{"GetMenuItemInfoW",1279},{"GetMenuItemRect",40},{"GetMenuState",192},{"GetMenuStringA",439},{"GetMenuStringW",439},
  {"GetMessageA",1287},{"GetMessageExtraInfo",684},{"GetMessagePos",253},{"GetMessageTime",253},{"GetMessageW",1287},{"GetModuleBaseNameA",406},
  {"GetModuleBaseNameW",406},{"GetModuleFileNameA",464},{"GetModuleFileNameExA",406},{"GetModuleFileNameExW",406},{"GetModuleFileNameW",464},
  {"GetModuleHandleA",296},{"GetModuleHandleExA",1295},{"GetModuleHandleExW",1295},{"GetModuleHandleW",296},{"GetMonitorInfoA",28},{"GetMonitorInfoW",28},
  {"GetNamedPipeClientProcessId",28},{"GetNamedPipeHandleStateA",1301},{"GetNamedPipeInfo",1216},{"GetNamedPipeServerProcessId",28},
  {"GetNamedSecurityInfoW",1311},{"GetNativeSystemInfo",1322},{"GetNextDlgGroupItem",1072},{"GetNextDlgTabItem",1072},{"GetNumberOfConsoleInputEvents",28},
  {"GetOEMCP",253},{"GetObjectA",891},{"GetObjectType",24},{"GetObjectW",891},{"GetOpenFileNameA",1327},{"GetOpenFileNameW",1332},{"GetOutlineTextMetricsA",1337},
  {"GetOverlappedResult",1344},{"GetOverlappedResultEx",1352},{"GetParent",296},{"GetPhysicallyInstalledSystemMemory",24},{"GetPixel",192},
  {"GetPriorityClass",24},{"GetPrivateProfileIntA",40},{"GetPrivateProfileIntW",40},{"GetPrivateProfileStringA",1361},{"GetPrivateProfileStringW",1361},
  {"GetProcAddress",256},{"GetProcessAffinityMask",1370},{"GetProcessHeap",684},{"GetProcessId",24},{"GetProcessIdOfThread",24},{"GetProcessMemoryInfo",464},
  {"GetProcessTimes",1216},{"GetProcessWindowStation",684},{"GetProcessWorkingSetSize",1370},{"GetProcessWorkingSetSizeEx",1376},{"GetProductInfo",1383},
  {"GetProfileIntA",464},{"GetProfileStringA",1391},{"GetPropA",256},{"GetPropW",256},{"GetQueueStatus",88},{"GetQueuedCompletionStatus",1399},
  {"GetQueuedCompletionStatusEx",1407},{"GetROP2",24},{"GetRgnBox",28},{"GetSaveFileNameA",1327},{"GetSaveFileNameW",1332},{"GetScrollInfo",891},
  {"GetSecurityDescriptorControl",327},{"GetSecurityDescriptorDacl",1417},{"GetSecurityDescriptorGroup",1424},{"GetSecurityDescriptorLength",24},
  {"GetSecurityDescriptorOwner",1424},{"GetSecurityDescriptorSacl",1417},{"GetSecurityInfo",1311},{"GetShortPathNameW",464},{"GetSidIdentifierAuthority",296},
  {"GetSidLengthRequired",88},{"GetSidSubAuthority",494},{"GetSidSubAuthorityCount",296},{"GetStartupInfoA",1430},{"GetStartupInfoW",1435},{"GetStdHandle",830},
  {"GetStockObject",830},{"GetStretchBltMode",24},{"GetStringTypeA",1440},{"GetStringTypeW",1448},{"GetSubMenu",494},{"GetSysColor",88},{"GetSysColorBrush",830},
  {"GetSystemDefaultLCID",253},{"GetSystemDefaultLangID",253},{"GetSystemDirectoryA",261},{"GetSystemDirectoryW",261},{"GetSystemFirmwareTable",1257},
  {"GetSystemInfo",1322},{"GetSystemMenu",494},{"GetSystemMetrics",88},{"GetSystemMetricsForDpi",273},{"GetSystemPowerStatus",24},{"GetSystemTime",47},
  {"GetSystemTimeAsFileTime",47},{"GetSystemTimePreciseAsFileTime",47},{"GetSystemTimes",327},{"GetTempFileNameA",40},{"GetTempFileNameW",40},
  {"GetTempPathA",447},{"GetTempPathW",447},{"GetTextAlign",24},{"GetTextColor",24},{"GetTextExtentExPointA",1455},{"GetTextExtentPoint32A",40},
  {"GetTextExtentPoint32W",40},{"GetTextExtentPointA",40},{"GetTextExtentPointW",40},{"GetTextFaceA",891},{"GetTextFaceW",891},{"GetTextMetricsA",28},
  {"GetTextMetricsW",28},{"GetThreadDescription",452},{"GetThreadDesktop",830},{"GetThreadDpiAwarenessContext",684},{"GetThreadIOPendingFlag",28},
  {"GetThreadId",24},{"GetThreadLocale",253},{"GetThreadPriority",24},{"GetThreadTimes",1216},{"GetThreadUILanguage",253},{"GetTickCount",253},
  {"GetTickCount64",1465},{"GetTimeFormatW",1207},{"GetTimeZoneInformation",24},{"GetTimeZoneInformationForYear",488},{"GetTokenInformation",1249},
  {"GetUnicastIpAddressTable",1244},{"GetUserDefaultLCID",253},{"GetUserDefaultLangID",253},{"GetUserDefaultLocaleName",261},{"GetUserDefaultUILanguage",253},
  {"GetUserNameA",28},{"GetUserNameExW",488},{"GetUserNameW",28},{"GetUserObjectInformationW",1249},{"GetVersion",253},{"GetVersionExA",24},{"GetVersionExW",24},
  {"GetViewportOrgEx",28},{"GetVolumeInformationA",1468},{"GetVolumeInformationW",1468},{"GetVolumePathNameA",464},{"GetVolumePathNameW",464},{"GetWindow",494},
  {"GetWindowDC",296},{"GetWindowLongA",261},{"GetWindowLongW",261},{"GetWindowOrgEx",28},{"GetWindowPlacement",28},{"GetWindowRect",28},{"GetWindowTextA",464},
  {"GetWindowTextLengthA",24},{"GetWindowTextLengthW",24},{"GetWindowTextW",464},{"GetWindowThreadProcessId",28},{"GetWindowsDirectoryA",261},
  {"GetWindowsDirectoryW",261},{"GlobalAlloc",1479},{"GlobalFree",296},{"GlobalLock",296},{"GlobalMemoryStatus",1484},{"GlobalMemoryStatusEx",24},
  {"GlobalReAlloc",1072},{"GlobalUnlock",24},{"GradientFill",1489},{"HeapAlloc",1498},{"HeapCreate",1504},{"HeapFree",891},{"HeapQueryInformation",370},
  {"HeapReAlloc",5},{"HeapSetInformation",81},{"HeapSize",1498},{"HeapValidate",891},{"HideCaret",24},{"HiliteMenuItem",266},{"HttpQueryInfoA",1510},
  {"IIDFromString",28},{"ILCreateFromPathA",296},{"ILCreateFromPathW",296},{"ILFree",47},{"IcmpCloseHandle",24},{"IcmpCreateFile",684},{"IcmpSendEcho",1518},
  {"ImageList_Add",327},{"ImageList_AddMasked",464},{"ImageList_Create",1530},{"ImageList_Destroy",24},{"ImageList_GetImageCount",24},
  {"ImageList_ReplaceIcon",891},{"ImageList_SetBkColor",261},{"ImmGetCompositionStringW",997},{"ImmGetContext",296},{"ImmReleaseContext",28},
  {"ImmSetCompositionFontA",28},{"ImmSetCompositionWindow",28},{"ImpersonateSelf",88},{"InetNtopA",1538},{"InetNtopW",1538},{"InetPtonA",488},{"InetPtonW",488},
  {"InflateRect",192},{"InitCommonControls",367},{"InitCommonControlsEx",24},{"InitOnceBeginInitialize",1545},{"InitOnceComplete",1553},
  {"InitOnceExecuteOnce",1560},{"InitOnceInitialize",1569},{"InitializeAcl",192},{"InitializeConditionVariable",1574},{"InitializeCriticalSection",907},
  {"InitializeCriticalSectionAndSpinCount",1579},{"InitializeCriticalSectionEx",1585},{"InitializeProcThreadAttributeList",1592},{"InitializeSListHead",47},
  {"InitializeSRWLock",157},{"InitializeSecurityDescriptor",261},{"InitializeSid",464},{"InsertMenuA",883},{"InsertMenuItemA",1599},{"InsertMenuItemW",1607},
  {"InsertMenuW",883},{"InterlockedCompareExchange",192},{"InterlockedCompareExchange64",1615},{"InterlockedDecrement",24},{"InterlockedExchange",261},
  {"InterlockedExchangeAdd",261},{"InterlockedFlushSList",296},{"InterlockedIncrement",24},{"InterlockedPopEntrySList",296},{"InterlockedPushEntrySList",1621},
  {"InterlockedPushListSListEx",1627},{"InternetCloseHandle",24},{"InternetGetConnectedState",261},{"InternetOpenA",1636},{"InternetOpenUrlA",1644},
  {"InternetOpenUrlW",1644},{"InternetOpenW",1636},{"InternetQueryDataAvailable",40},{"InternetQueryOptionA",81},{"InternetReadFile",40},
  {"InternetSetOptionA",997},{"IntersectClipRect",205},{"IntersectRect",327},{"InvalidateRect",464},{"InvalidateRgn",464},{"InvertRect",28},{"IsBadReadPtr",28},
  {"IsBadWritePtr",28},{"IsCharAlphaA",88},{"IsDBCSLeadByteEx",273},{"IsDebuggerPresent",253},{"IsDialogMessageA",1653},{"IsDialogMessageW",1653},
  {"IsDlgButtonChecked",261},{"IsIconic",24},{"IsMenu",24},{"IsOS",88},{"IsProcessInJob",327},{"IsProcessorFeaturePresent",88},{"IsRectEmpty",24},
  {"IsThreadAFiber",253},{"IsThreadDesktopComposited",253},{"IsUserAnAdmin",253},{"IsValidAcl",24},{"IsValidCodePage",88},{"IsValidDpiAwarenessContext",24},
  {"IsValidLocale",273},{"IsValidSecurityDescriptor",24},{"IsValidSid",24},{"IsWindow",24},{"IsWindowEnabled",24},{"IsWindowVisible",24},{"IsWow64Process",28},
  {"IsWow64Process2",327},{"IsZoomed",24},{"K32EnumProcessModules",1659},{"K32EnumProcesses",891},{"K32GetModuleBaseNameA",406},{"K32GetModuleBaseNameW",406},
  {"K32GetModuleFileNameExA",406},{"K32GetModuleFileNameExW",406},{"K32GetProcessMemoryInfo",1666},{"KillTimer",28},{"LCIDToLocaleName",1673},
  {"LCMapStringA",418},{"LCMapStringEx",427},{"LCMapStringW",418},{"LeaveCriticalSection",907},{"LineTo",192},{"LoadAcceleratorsA",256},{"LoadAcceleratorsW",256},
  {"LoadBitmapA",256},{"LoadBitmapW",256},{"LoadCursorA",256},{"LoadCursorW",256},{"LoadIconA",256},{"LoadIconW",256},{"LoadImageA",1680},{"LoadImageW",1680},
  {"LoadLibraryA",296},{"LoadLibraryExA",1072},{"LoadLibraryExW",1072},{"LoadLibraryW",296},{"LoadMenuA",256},{"LoadMenuIndirectA",296},{"LoadMenuIndirectW",296},
  {"LoadMenuW",256},{"LoadResource",256},{"LoadStringA",997},{"LoadStringW",997},{"LocalAlloc",1479},{"LocalFileTimeToFileTime",28},{"LocalFree",296},
  {"LocalReAlloc",1072},{"LockFile",205},{"LockFileEx",1689},{"LockResource",296},{"LookupIconIdFromDirectory",261},{"LookupIconIdFromDirectoryEx",205},
  {"LookupPrivilegeValueA",327},{"LookupPrivilegeValueW",327},{"LsaFreeMemory",24},{"MapDialogRect",28},{"MapViewOfFile",1699},{"MapViewOfFileEx",1707},
  {"MapVirtualKeyA",273},{"MapVirtualKeyExA",1716},{"MapVirtualKeyExW",1716},{"MapVirtualKeyW",273},{"MapWindowPoints",406},{"MessageBeep",88},
  {"MessageBoxA",406},{"MessageBoxIndirectW",1722},{"MessageBoxW",406},{"ModifyMenuA",883},{"ModifyMenuW",883},{"MonitorFromPoint",1727},{"MonitorFromRect",494},
  {"MonitorFromWindow",494},{"MoveFileA",28},{"MoveFileExA",464},{"MoveFileExW",464},{"MoveFileW",28},{"MoveFileWithProgressA",1732},
  {"MoveFileWithProgressW",1732},{"MoveToEx",162},{"MoveWindow",1741},{"MsgWaitForMultipleObjects",1750},{"MsgWaitForMultipleObjectsEx",1750},{"MulDiv",1758},
  {"MultiByteToWideChar",418},{"NotifyIpInterfaceChange",1764},{"NotifyRouteChange2",1764},{"NotifyUnicastIpAddressChange",1764},{"NtClose",24},
  {"NtDelayExecution",447},{"NtQueryInformationProcess",1249},{"NtQueryMultipleValueKey",1773},{"NtQueryObject",1249},{"NtQuerySystemInformation",1448},
  {"NtQueryVolumeInformationFile",1783},{"NtWaitForSingleObject",891},{"NtYieldExecution",253},{"OfferVirtualMemory",464},{"OffsetRect",192},{"OffsetRgn",192},
  {"OffsetViewportOrgEx",162},{"OffsetWindowOrgEx",162},{"OleInitialize",24},{"OleUninitialize",367},{"OpenClipboard",24},{"OpenDesktopW",649},
  {"OpenEventA",1792},{"OpenEventW",1792},{"OpenFileMappingA",1792},{"OpenFileMappingW",1792},{"OpenInputDesktop",706},{"OpenMutexW",1792},{"OpenProcess",706},
  {"OpenProcessToken",968},{"OpenSemaphoreW",1792},{"OpenThread",706},{"OpenThreadToken",1592},{"OpenWaitableTimerW",1792},{"OpenWindowStationW",517},
  {"OutputDebugStringA",47},{"OutputDebugStringW",47},{"PaintRgn",28},{"PatBlt",1741},{"PathAddBackslashW",296},{"PathAppendA",28},{"PathAppendW",28},
  {"PathCchAppend",327},{"PathCchCombine",33},{"PathCchCombineEx",1391},{"PathCchRemoveFileSpec",28},{"PathCchSkipRoot",452},{"PathCombineA",1066},
  {"PathCombineW",1066},{"PathFileExistsA",24},{"PathFileExistsW",24},{"PathFindExtensionA",296},{"PathFindExtensionW",296},{"PathFindFileNameA",296},
  {"PathFindFileNameW",296},{"PathIsDirectoryA",24},{"PathIsDirectoryW",24},{"PathIsRelativeA",24},{"PathIsRelativeW",24},{"PathRemoveExtensionW",47},
  {"PathRemoveFileSpecA",24},{"PathRemoveFileSpecW",24},{"PathStripPathA",47},{"PathStripPathW",47},{"PeekConsoleInputA",40},{"PeekConsoleInputW",40},
  {"PeekMessageA",1798},{"PeekMessageW",1798},{"PeekNamedPipe",1807},{"Pie",241},{"PlaySound",464},{"PlaySoundA",464},{"PlaySoundW",464},{"PolyBezier",464},
  {"PolyBezierTo",464},{"PolyPolygon",406},{"Polygon",464},{"Polyline",464},{"PolylineTo",464},{"PostMessageA",81},{"PostMessageW",81},
  {"PostQueuedCompletionStatus",1816},{"PostQuitMessage",1042},{"PostThreadMessageA",1824},{"PostThreadMessageW",1824},{"PrefetchVirtualMemory",1831},
  {"PrivateExtractIconsW",1839},{"Process32First",1850},{"Process32FirstW",1856},{"Process32Next",1850},{"Process32NextW",1856},{"ProcessPrng",28},
  {"PtInRect",1862},{"PtInRegion",192},{"PulseEvent",24},{"QueryDepthSList",24},{"QueryDisplayConfig",1867},{"QueryFullProcessImageNameW",81},
  {"QueryInformationJobObject",1249},{"QueryInterruptTime",47},{"QueryInterruptTimePrecise",47},{"QueryPerformanceCounter",24},{"QueryPerformanceFrequency",24},
  {"QueryUnbiasedInterruptTime",24},{"QueryUnbiasedInterruptTimePrecise",47},{"QueueUserAPC",1876},{"RaiseException",1883},{"RaiseFailFastException",1890},
  {"ReadConsoleA",1897},{"ReadConsoleInputA",40},{"ReadConsoleInputW",40},{"ReadConsoleW",1897},{"ReadFile",1905},{"ReadFileEx",1914},{"RealizePalette",24},
  {"ReclaimVirtualMemory",28},{"RectInRegion",28},{"Rectangle",205},{"RedrawWindow",406},{"RegCloseKey",24},{"RegCreateKeyA",1924},{"RegCreateKeyExA",1930},
  {"RegCreateKeyExW",1930},{"RegCreateKeyW",1924},{"RegDeleteKeyA",28},{"RegDeleteKeyExA",266},{"RegDeleteKeyExW",266},{"RegDeleteKeyW",28},{"RegDeleteTreeA",28},
  {"RegDeleteTreeW",28},{"RegDeleteValueA",28},{"RegDeleteValueW",28},{"RegEnumKeyA",997},{"RegEnumKeyExA",1943},{"RegEnumKeyExW",1943},{"RegEnumKeyW",997},
  {"RegEnumValueA",1943},{"RegEnumValueW",1943},{"RegFlushKey",24},{"RegGetValueA",1954},{"RegGetValueW",1954},{"RegNotifyChangeKeyValue",1964},
  {"RegOpenKeyA",1924},{"RegOpenKeyExA",1972},{"RegOpenKeyExW",1972},{"RegOpenKeyW",1924},{"RegOverridePredefKey",28},{"RegQueryInfoKeyA",1980},
  {"RegQueryInfoKeyW",1980},{"RegQueryValueA",33},{"RegQueryValueExA",1995},{"RegQueryValueExW",1995},{"RegSetKeyValueA",2004},{"RegSetKeyValueW",2004},
  {"RegSetValueExA",2013},{"RegSetValueExW",2013},{"RegisterClassA",2022},{"RegisterClassExA",2027},{"RegisterClassExW",2032},{"RegisterClassW",2037},
  {"RegisterClipboardFormatA",24},{"RegisterClipboardFormatW",24},{"RegisterWaitForSingleObject",2042},{"RegisterWindowMessageA",24},
  {"RegisterWindowMessageW",24},{"ReleaseCapture",253},{"ReleaseDC",28},{"ReleaseMutex",24},{"ReleaseSRWLockExclusive",157},{"ReleaseSRWLockShared",157},
  {"ReleaseSemaphore",891},{"RemoveDirectoryA",24},{"RemoveDirectoryW",24},{"RemoveMenu",192},{"RemovePropA",256},{"RemovePropW",256},
  {"RemoveVectoredContinueHandler",24},{"RemoveVectoredExceptionHandler",24},{"ReplaceFileW",2052},{"ResetEvent",24},{"RestoreDC",261},{"ResumeThread",24},
  {"RevertToSelf",253},{"RoInitialize",88},{"RoUninitialize",367},{"RoundRect",2061},{"RtlCompareMemory",1066},{"RtlFreeUnicodeString",2071},
  {"RtlGetNtVersionNumbers",2076},{"RtlGetVersion",24},{"RtlInitUnicodeString",2082},{"RtlIpv4AddressToStringA",256},{"RtlIpv4AddressToStringW",256},
  {"RtlNtStatusToDosError",88},{"RtlPcToFileHeader",2088},{"RtlUTF8ToUnicodeN",1249},{"RtlUnicodeToUTF8N",1249},{"SHAddToRecentDocs",2093},
  {"SHAppBarMessage",2098},{"SHBrowseForFolderA",2104},{"SHBrowseForFolderW",2109},{"SHChangeNotify",2114},{"SHCloneSpecialIDList",517},
  {"SHCreateDirectoryExA",2121},{"SHCreateDirectoryExW",2121},{"SHCreateItemFromParsingName",2128},{"SHFileOperationA",2135},{"SHFileOperationW",2140},
  {"SHGetFileInfoA",2145},{"SHGetFileInfoW",2154},{"SHGetFolderLocation",2163},{"SHGetFolderPathA",1249},{"SHGetFolderPathW",1249},{"SHGetKnownFolderPath",1231},
  {"SHGetPathFromIDList",28},{"SHGetPathFromIDListA",28},{"SHGetPathFromIDListW",28},{"SHGetPropertyStoreForWindow",1924},{"SHGetSpecialFolderLocation",968},
  {"SHGetSpecialFolderPathA",266},{"SHGetSpecialFolderPathW",266},{"SHGetStockIconInfo",2171},{"SaveDC",24},{"ScreenToClient",28},
  {"ScrollConsoleScreenBufferA",2178},{"ScrollConsoleScreenBufferW",2178},{"SearchPathW",2186},{"SelectClipRgn",28},{"SelectObject",256},{"SelectPalette",1072},
  {"SendDlgItemMessageA",2195},{"SendDlgItemMessageW",2195},{"SendMessageA",5},{"SendMessageTimeoutA",2203},{"SendMessageTimeoutW",2203},{"SendMessageW",5},
  {"SetActiveWindow",296},{"SetBitmapBits",891},{"SetBkColor",261},{"SetBkMode",261},{"SetBrushOrgEx",162},{"SetCapture",296},{"SetCaretPos",273},
  {"SetClassLongA",192},{"SetClassLongW",192},{"SetClipboardData",1479},{"SetCommBreak",24},{"SetCommState",28},{"SetCommTimeouts",28},{"SetConsoleCP",88},
  {"SetConsoleCtrlHandler",2213},{"SetConsoleCursorInfo",28},{"SetConsoleCursorPosition",261},{"SetConsoleMode",261},{"SetConsoleOutputCP",88},
  {"SetConsoleScreenBufferSize",261},{"SetConsoleTextAttribute",261},{"SetConsoleTitleA",24},{"SetConsoleWindowInfo",891},{"SetCriticalSectionSpinCount",1579},
  {"SetCurrentDirectoryA",24},{"SetCurrentDirectoryW",24},{"SetCurrentProcessExplicitAppUserModelID",24},{"SetCursor",296},{"SetDIBits",1197},
  {"SetDIBitsToDevice",2219},{"SetDefaultDllDirectories",88},{"SetDlgItemInt",198},{"SetDlgItemTextA",891},{"SetDlgItemTextW",891},{"SetEndOfFile",24},
  {"SetEntriesInAclA",2234},{"SetEntriesInAclW",2242},{"SetEnvironmentVariableA",28},{"SetEnvironmentVariableW",28},{"SetErrorMode",88},{"SetEvent",24},
  {"SetFileAttributesA",261},{"SetFileAttributesW",261},{"SetFileInformationByHandle",997},{"SetFilePointer",997},{"SetFilePointerEx",2250},{"SetFileTime",33},
  {"SetFocus",296},{"SetForegroundWindow",24},{"SetGraphicsMode",261},{"SetHandleInformation",192},{"SetInformationJobObject",997},
  {"SetKernelObjectSecurity",891},{"SetKeyboardState",24},{"SetLastError",1042},{"SetLayeredWindowAttributes",198},{"SetLayout",261},{"SetMapMode",261},
  {"SetMapperFlags",261},{"SetMenu",28},{"SetMenuDefaultItem",192},{"SetMenuInfo",2257},{"SetMenuItemInfoA",1599},{"SetMenuItemInfoW",1607},
  {"SetNamedPipeHandleState",33},{"SetNamedSecurityInfoW",897},{"SetPaletteEntries",162},{"SetPixel",198},{"SetPixelV",198},{"SetPolyFillMode",261},
  {"SetPriorityClass",261},{"SetProcessDefaultLayout",88},{"SetProcessDpiAwarenessContext",24},{"SetProcessWindowStation",24},{"SetProcessWorkingSetSize",327},
  {"SetProcessWorkingSetSizeEx",406},{"SetPropA",327},{"SetPropW",327},{"SetROP2",261},{"SetRect",205},{"SetRectEmpty",24},{"SetRectRgn",205},
  {"SetScrollInfo",997},{"SetSecurityDescriptorControl",192},{"SetSecurityDescriptorDacl",997},{"SetSecurityDescriptorGroup",464},
  {"SetSecurityDescriptorOwner",464},{"SetSecurityDescriptorSacl",997},{"SetSecurityInfo",897},{"SetStdHandle",447},{"SetStretchBltMode",261},
  {"SetTextAlign",261},{"SetTextCharacterExtra",261},{"SetTextColor",261},{"SetThreadAffinityMask",256},{"SetThreadDescription",28},{"SetThreadDesktop",24},
  {"SetThreadDpiAwarenessContext",296},{"SetThreadIdealProcessor",261},{"SetThreadLocale",88},{"SetThreadPriority",261},{"SetThreadPriorityBoost",261},
  {"SetThreadStackGuarantee",24},{"SetThreadUILanguage",88},{"SetTimer",2263},{"SetTokenInformation",997},{"SetUnhandledExceptionFilter",2271},
  {"SetViewportOrgEx",162},{"SetWaitableTimer",2276},{"SetWaitableTimerEx",2286},{"SetWindowLongA",192},{"SetWindowLongW",192},{"SetWindowOrgEx",162},
  {"SetWindowPlacement",28},{"SetWindowPos",2298},{"SetWindowRgn",464},{"SetWindowTextA",28},{"SetWindowTextW",28},{"SetupDiDestroyDeviceInfoList",24},
  {"SetupDiEnumDeviceInfo",2308},{"SetupDiEnumDeviceInterfaces",2315},{"SetupDiGetClassDevsA",671},{"SetupDiGetClassDevsW",671},{"ShellAboutA",33},
  {"ShellAboutW",33},{"ShellExecuteA",2325},{"ShellExecuteExA",2334},{"ShellExecuteExW",2339},{"ShellExecuteW",2325},{"Shell_NotifyIconA",2344},
  {"Shell_NotifyIconGetRect",2350},{"Shell_NotifyIconW",2356},{"ShowCaret",24},{"ShowCursor",88},{"ShowWindow",261},{"SignalObjectAndWait",266},
  {"SizeofResource",28},{"Sleep",1042},{"SleepConditionVariableCS",2362},{"SleepConditionVariableSRW",2370},{"SleepEx",273},{"StrCmpIW",28},{"StrStrA",256},
  {"StrStrIA",256},{"StrStrIW",256},{"StrStrW",256},{"StretchBlt",227},{"StretchDIBits",2379},{"StringFromCLSID",452},{"StringFromGUID2",464},
  {"StringFromIID",452},{"SubtractRect",327},{"SuspendThread",24},{"SwitchDesktop",24},{"SwitchToThread",253},{"SysAllocString",296},{"SysAllocStringLen",494},
  {"SysFreeString",47},{"SysReAllocString",2395},{"SysStringByteLen",24},{"SysStringLen",24},{"SystemFunction036",261},{"SystemParametersInfoA",1257},
  {"SystemParametersInfoForDpi",2400},{"SystemParametersInfoW",1257},{"SystemTimeToFileTime",28},{"SystemTimeToTzSpecificLocalTime",327},
  {"SystemTimeToTzSpecificLocalTimeEx",327},{"TerminateJobObject",261},{"TerminateProcess",261},{"TerminateThread",261},{"TextOutA",1964},{"TextOutW",1964},
  {"TlsAlloc",253},{"TlsFree",88},{"TlsGetValue",830},{"TlsSetValue",447},{"ToAsciiEx",2408},{"ToUnicode",2417},{"ToUnicodeEx",2426},{"TrackMouseEvent",2436},
  {"TrackPopupMenu",2441},{"TrackPopupMenuEx",2451},{"TranslateAcceleratorA",2460},{"TranslateAcceleratorW",2460},{"TranslateCharsetInfo",464},
  {"TranslateMessage",2467},{"TransparentBlt",227},{"TryAcquireSRWLockExclusive",2472},{"TryAcquireSRWLockShared",2472},{"TryEnterCriticalSection",2477},
  {"TzSpecificLocalTimeToSystemTime",327},{"TzSpecificLocalTimeToSystemTimeEx",327},{"URLDownloadToFileA",2178},{"URLDownloadToFileW",2178},
  {"UnhandledExceptionFilter",0},{"UnionRect",327},{"UnlockFile",205},{"UnlockFileEx",2482},{"UnmapViewOfFile",24},{"UnrealizeObject",24},{"UnregisterClassA",28},
  {"UnregisterClassW",28},{"UnregisterWait",24},{"UnregisterWaitEx",28},{"UpdateColors",24},{"UpdateProcThreadAttribute",2491},{"UpdateWindow",24},
  {"ValidateRgn",28},{"VariantClear",2501},{"VariantInit",2506},{"VerSetConditionMask",2511},{"VerifyVersionInfoA",2517},{"VerifyVersionInfoW",2517},
  {"VirtualAlloc",2523},{"VirtualAlloc2",2530},{"VirtualAllocEx",2541},{"VirtualFree",464},{"VirtualFreeEx",406},{"VirtualLock",28},{"VirtualProtect",40},
  {"VirtualProtectEx",2178},{"VirtualQuery",2549},{"VirtualQueryEx",2556},{"VirtualUnlock",28},{"WSAAsyncSelect",266},{"WSACleanup",253},{"WSACloseEvent",24},
  {"WSACreateEvent",684},{"WSAEnumNetworkEvents",327},{"WSAEventSelect",464},{"WSAGetLastError",253},{"WSAIoctl",2564},{"WSAResetEvent",24},{"WSASetEvent",24},
  {"WSASetLastError",1042},{"WSASocketA",2578},{"WSASocketW",2578},{"WSAStartup",2587},{"WSAStringToAddressW",1510},{"WSAWaitForMultipleEvents",1750},
  {"WaitForInputIdle",261},{"WaitForMultipleObjects",2593},{"WaitForMultipleObjectsEx",1750},{"WaitForSingleObject",261},{"WaitForSingleObjectEx",192},
  {"WaitNamedPipeA",261},{"WaitNamedPipeW",261},{"WaitOnAddress",406},{"WakeAllConditionVariable",1574},{"WakeByAddressAll",47},{"WakeByAddressSingle",47},
  {"WakeConditionVariable",1574},{"WideCharToMultiByte",2600},{"WinHelpA",40},{"WinHelpW",40},{"WindowFromPoint",2611},{"WriteConsoleA",1897},
  {"WriteConsoleW",1897},{"WriteFile",1905},{"WritePrivateProfileStringA",33},{"WritePrivateProfileStringW",33},{"ZwClose",24},{"ZwDelayExecution",447},
  {"_TrackMouseEvent",2436},{"__WSAFDIsSet",2615},{"___lc_codepage_func",133},{"___mb_cur_max_func",133},{"__acrt_iob_func",2621},{"__daylight",1189},
  {"__doserrno",1189},{"__dstbias",1189},{"__fpe_flt_rounds",133},{"__iob_func",2625},{"__iscsym",2628},{"__iscsymf",2628},{"__p___argc",1189},
  {"__p___argv",2632},{"__p___wargc",1189},{"__p___wargv",2632},{"__p__commode",1189},{"__p__environ",2632},{"__p__fmode",1189},{"__p__pgmptr",2632},
  {"__p__wenviron",2632},{"__p__wpgmptr",2632},{"__pctype_func",1189},{"__set_app_type",153},{"__setusermatherr",2635},{"__stdio_common_vfprintf",2640},
  {"__stdio_common_vfprintf_p",2640},{"__stdio_common_vfprintf_s",2640},{"__stdio_common_vfscanf",2640},{"__stdio_common_vfwprintf",2640},
  {"__stdio_common_vfwprintf_p",2640},{"__stdio_common_vfwprintf_s",2640},{"__stdio_common_vfwscanf",2640},{"__stdio_common_vsnprintf_s",2649},
  {"__stdio_common_vsnwprintf_s",2649},{"__stdio_common_vsprintf",2660},{"__stdio_common_vsprintf_p",2660},{"__stdio_common_vsprintf_s",2660},
  {"__stdio_common_vsscanf",2660},{"__stdio_common_vswprintf",2660},{"__stdio_common_vswprintf_p",2660},{"__stdio_common_vswprintf_s",2660},
  {"__stdio_common_vswscanf",2660},{"__sys_errlist",2632},{"__sys_nerr",1189},{"__timezone",1189},{"__tzname",2632},{"_abs64",2670},{"_access",2674},
  {"_access_s",2674},{"_aligned_free",118},{"_aligned_malloc",2679},{"_aligned_msize",2684},{"_aligned_offset_malloc",2684},{"_aligned_realloc",2684},
  {"_amsg_exit",153},{"_assert",2690},{"_atoi64",2696},{"_beginthread",2700},{"_beginthreadex",2707},{"_c_exit",122},{"_callnewh",2717},{"_calloc_base",2679},
  {"_cexit",122},{"_chdir",2717},{"_chgsign",2721},{"_chmod",2674},{"_chsize",2725},{"_chsize_s",2730},{"_clearfp",133},{"_close",2628},{"_commit",2628},
  {"_configthreadlocale",2628},{"_configure_narrow_argv",2628},{"_configure_wide_argv",2628},{"_control87",2725},{"_controlfp",2725},{"_controlfp_s",2735},
  {"_copysign",2741},{"_copysignf",2746},{"_create_locale",2751},{"_crt_atexit",2756},{"_ctime64",2761},{"_dclass",2765},{"_difftime32",2769},
  {"_difftime64",2774},{"_dsign",2765},{"_dup",2628},{"_dup2",2725},{"_dupenv_s",2779},{"_endthread",122},{"_endthreadex",153},{"_eof",2628},{"_errno",1189},
  {"_execute_onexit_table",2785},{"_exit",153},{"_expand",2679},{"_fcloseall",133},{"_fdclass",2790},{"_fdopen",2794},{"_fdsign",2790},{"_fflush_nolock",2799},
  {"_fgetc_nolock",2799},{"_fgetwc_nolock",2799},{"_filelength",2628},{"_filelengthi64",2803},{"_fileno",2799},{"_finite",2765},{"_finitef",2790},
  {"_flushall",133},{"_fpreset",122},{"_fputc_nolock",2807},{"_fputwc_nolock",2807},{"_fread_nolock",2812},{"_free_base",118},{"_free_locale",2819},
  {"_fseek_nolock",2824},{"_fseeki64",2830},{"_fseeki64_nolock",2830},{"_fsopen",2836},{"_fstat64",2842},{"_fstat64i32",2842},{"_ftell_nolock",2799},
  {"_ftelli64",2847},{"_ftelli64_nolock",2847},{"_ftime64",118},{"_ftime64_s",2717},{"_fullpath",2684},{"_fwrite_nolock",2812},{"_get_current_locale",1189},
  {"_get_daylight",2717},{"_get_dstbias",2717},{"_get_errno",2717},{"_get_fmode",2717},{"_get_initial_narrow_environment",2632},
  {"_get_initial_wide_environment",2632},{"_get_invalid_parameter_handler",1189},{"_get_narrow_winmain_command_line",1189},{"_get_osfhandle",2851},
  {"_get_pgmptr",2855},{"_get_timezone",2717},{"_get_tzname",2859},{"_get_wide_winmain_command_line",1189},{"_get_wpgmptr",2855},{"_getc_nolock",2799},
  {"_getch",133},{"_getcwd",2866},{"_getdcwd",2871},{"_getdrives",133},{"_getmaxstdio",133},{"_getpid",133},{"_gmtime32",2761},{"_gmtime32_s",142},
  {"_gmtime64",2761},{"_gmtime64_s",142},{"_hypot",2741},{"_hypotf",2746},{"_i64toa",2877},{"_i64toa_s",2883},{"_i64tow",2877},{"_i64tow_s",2883},
  {"_initialize_narrow_environment",133},{"_initialize_onexit_table",2785},{"_initialize_wide_environment",133},{"_initterm",2890},{"_initterm_e",2895},
  {"_invalid_parameter_noinfo",122},{"_invalid_parameter_noinfo_noreturn",122},{"_isatty",2628},{"_isctype",2725},{"_isctype_l",2900},{"_isnan",2765},
  {"_isnanf",2790},{"_iswctype_l",2900},{"_itoa",2871},{"_itoa_s",2907},{"_itow",2871},{"_itow_s",2907},{"_kbhit",133},{"_localtime64",2761},
  {"_localtime64_s",142},{"_lock",153},{"_lock_file",2914},{"_locking",2918},{"_logb",2721},{"_lseek",2918},{"_lseeki64",2924},{"_ltoa",2871},{"_ltoa_s",2907},
  {"_ltow",2871},{"_ltow_s",2907},{"_malloc_base",2761},{"_mbclen",2761},{"_mbschr",2866},{"_mbsdec",2679},{"_mbsinc",2761},{"_mbslen",2761},
  {"_mbstowcs_s_l",2930},{"_memicmp",147},{"_mkdir",2717},{"_mktemp",2761},{"_mktemp_s",142},{"_mktime64",2696},{"_msize",2761},{"_msize_base",2761},
  {"_onexit",2940},{"_open",2735},{"_open_osfhandle",2674},{"_pipe",2735},{"_putc_nolock",2807},{"_putenv",2717},{"_putenv_s",142},{"_query_new_handler",1189},
  {"_read",2945},{"_realloc_base",2679},{"_recalloc",2684},{"_register_onexit_function",2951},{"_register_thread_local_exe_atexit_callback",2958},{"_rmdir",2717},
  {"_scalb",2963},{"_seh_filter_dll",2842},{"_seh_filter_exe",2842},{"_set_abort_behavior",2725},{"_set_app_type",153},{"_set_errno",2628},{"_set_fmode",2628},
  {"_set_invalid_parameter_handler",2968},{"_set_new_mode",2628},{"_setmaxstdio",2628},{"_setmode",2725},{"_snprintf",2973},{"_snwprintf",2980},{"_sopen",2987},
  {"_sopen_s",2994},{"_stat64",142},{"_stat64i32",142},{"_statusfp",133},{"_strcoll_l",3002},{"_strdate",2761},{"_strdup",2761},{"_stricmp",142},
  {"_stricoll",142},{"_strlwr",2761},{"_strlwr_s",142},{"_strnicmp",147},{"_strrev",2761},{"_strtime",2761},{"_strtod_l",3009},{"_strtoi64",3016},
  {"_strtoui64",3016},{"_strupr",2761},{"_strupr_s",142},{"_tell",2628},{"_telli64",2803},{"_time32",2717},{"_time64",2696},{"_tolower",2628},{"_toupper",2628},
  {"_towlower_l",3022},{"_towupper_l",3022},{"_tzset",122},{"_ui64toa",2877},{"_ui64toa_s",2883},{"_ui64tow",2877},{"_ui64tow_s",2883},{"_ultoa",2871},
  {"_ultoa_s",2907},{"_ultow",2871},{"_ungetc_nolock",2807},{"_ungetwc_nolock",2807},{"_unlink",2717},{"_unlock",153},{"_unlock_file",2914},{"_vscprintf",142},
  {"_vscwprintf",142},{"_vsnprintf",3028},{"_vsnwprintf",3028},{"_waccess",2674},{"_waccess_s",2674},{"_wasctime",2761},{"_wassert",2690},{"_wchdir",2717},
  {"_wchmod",2674},{"_wcreate_locale",2751},{"_wcsdup",2761},{"_wcserror",2851},{"_wcserror_s",3035},{"_wcsicmp",142},{"_wcsicmp_l",3002},{"_wcsicoll",142},
  {"_wcslwr",2761},{"_wcslwr_s",142},{"_wcsnicmp",147},{"_wcsnset",3041},{"_wcsrev",2761},{"_wcsset",2866},{"_wcstod_l",3009},{"_wcstoi64",3016},
  {"_wcstombs_l",3047},{"_wcstoui64",3016},{"_wcsupr",2761},{"_wcsupr_s",142},{"_wctime64",2761},{"_wdupenv_s",2779},{"_wfdopen",2794},{"_wfopen",3055},
  {"_wfopen_s",3060},{"_wfreopen",3066},{"_wfreopen_s",3072},{"_wfsopen",2836},{"_wfullpath",2684},{"_wgetcwd",2866},{"_wgetdcwd",2871},{"_wgetenv",2761},
  {"_wgetenv_s",3079},{"_wmkdir",2717},{"_wmktemp_s",142},{"_wopen",2735},{"_wputenv",2717},{"_wputenv_s",142},{"_wremove",2717},{"_wrename",142},{"_write",2945},
  {"_wrmdir",2717},{"_wsetlocale",2751},{"_wsopen",2987},{"_wsopen_s",2994},{"_wstat64",142},{"_wstat64i32",142},{"_wtof",3086},{"_wtoi",2717},{"_wtoi64",2696},
  {"_wtol",2717},{"_wtoll",2696},{"_wunlink",2717},{"abort",122},{"abs",2628},{"accept",1066},{"acos",2721},{"acosf",3090},{"acosh",2721},{"acoshf",3090},
  {"asctime",2761},{"asctime_s",147},{"asin",2721},{"asinf",3090},{"asinh",2721},{"asinhf",3090},{"atan",2721},{"atan2",2741},{"atan2f",2746},{"atanf",3090},
  {"atanh",2721},{"atanhf",3090},{"atexit",2756},{"atof",3086},{"atoi",2717},{"atol",2717},{"atoll",2696},{"bind",464},{"bsearch",3094},{"btowc",2628},
  {"calloc",2679},{"cbrt",2721},{"cbrtf",3090},{"ceil",2721},{"ceilf",3090},{"clearerr",2914},{"clearerr_s",2799},{"clock",133},{"closesocket",24},
  {"connect",464},{"copysign",2741},{"copysignf",2746},{"cos",2721},{"cosf",3090},{"cosh",2721},{"coshf",3090},{"div",3103},{"erf",2721},{"erfc",2721},
  {"erfcf",3090},{"erff",3090},{"exit",153},{"exp",2721},{"exp2",2721},{"exp2f",3090},{"expf",3090},{"expm1",2721},{"expm1f",3090},{"fabs",2721},{"fabsf",3090},
  {"fclose",2799},{"fdim",2741},{"feclearexcept",2628},{"fegetenv",2717},{"fegetround",133},{"feholdexcept",2717},{"feof",2799},{"ferror",2799},{"fesetenv",2717},
  {"fesetround",2628},{"fetestexcept",2628},{"fflush",2799},{"fgetc",2799},{"fgetpos",3108},{"fgets",3113},{"fgetwc",2799},{"fgetws",3113},{"floor",2721},
  {"floorf",3090},{"fma",3119},{"fmaf",3125},{"fmax",2741},{"fmaxf",2746},{"fmin",2741},{"fminf",2746},{"fmod",2741},{"fmodf",2746},{"fopen",3055},
  {"fopen_s",3060},{"fprintf",3131},{"fputc",2807},{"fputs",3137},{"fputwc",2807},{"fputws",3137},{"fread",2812},{"free",118},{"freeaddrinfo",3142},
  {"freopen",3066},{"freopen_s",3072},{"frexp",3147},{"frexpf",3152},{"fseek",2824},{"fsetpos",3108},{"ftell",2799},{"fwprintf",3157},{"fwrite",2812},
  {"getaddrinfo",3163},{"getc",2799},{"getchar",133},{"getenv",2761},{"getenv_s",3079},{"gethostbyname",296},{"gethostname",261},{"getpeername",327},
  {"getsockname",327},{"getsockopt",883},{"getwc",2799},{"gmtime",2761},{"htonl",88},{"htons",88},{"hypot",2741},{"hypotf",2746},{"if_indextoname",1479},
  {"if_nametoindex",24},{"ilogb",2765},{"imaxabs",2670},{"inet_addr",24},{"inet_ntoa",830},{"inet_ntop",1538},{"inet_pton",488},{"ioctlsocket",891},
  {"isalnum",2628},{"isalpha",2628},{"isblank",2628},{"iscntrl",2628},{"isdigit",2628},{"isgraph",2628},{"islower",2628},{"isprint",2628},{"ispunct",2628},
  {"isspace",2628},{"isupper",2628},{"iswalnum",2628},{"iswalpha",2628},{"iswcntrl",2628},{"iswctype",2725},{"iswdigit",2628},{"iswgraph",2628},{"iswlower",2628},
  {"iswprint",2628},{"iswpunct",2628},{"iswspace",2628},{"iswupper",2628},{"iswxdigit",2628},{"isxdigit",2628},{"labs",2628},{"ldexp",2963},{"ldexpf",3171},
  {"ldiv",3103},{"lgamma",2721},{"lgammaf",3090},{"lgammal",2721},{"listen",261},{"llabs",2670},{"llrint",3176},{"llrintf",3180},{"llround",3176},
  {"llroundf",3180},{"localeconv",1189},{"log",2721},{"log10",2721},{"log10f",3090},{"log1p",2721},{"log1pf",3090},{"log2",2721},{"log2f",3090},{"logb",2721},
  {"logf",3090},{"lrint",2765},{"lrintf",2790},{"lround",2765},{"lroundf",2790},{"lstrcatA",256},{"lstrcatW",256},{"lstrcmpA",28},{"lstrcmpW",28},
  {"lstrcmpiA",28},{"lstrcmpiW",28},{"lstrcpyA",256},{"lstrcpyW",256},{"lstrcpynA",1072},{"lstrcpynW",1072},{"lstrlenA",24},{"lstrlenW",24},{"malloc",2761},
  {"mblen",142},{"mbrlen",2684},{"mbrtowc",3184},{"mbsrtowcs",3191},{"mbstowcs",2684},{"mbstowcs_s",3198},{"mbtowc",147},{"memchr",3041},{"memcmp",147},
  {"memcpy",2684},{"memcpy_s",3028},{"memmove",2684},{"memmove_s",3028},{"memset",3041},{"modf",3147},{"modff",3152},{"nearbyint",2721},{"nearbyintf",3090},
  {"nextafter",2741},{"nextafterf",2746},{"nexttoward",2741},{"ntohl",88},{"ntohs",88},{"perror",118},{"pow",2741},{"powf",2746},{"printf",3206},{"putc",2807},
  {"putchar",2628},{"puts",2717},{"putwc",2807},{"qsort",3211},{"qsort_s",3219},{"raise",2628},{"rand",133},{"rand_s",2717},{"realloc",2679},{"recv",266},
  {"recvfrom",3228},{"remainder",2741},{"remainderf",2746},{"remove",2717},{"rename",142},{"rewind",2914},{"rint",2721},{"rintf",3090},{"round",2721},
  {"roundf",3090},{"scalbln",2963},{"scalbn",2963},{"scalbnf",3171},{"select",3237},{"send",266},{"sendto",2013},{"setbuf",3248},{"setlocale",2751},
  {"setsockopt",1964},{"setvbuf",3253},{"shutdown",261},{"signal",3260},{"sin",2721},{"sinf",3090},{"sinh",2721},{"sinhf",3090},{"sndPlaySoundA",261},
  {"sndPlaySoundW",261},{"snprintf",2973},{"socket",706},{"sprintf",3266},{"sprintf_s",2973},{"sqrt",2721},{"sqrtf",3090},{"srand",153},{"sscanf",3266},
  {"strcat",2679},{"strcat_s",147},{"strchr",2866},{"strcmp",142},{"strcoll",142},{"strcpy",2679},{"strcpy_s",147},{"strcspn",2679},{"strdup",2761},
  {"strerror",2851},{"strerror_s",3035},{"strftime",3184},{"strlen",2761},{"strncat",2684},{"strncat_s",3028},{"strncmp",147},{"strncpy",2684},{"strncpy_s",3028},
  {"strnlen",2679},{"strpbrk",2679},{"strrchr",2866},{"strspn",2679},{"strstr",2679},{"strtod",3272},{"strtof",3277},{"strtoimax",3016},{"strtok",2679},
  {"strtok_s",3282},{"strtol",3288},{"strtold",3272},{"strtoll",3016},{"strtoul",3288},{"strtoull",3016},{"strtoumax",3016},{"strxfrm",2684},{"swprintf",2980},
  {"swprintf_s",2980},{"swscanf",3294},{"system",2717},{"tan",2721},{"tanf",3090},{"tanh",2721},{"tanhf",3090},{"terminate",122},{"tgamma",2721},{"tgammaf",3090},
  {"time",2696},{"timeBeginPeriod",88},{"timeEndPeriod",88},{"timeGetDevCaps",261},{"timeGetTime",253},{"tmpfile",2625},{"tmpfile_s",2855},{"tolower",2628},
  {"toupper",2628},{"towlower",2628},{"towupper",2628},{"trunc",2721},{"truncf",3090},{"ungetc",2807},{"ungetwc",2807},{"vfprintf",3300},{"vfwprintf",3300},
  {"vprintf",142},{"vsnprintf",3028},{"vsprintf",147},{"vsscanf",147},{"vswprintf",3028},{"waveOutClose",24},{"waveOutGetDevCapsA",464},
  {"waveOutGetDevCapsW",464},{"waveOutGetErrorTextA",1183},{"waveOutGetErrorTextW",1183},{"waveOutGetID",28},{"waveOutGetNumDevs",253},{"waveOutGetPosition",464},
  {"waveOutGetVolume",28},{"waveOutMessage",81},{"waveOutOpen",3306},{"waveOutPause",24},{"waveOutPrepareHeader",3315},{"waveOutReset",24},{"waveOutRestart",24},
  {"waveOutSetVolume",261},{"waveOutUnprepareHeader",3315},{"waveOutWrite",3315},{"wcrtomb",3041},{"wcscat",2679},{"wcscat_s",147},{"wcschr",2866},{"wcscmp",142},
  {"wcscoll",142},{"wcscpy",2679},{"wcscpy_s",147},{"wcscspn",2679},{"wcsdup",2761},{"wcsftime",3184},{"wcslen",2761},{"wcsncat",2684},{"wcsncat_s",3028},
  {"wcsncmp",147},{"wcsncpy",2684},{"wcsncpy_s",3028},{"wcsnlen",2679},{"wcspbrk",2679},{"wcsrchr",2866},{"wcsrtombs",3191},{"wcsspn",2679},{"wcsstr",2679},
  {"wcstod",3272},{"wcstof",3277},{"wcstok",3282},{"wcstok_s",3282},{"wcstol",3288},{"wcstold",3272},{"wcstoll",3016},{"wcstombs",2684},{"wcstombs_s",3198},
  {"wcstoul",3288},{"wcstoull",3016},{"wcsxfrm",2684},{"wctob",2628},{"wctomb",2674},{"wmemchr",3041},{"wmemcmp",147},{"wmemcpy",2684},{"wmemcpy_s",3028},
  {"wmemmove",2684},{"wmemmove_s",3028},{"wmemset",3041},{"wprintf",3322},{"wsprintfA",3266},{"wsprintfW",3294},{"wvsprintfA",327},{"wvsprintfW",327},
};
static const u16 wow_cbs[]={      /* functions of programs that Windows calls */
  0,    /* 0: long (struct _EXCEPTION_POINTERS *) */
  5,    /* 1: long (struct HWND__ *, unsigned int, unsigned int, long) */
  12,    /* 2: unsigned long (union _LARGE_INTEGER, union _LARGE_INTEGER, union _LARGE_INTEGER, union _LARGE_INTEGER, unsigned long, unsigned long, void *, void *, void *) */
  24,    /* 3: unsigned long (void *) */
  28,    /* 4: int (struct HWND__ *, long) */
  33,    /* 5: int (struct HMONITOR__ *, struct HDC__ *, struct tagRECT *, long) */
  40,    /* 6: int (const struct tagLOGFONTA *, const struct tagTEXTMETRICA *, unsigned long, long) */
  47,    /* 7: void (void *) */
  51,    /* 8: int (struct _RTL_RUN_ONCE *, void *, void **) */
  58,    /* 9: void (struct tagHELPINFO *) */
  63,    /* 10: void (void *, struct _MIB_IPINTERFACE_ROW *, enum _MIB_NOTIFICATION_TYPE) */
  69,    /* 11: void (unsigned long, unsigned long, struct _OVERLAPPED *) */
  76,    /* 12: void (void *, unsigned char) */
  81,    /* 13: int (struct HWND__ *, unsigned int, long, long) */
  88,    /* 14: int (unsigned long) */
  92,    /* 15: void (struct HWND__ *, unsigned int, unsigned int, unsigned long) */
  99,    /* 16: void (void *, unsigned long, unsigned long) */
  105,    /* 17: void (unsigned long, unsigned long, struct _OVERLAPPED *, unsigned long) */
  113,    /* 18: int (struct _exception *) */
  118,    /* 19: void (void *) */
  122,    /* 20: void (void) */
  125,    /* 21: void (const unsigned short *, const unsigned short *, const unsigned short *, unsigned int, unsigned int) */
  133,    /* 22: int (void) */
  136,    /* 23: void (void *, unsigned long, void *) */
  142,    /* 24: int (const void *, const void *) */
  147,    /* 25: int (void *, const void *, const void *) */
  153,    /* 26: void (int) */
};
static const struct wow_field { u8 kind; u16 o32, o64, n; } wow_fields[]={      /* kind: 0 n bytes, 1 n numbers as wide as an address, 2 a function (wow_cbs[n]), 3 the structure's size */
  {1,0,0,1},{1,0,0,1},{1,4,8,1},{1,0,0,1},{0,4,8,60},{1,0,0,1},{0,4,8,12},{1,16,24,1},{1,0,0,1},{0,4,8,12},{1,16,24,1},{1,0,0,1},
  {1,4,8,1},{0,8,16,8},{1,16,24,1},{3,0,0,4},{1,4,8,1},{1,8,16,1},{0,12,24,4},{1,16,32,1},{0,20,40,4},{1,24,48,1},{2,28,56,1},{1,32,64,1},
  {3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,12},{1,28,48,1},{2,32,56,1},{1,36,64,1},{1,40,72,1},{1,44,80,1},{0,48,88,12},{0,0,0,4},
  {1,4,8,1},{1,8,16,1},{0,12,24,4},{1,0,0,1},{1,4,8,1},{0,8,16,4},{0,0,0,8},{1,8,8,1},{0,12,16,4},{0,0,0,20},{1,20,24,1},{0,0,0,8},
  {1,8,8,1},{3,0,0,4},{1,4,8,1},{0,8,16,4},{0,0,0,12},{1,12,16,1},{1,16,24,1},{3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,36},
  {1,52,72,1},{1,56,80,1},{1,60,88,1},{1,64,96,1},{1,0,0,1},{1,4,8,1},{0,8,16,8},{3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,36},
  {1,52,72,1},{1,56,80,1},{1,60,88,1},{1,64,96,1},{1,0,0,1},{0,4,8,4},{1,0,0,1},{0,4,8,8},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,0,0,1},
  {0,4,8,4},{1,8,16,1},{1,12,24,1},{0,16,32,12},{3,0,0,4},{1,4,8,1},{0,8,16,12},{0,0,0,16},{1,16,16,1},{1,20,24,1},{1,24,32,1},{1,28,40,1},
  {0,0,0,8},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{1,28,48,1},{1,32,56,1},{1,36,64,1},{1,40,72,1},{0,44,80,96},{1,140,176,1},
  {0,144,184,16},{1,160,200,1},{1,164,208,1},{0,168,216,16},{1,184,232,1},{0,188,240,4},{0,192,248,28},{1,220,280,1},{0,224,288,4},{0,228,296,130},{0,360,428,8},{1,368,440,1},
  {3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},{1,16,32,1},{1,20,40,1},{1,24,48,1},{0,28,56,8},{0,0,0,4},{2,4,8,1},{0,8,16,8},{1,16,24,1},
  {1,20,32,1},{1,24,40,1},{1,28,48,1},{1,32,56,1},{1,36,64,1},{3,0,0,4},{0,4,4,4},{2,8,8,1},{0,12,16,8},{1,20,24,1},{1,24,32,1},{1,28,40,1},
  {1,32,48,1},{1,36,56,1},{1,40,64,1},{1,44,72,1},{3,0,0,4},{0,4,4,4},{2,8,8,1},{0,12,16,8},{1,20,24,1},{1,24,32,1},{1,28,40,1},{1,32,48,1},
  {1,36,56,1},{1,40,64,1},{1,44,72,1},{0,0,0,4},{2,4,8,1},{0,8,16,8},{1,16,24,1},{1,20,32,1},{1,24,40,1},{1,28,48,1},{1,32,56,1},{1,36,64,1},
  {0,0,0,72},{1,72,72,1},{3,0,0,4},{0,4,4,16},{1,20,24,1},{1,24,32,1},{1,28,40,1},{1,32,48,1},{1,36,56,1},{0,40,64,4},{1,44,72,1},{3,0,0,4},
  {0,4,4,16},{1,20,24,1},{1,24,32,1},{1,28,40,1},{1,32,48,1},{1,36,56,1},{0,40,64,4},{1,44,72,1},{0,0,0,8},{1,8,8,1},{1,12,16,1},{1,16,24,1},
  {0,20,32,16},{3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},{1,16,32,1},{0,20,40,8},{1,28,48,1},{0,32,56,4},{1,36,64,1},{0,40,72,4},{1,44,80,1},
  {1,48,88,1},{0,52,96,8},{1,60,104,1},{1,64,112,1},{2,68,120,1},{1,72,128,1},{1,76,136,1},{0,80,144,8},{3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},
  {1,16,32,1},{0,20,40,8},{1,28,48,1},{0,32,56,4},{1,36,64,1},{0,40,72,4},{1,44,80,1},{1,48,88,1},{0,52,96,8},{1,60,104,1},{1,64,112,1},{2,68,120,1},
  {1,72,128,1},{1,76,136,1},{0,80,144,8},{0,0,0,71},{0,72,72,124},{1,196,200,1},{1,200,208,1},{1,204,216,1},{1,208,224,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},
  {0,12,24,4},{0,0,0,8},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{1,28,48,1},{0,0,0,4},{1,4,8,1},{1,0,0,1},{1,0,0,1},
  {1,0,0,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{1,28,48,1},{1,32,56,1},{1,36,64,1},{3,0,0,4},
  {0,4,4,8},{1,12,16,1},{1,16,24,1},{0,20,32,8},{3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},{1,16,32,1},{0,20,40,4},{1,24,48,1},{1,28,56,1},
  {2,32,64,9},{0,36,72,4},{1,0,0,1},{0,4,8,12},{1,0,0,1},{1,4,8,1},{1,0,0,1},{1,4,8,1},{3,0,0,4},{0,4,4,8},{1,12,16,1},{0,16,24,280},
  {3,0,0,4},{0,4,4,8},{1,12,16,1},{0,16,24,540},{0,0,0,8},{1,8,8,1},{1,12,16,1},{0,16,24,4},{1,20,32,15},{0,0,0,4},{1,4,8,1},{3,0,0,4},
  {1,4,8,1},{0,8,16,24},{1,32,40,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,4},{2,20,40,13},{1,24,48,1},{0,28,56,4},{1,0,0,1},
  {1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,4},{2,20,40,13},{1,24,48,1},{0,28,56,4},{1,0,0,1},{0,4,8,4},{1,8,16,1},{1,12,24,1},{0,16,32,2},
  {0,18,36,4},{1,22,40,1},{1,26,48,1},{1,0,0,1},{0,4,8,4},{1,8,16,1},{1,12,24,1},{0,16,32,2},{0,18,36,4},{1,22,40,1},{1,26,48,1},{1,0,0,1},
  {0,4,8,348},{1,0,0,1},{0,4,8,688},{3,0,0,4},{1,4,8,1},{0,8,16,528},{0,0,0,12},{1,12,16,1},{0,16,24,12},{1,28,40,1},{0,0,0,12},{1,12,16,1},
  {0,16,24,12},{1,28,40,1},{3,0,0,4},{0,4,4,12},{1,16,16,1},{0,20,24,4},{1,24,32,1},{0,0,0,8},{1,8,8,1},{0,12,16,8},{1,20,24,1},{3,0,0,4},
  {0,4,4,20},{1,24,24,1},{3,0,0,4},{0,4,4,20},{1,24,24,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},
  {0,28,48,4},{1,32,56,1},{1,36,64,1},{1,40,72,1},{1,44,80,1},{0,48,88,4},{1,52,96,1},{1,56,104,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{1,12,16,1},
  {1,16,24,1},{1,20,32,1},{1,24,40,1},{0,28,48,4},{1,32,56,1},{1,36,64,1},{1,40,72,1},{1,44,80,1},{0,48,88,4},{1,52,96,1},{1,56,104,1},{3,0,0,4},
  {1,4,8,1},{0,8,16,12},{1,20,32,1},{0,24,40,480},{1,504,520,1},{3,0,0,4},{1,4,8,1},{0,8,16,20},{3,0,0,4},{1,4,8,1},{0,8,16,12},{1,20,32,1},
  {0,24,40,928},{1,952,968,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{0,12,16,4},{0,0,0,8},{1,8,8,1},{1,12,16,1},{0,0,0,16},{1,0,0,1},{1,4,8,1},
  {0,8,16,4},{1,12,24,1},{0,16,32,12},{0,0,0,4},{0,4,16,386},{0,390,4,4},{1,396,8,1},{0,0,0,4},{1,4,8,64},{0,0,0,4},{1,4,8,1},{0,8,16,24},
  {1,0,0,1},{1,4,8,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{0,0,0,16},{1,16,16,1},{1,20,24,1},{1,24,32,1},{1,28,40,1},{1,0,0,1},{1,4,8,1},
  {0,8,16,4},{1,12,24,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{1,16,32,1},{1,20,40,1},{1,24,48,1},{1,28,56,1},{1,32,64,1},{1,36,72,1},
  {0,40,80,8},{1,48,88,1},{1,52,96,1},{1,56,104,1},{1,60,112,1},{1,64,120,1},{1,68,128,1},{1,72,136,1},{1,76,144,1},{1,0,0,1},{0,4,8,8},{1,12,16,1},
  {0,16,24,8},{1,24,32,1},{1,28,40,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,20},{1,36,56,1},{1,40,64,1},{0,44,72,4},{1,0,0,1},
  {1,4,8,1},{0,8,16,20},{0,0,0,48},{1,48,48,1},{0,0,0,20},{1,20,24,1},{1,24,32,1},{0,28,40,16},{1,44,56,1},{0,0,0,20},{1,20,24,1},{0,0,0,12},
  {1,12,16,1},{1,16,24,1},{0,0,0,8},{1,8,8,1},{0,12,16,4},{1,16,24,1},{0,20,32,4},{1,24,40,1},{0,28,48,4},{1,0,0,1},{0,4,8,4},{1,8,16,1},
  {1,0,0,1},{1,4,8,1},{0,8,16,4},{1,0,0,1},{1,4,8,1},{1,8,16,1},{0,12,24,20},{1,32,48,1},
};
static const struct { u16 s32, s64, first, n; } wow_structs[]={
  {4,8,0,1},    /* 0: struct _RTL_SRWLOCK */
  {8,16,1,2},    /* 1: struct _EXCEPTION_POINTERS */
  {64,72,3,2},    /* 2: struct tagPAINTSTRUCT */
  {20,32,5,3},    /* 3: struct _TRUSTEE_W */
  {20,32,8,3},    /* 4: struct _TRUSTEE_A */
  {20,32,11,4},    /* 5: struct _OVERLAPPED */
  {36,72,15,9},    /* 6: struct tagCHOOSECOLORA */
  {60,104,24,11},    /* 7: struct tagCHOOSEFONTA */
  {16,32,35,4},    /* 8: struct _COSERVERINFO */
  {12,24,39,3},    /* 9: struct tagMULTI_QI */
  {16,24,42,3},    /* 10: struct tagSOLE_AUTHENTICATION_SERVICE */
  {24,32,45,2},    /* 11: struct tagBITMAP */
  {12,16,47,2},    /* 12: struct tagLOGBRUSH */
  {12,24,49,3},    /* 13: struct _SECURITY_ATTRIBUTES */
  {20,32,52,3},    /* 14: struct _ICONINFO */
  {68,104,55,9},    /* 15: struct _STARTUPINFOA */
  {16,24,64,3},    /* 16: struct _PROCESS_INFORMATION */
  {68,104,67,9},    /* 17: struct _STARTUPINFOW */
  {8,16,76,2},    /* 18: struct _SID_AND_ATTRIBUTES */
  {24,40,78,5},    /* 19: struct _RTL_CRITICAL_SECTION */
  {28,48,83,5},    /* 20: struct tagMSG */
  {20,32,88,3},    /* 21: FLASHWINFO */
  {32,48,91,5},    /* 22: struct addrinfoW */
  {376,448,96,24},    /* 23: struct _IP_ADAPTER_ADDRESSES_LH */
  {36,64,120,8},    /* 24: struct tagGCP_RESULTSW */
  {40,72,128,9},    /* 25: struct tagWNDCLASSA */
  {48,80,137,11},    /* 26: struct tagWNDCLASSEXA */
  {48,80,148,11},    /* 27: struct tagWNDCLASSEXW */
  {40,72,159,9},    /* 28: struct tagWNDCLASSW */
  {76,80,168,2},    /* 29: struct _SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX */
  {48,80,170,9},    /* 30: struct tagMENUITEMINFOA */
  {48,80,179,9},    /* 31: struct tagMENUITEMINFOW */
  {36,48,188,5},    /* 32: struct _SYSTEM_INFO */
  {88,152,193,19},    /* 33: struct tagOFNA */
  {88,152,212,19},    /* 34: struct tagOFNW */
  {212,232,231,6},    /* 35: struct _OUTLINETEXTMETRICA */
  {16,32,237,4},    /* 36: struct _OVERLAPPED_ENTRY */
  {32,56,241,7},    /* 37: struct _MEMORYSTATUS */
  {8,16,248,2},    /* 38: struct ip_option_information */
  {4,8,250,1},    /* 39: struct _RTL_RUN_ONCE */
  {4,8,251,1},    /* 40: struct _RTL_CONDITION_VARIABLE */
  {4,16,252,1},    /* 41: struct _SINGLE_LIST_ENTRY */
  {40,72,253,10},    /* 42: struct _PROCESS_MEMORY_COUNTERS */
  {28,40,263,5},    /* 43: struct tagHELPINFO */
  {40,80,268,10},    /* 44: struct tagMSGBOXPARAMSW */
  {16,24,278,2},    /* 45: struct _KEY_VALUE_ENTRY */
  {8,16,280,2},    /* 46: struct _IO_STATUS_BLOCK */
  {8,16,282,2},    /* 47: struct _WIN32_MEMORY_RANGE_ENTRY */
  {296,304,284,4},    /* 48: struct tagPROCESSENTRY32 */
  {556,568,288,4},    /* 49: struct tagPROCESSENTRY32W */
  {80,152,292,5},    /* 50: struct _EXCEPTION_RECORD */
  {8,16,297,2},    /* 51: struct _UNICODE_STRING */
  {36,48,299,4},    /* 52: struct _AppBarData */
  {32,64,303,8},    /* 53: struct _browseinfoA */
  {32,64,311,8},    /* 54: struct _browseinfoW */
  {30,56,319,8},    /* 55: struct _SHFILEOPSTRUCTA */
  {30,56,327,8},    /* 56: struct _SHFILEOPSTRUCTW */
  {352,360,335,2},    /* 57: struct _SHFILEINFOA */
  {692,696,337,2},    /* 58: struct _SHFILEINFOW */
  {536,544,339,3},    /* 59: struct _SHSTOCKICONINFO */
  {32,48,342,4},    /* 60: struct _EXPLICIT_ACCESS_A */
  {32,48,346,4},    /* 61: struct _EXPLICIT_ACCESS_W */
  {28,40,350,5},    /* 62: struct tagMENUINFO */
  {24,32,355,4},    /* 63: struct _REASON_CONTEXT */
  {28,32,359,3},    /* 64: struct _SP_DEVINFO_DATA */
  {28,32,362,3},    /* 65: struct _SP_DEVICE_INTERFACE_DATA */
  {60,112,365,15},    /* 66: struct _SHELLEXECUTEINFOA */
  {60,112,380,15},    /* 67: struct _SHELLEXECUTEINFOW */
  {508,528,395,6},    /* 68: struct _NOTIFYICONDATAA */
  {28,40,401,3},    /* 69: struct _NOTIFYICONIDENTIFIER */
  {956,976,404,6},    /* 70: struct _NOTIFYICONDATAW */
  {16,24,410,4},    /* 71: struct tagTRACKMOUSEEVENT */
  {16,24,414,3},    /* 72: struct tagVARIANT */
  {16,16,417,1},    /* 73: struct MEM_EXTENDED_PARAMETER */
  {28,48,418,5},    /* 74: struct _MEMORY_BASIC_INFORMATION */
  {400,408,423,4},    /* 75: struct WSAData */
  {260,520,427,2},    /* 76: struct fd_set */
  {32,40,429,3},    /* 77: struct _exception */
  {8,16,432,2},    /* 78: struct localeinfo_struct */
  {12,24,434,3},    /* 79: struct _onexit_table_t */
  {32,48,437,5},    /* 80: struct addrinfo */
  {16,32,442,4},    /* 81: struct hostent */
  {80,152,446,19},    /* 82: struct lconv */
  {32,48,465,6},    /* 83: struct wavehdr_tag */
  {48,80,471,8},    /* 84: struct tagCREATESTRUCTW */
  {28,40,479,3},    /* 85: struct tagWINDOWPOS */
  {52,56,482,2},    /* 86: struct tagNCCALCSIZE_PARAMS */
  {48,64,484,5},    /* 87: struct tagDRAWITEMSTRUCT */
  {24,32,489,2},    /* 88: struct tagMEASUREITEMSTRUCT */
  {20,32,491,3},    /* 89: struct tagDELETEITEMSTRUCT */
  {32,56,494,7},    /* 90: struct tagCOMPAREITEMSTRUCT */
  {12,24,501,3},    /* 91: struct tagCOPYDATASTRUCT */
  {12,24,504,3},    /* 92: struct tagNMHDR */
  {36,56,507,5},    /* 93: struct tagMDICREATESTRUCTW */
};
enum {WS_RTL_SRWLOCK=0,WS_EXCEPTION_POINTERS=1,WS_tagPAINTSTRUCT=2,WS_TRUSTEE_W=3,WS_TRUSTEE_A=4,WS_OVERLAPPED=5,WS_tagCHOOSECOLORA=6,WS_tagCHOOSEFONTA=7,WS_COSERVERINFO=8,WS_tagMULTI_QI=9,WS_tagSOLE_AUTHENTICATION_SERVICE=10,WS_tagBITMAP=11,WS_tagLOGBRUSH=12,WS_SECURITY_ATTRIBUTES=13,WS_ICONINFO=14,WS_STARTUPINFOA=15,WS_PROCESS_INFORMATION=16,WS_STARTUPINFOW=17,WS_SID_AND_ATTRIBUTES=18,WS_RTL_CRITICAL_SECTION=19,WS_tagMSG=20,WS_FLASHWINFO=21,WS_addrinfoW=22,WS_IP_ADAPTER_ADDRESSES_LH=23,WS_tagGCP_RESULTSW=24,WS_tagWNDCLASSA=25,WS_tagWNDCLASSEXA=26,WS_tagWNDCLASSEXW=27,WS_tagWNDCLASSW=28,WS_SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX=29,WS_tagMENUITEMINFOA=30,WS_tagMENUITEMINFOW=31,WS_SYSTEM_INFO=32,WS_tagOFNA=33,WS_tagOFNW=34,WS_OUTLINETEXTMETRICA=35,WS_OVERLAPPED_ENTRY=36,WS_MEMORYSTATUS=37,WS_ip_option_information=38,WS_RTL_RUN_ONCE=39,WS_RTL_CONDITION_VARIABLE=40,WS_SINGLE_LIST_ENTRY=41,WS_PROCESS_MEMORY_COUNTERS=42,WS_tagHELPINFO=43,WS_tagMSGBOXPARAMSW=44,WS_KEY_VALUE_ENTRY=45,WS_IO_STATUS_BLOCK=46,WS_WIN32_MEMORY_RANGE_ENTRY=47,WS_tagPROCESSENTRY32=48,WS_tagPROCESSENTRY32W=49,WS_EXCEPTION_RECORD=50,WS_UNICODE_STRING=51,WS_AppBarData=52,WS_browseinfoA=53,WS_browseinfoW=54,WS_SHFILEOPSTRUCTA=55,WS_SHFILEOPSTRUCTW=56,WS_SHFILEINFOA=57,WS_SHFILEINFOW=58,WS_SHSTOCKICONINFO=59,WS_EXPLICIT_ACCESS_A=60,WS_EXPLICIT_ACCESS_W=61,WS_tagMENUINFO=62,WS_REASON_CONTEXT=63,WS_SP_DEVINFO_DATA=64,WS_SP_DEVICE_INTERFACE_DATA=65,WS_SHELLEXECUTEINFOA=66,WS_SHELLEXECUTEINFOW=67,WS_NOTIFYICONDATAA=68,WS_NOTIFYICONIDENTIFIER=69,WS_NOTIFYICONDATAW=70,WS_tagTRACKMOUSEEVENT=71,WS_tagVARIANT=72,WS_MEM_EXTENDED_PARAMETER=73,WS_MEMORY_BASIC_INFORMATION=74,WS_WSAData=75,WS_fd_set=76,WS_exception=77,WS_localeinfo_struct=78,WS_onexit_table_t=79,WS_addrinfo=80,WS_hostent=81,WS_lconv=82,WS_wavehdr_tag=83,WS_tagCREATESTRUCTW=84,WS_tagWINDOWPOS=85,WS_tagNCCALCSIZE_PARAMS=86,WS_tagDRAWITEMSTRUCT=87,WS_tagMEASUREITEMSTRUCT=88,WS_tagDELETEITEMSTRUCT=89,WS_tagCOMPAREITEMSTRUCT=90,WS_tagCOPYDATASTRUCT=91,WS_tagNMHDR=92,WS_tagMDICREATESTRUCTW=93};
static const struct { u8 n; const char *names; } wow_pops[]={      /* functions that Willows does not have: words of arguments, names */
  {0,
   " AllocConsole AllowForegroundActivation AnyLinkedFonts AnyPopup BaseAttachCompleteThunk BaseDumpAppcompatCache BaseDumpAppcompatCacheWorker BaseFlushAppcompatCache "
   "BaseFlushAppcompatCacheWorker BaseInitAppcompatCacheSupport BaseInitAppcompatCacheSupportWorker BaseIsAppcompatInfrastructureDisabled "
   "BaseIsAppcompatInfrastructureDisabledWorker BaseWriteErrorElevationRequiredEvent BufferedPaintInit BufferedPaintUnInit CM_Apply_PowerScheme CM_Get_Version "
   "CM_Request_Eject_PC CanUserWritePwrScheme CancelShutdown CeipIsOptedIn CheckAllowDecryptedRemoteDestinationPolicy CheckDBCSEnabledExt ClientThreadSetup "
   "CloseLsaPerformanceData CloseProfileUserMapping CoAddRefServerProcess CoBuildVersion CoFreeAllLibraries CoGetCurrentProcess CoHandlePriorityEventsFromMessagePump "
   "CoImpersonateClient CoReleaseServerProcess CoResumeClassObjects CoRevertToSelf CoRevokeMallocSpy CoSuspendClassObjects CoTestCancel CommDlgExtendedError "
   "ConvertFiberToThread CountClipboardFormats CreateDirectoryJunctionsForSystem CreateSocketHandle CreateThreadpoolCleanupGroup CreateTimerQueue CredProfileLoaded "
   "CredProfileUnloaded CtxInitUser32 D3DKMTCheckExclusiveOwnership D3DKMTVailConnect D3DKMTVailDisconnect DAD_DragLeave DdQueryVisRgnUniqueness DevicePowerClose "
   "DisableProcessWindowsGhosting DllCanUnloadNow DllRegisterServer DllUnregisterServer DoConnectoidsExist DoSoundConnect DoSoundDisconnect DwmCreatedBitmapRemotingOutput "
   "DwmFlush DwmGetRemoteSessionOcclusionEvent DwmGetRemoteSessionOcclusionState DwmKernelShutdown DwmKernelStartup DwmStopRedirection DwmpEnableDDASupport "
   "EnableOneCoreTransformMode EndMenu EngCreateClip EngCreateSemaphore FlushProcessWriteBuffers ForceNexusLookup GdiAddInitialFonts GdiCurrentProcessSplWow64 GdiEntry13 "
   "GdiGetBatchLimit GdiInitSpool GdiIsTrackingEnabled GdiIsUMPDSandboxingEnabled GdiLoadType1Fonts GdiProcessSetup GdiQueryTable GdiSupportsFontChangeEvent "
   "GdipCreateHalftonePalette GetActiveProcessorGroupCount GetAdapterOrderMap GetClipboardSequenceNumber GetClipboardViewer GetComPlusPackageInstallStatus "
   "GetConsoleAliasExesLengthA GetConsoleAliasExesLengthW GetConsoleInputWaitHandle GetCurrentPackageVirtualizationContext GetCurrentThreadCompartmentId GetCursor "
   "GetDefaultCompartmentId GetEUDCTimeStamp GetEnabledXStateFeatures GetErrorMode GetInputDesktop GetInputState GetKBCodePage GetLargePageMinimum GetMUILanguage "
   "GetMaximumProcessorGroupCount GetMenuCheckMarkDimensions GetNumberOfConsoleFonts GetOpenClipboardWindow GetProgmanWindow GetShellChangeNotifyWindow GetShellWindow "
   "GetSystemDEPPolicy GetSystemDefaultUILanguage GetTaskmanWindow GetThemeAppProperties GetThreadDpiHostingBehavior GetThreadEnabledXStateFeatures GetThreadErrorMode "
   "GetUnpredictedMessagePos GetUrlmonThreadNotificationHwnd GetWPAOACSupportLevel IEGetUserPrivateNamespaceName I_CryptAllocTls I_ScIsSecurityProcess Icmp6CreateFile "
   "ImageList_EndDrag ImmCreateContext InSendMessage InitDManipHook InitNetworkAddressControl InitSecurityInterfaceA InitSecurityInterfaceW "
   "InternetClearAllPerSiteCookieDecisions IsAppThemed IsCompositionActive IsInternetESCEnabled IsMouseInPointerEnabled IsOneCoreTransformMode IsProcess16Bit "
   "IsProcessDPIAware IsProcessRestricted IsProfilesEnabled IsPwrHibernateAllowed IsPwrShutdownAllowed IsPwrSuspendAllowed IsQueueAttached IsSETEnabled "
   "IsSystemResumeAutomatic IsThemeActive IsTimeZoneRedirectionEnabled IsUserAdmin IsWow64Message LoadAppInitDlls LoadLocalFonts LoadRemoteFonts LoadUrlCacheContent "
   "LockWorkStation LpkGetEditControl LpkPresent LsaConfigureAutoLogonCredentials MITGetCursorUpdateHandle MLFreeLibrary ModerncoreGdiInit MyFree NetpDbgPrint "
   "NetpLocalTimeZoneOffset NetpReleasePrivilege NetpUpgradePreNT5JoinInfo NlsGetCacheUpdateCount OACleanup OaBuildVersion OaEnablePerUserTLibRegistration OleBuildVersion "
   "OleFlushClipboard OpenProfileUserMapping OpenState PerfClose PowerApplyPowerRequestOverride PowerCleanupOverrides PowerCustomizePlatformPowerSettings "
   "PowerDeterminePlatformRole PowerInternalRestoreDefaultPowerSchemes PowerReapplyActiveScheme PowerReplaceDefaultPowerSchemes PowerRestoreDefaultPowerSchemes "
   "ProcessIdleTasks QueryBSDRWindow QueryFontAssocStatus RegDisablePredefinedCache RegDisablePredefinedCacheEx RegisterDManipHook ReleaseDwmHitTestWaiters "
   "ResetUrlmonLanguageData RsopLoggingEnabled SHFlushSFCache SHGetCurColorRes SHLoadNonloadedIconOverlayIdentifiers SHReleaseThreadRef SHUpdateRecycleBinIcon "
   "ScriptApplyDigitSubstitution ScriptBreak ScriptCPtoX ScriptGetCMap ScriptGetFontProperties ScriptGetLogicalWidths ScriptGetProperties ScriptItemize ScriptShape "
   "ScriptTextOut ScriptXtoCP SeciFreeCallContext SetFileApisToANSI SetFileApisToOEM SetLastConsoleEventActive SetProcessDPIAware SetupCancelTemporarySourceList SetupCloseLog "
   "SetupDiApplyPowerScheme SetupGetNonInteractiveMode SetupGetThreadLogToken SetupOpenFileQueue SetupOpenMasterInf SetupWriteTextLog SetupWriteTextLogError "
   "SfmDxReportPendingBindingsToDwm SheGetCurDrive ShellMessageBoxA ShellMessageBoxW SignalRedirectionStartComplete SoundSentry SpoolerInit Sysprep_Generalize_Power "
   "TermsrvAppInstallMode UnregisterApplicationRecoveryCallback UnregisterApplicationRestart UnregisterConsoleIME UnregisterMessagePumpHook UnregisterSessionPort "
   "UnregisterUserApiHook UnregisterWebPlatformPermanentSecurityManager UpdateDCOMSettings UrlCacheReloadSettings UrlCacheServer UrlZonesDetach UrlmonCleanupCurrentThread "
   "VRipOutput VTagOutput WEP WSACancelBlockingCall WSAIsBlocking WSAUnhookBlockingHook WTSGetActiveConsoleSessionId WahDisableNonIFSHandleSupport "
   "WahEnableNonIFSHandleSupport WaitForMachinePolicyForegroundProcessing WaitForRedirectionStartComplete WaitForUserPolicyForegroundProcessing WaitMessage "
   "WerUnregisterAppLocalDump WerpCleanupMessageMapping WhichPlatform WinHttpCheckPlatform auxGetNumDevs joyGetNumDevs midiInGetNumDevs midiOutGetNumDevs mixerGetNumDevs "
   "mmGetCurrentTask mmTaskYield mmsystemGetVersion pSetupAccessRunOnceNodeList pSetupDestroyRunOnceNodeList pSetupGetGlobalFlags pSetupIsLocalSystem pSetupIsUserAdmin "
   "pSetupIsUserTrustedInstaller pSetupStringTableInitialize pSetupWriteLogEntry register_icmp waveInGetNumDevs "},
  {1,
   " A_SHAInit AbortDoc AbortPath AbortPrinter AbortSystemShutdownA AbortSystemShutdownW AddAtomA AddAtomW AddClipboardFormatListener AddDllDirectory AddFontResourceA "
   "AddFontResourceW AddPrinterConnectionA AddPrinterConnectionW AddRefActCtx AddRefActCtxWorker AddSecureMemoryCacheCallback AllocateLocallyUniqueId AllowSetForegroundWindow "
   "AppCacheCloseHandle AppCacheDeleteGroup AppCacheDeleteIEGroup AppCacheFreeDownloadList AppCacheFreeGroupList AppCacheGetGroupList AppCacheGetIEGroupList "
   "ApplicationRecoveryFinished ApplicationRecoveryInProgress AreThereVisibleLogoffScripts AreThereVisibleShutdownScripts ArrangeIconicWindows AssocIsDangerous "
   "AttachScrollBars AuditEnumeratePerUserPolicy AuditFree AvRtDeleteThreadOrderingGroup AvRtLeaveThreadOrderingGroup AvRtWaitOnThreadOrderingGroup BCryptDestroyHash "
   "BCryptDestroyKey BCryptDestroySecret BCryptFreeBuffer BCryptGetFipsAlgorithmMode BCryptRegisterConfigChangeNotify BCryptSetAuditingInterface "
   "BCryptUnregisterConfigChangeNotify BCryptUnregisterProvider BRUSHOBJ_hGetColorTransform BRUSHOBJ_pvGetRbrush BRUSHOBJ_ulGetBrushColor BaseCleanupAppcompatCacheSupport "
   "BaseFreeAppCompatDataForProcessWorker BaseGetNamedObjectDirectory BaseRegCloseKey BaseRegFlushKey BaseSetLastNTError BaseThreadInitThunk BaseVerifyUnicodeString "
   "BasepCheckWebBladeHashes BasepFreeActivationContextActivationBlock BasepIsProcessAllowed BasepReleaseAppXContext BasepReleaseSxsCreateProcessUtilityStruct "
   "BeginDeferWindowPos BeginPanningFeedback BeginPath BlockInput BringWindowToTop BufferedPaintStopAllAnimations CLIPOBJ_ppoGetPath CMP_Init_Detection "
   "CMP_UnregisterNotification CMP_WaitNoPendingInstallEvents CMP_WaitServicesAvailable CM_Disconnect_Machine CM_Free_Log_Conf_Handle CM_Free_Res_Des_Handle "
   "CM_Free_Resource_Conflict_Handle CM_Get_Version_Ex CM_Is_Dock_Station_Present CM_Is_Version_Available CM_Request_Eject_PC_Ex CM_RestoreAll_DefaultPowerSchemes "
   "CM_Run_Detection CORPolicyProvider CPNatfwtDeregisterProviderInstance CPNatfwtDestroyProviderInstance CallbackMayRunLong CancelDC CancelDeviceWakeupRequest "
   "CancelIPChangeNotify CancelIfTimestampConfigChange CancelOverlappedAccess CancelThreadpoolIo CertAddRefServerOcspResponse CertAddRefServerOcspResponseContext "
   "CertAlgIdToOID CertDeleteCRLFromStore CertDeleteCTLFromStore CertDeleteCertificateFromStore CertDuplicateCRLContext CertDuplicateCTLContext CertDuplicateCertificateChain "
   "CertDuplicateCertificateContext CertDuplicateStore CertFreeCRLContext CertFreeCTLContext CertFreeCertificateChain CertFreeCertificateChainEngine "
   "CertFreeCertificateChainList CertFreeCertificateContext CertFreeServerOcspResponseContext CertOIDToAlgId CertResyncCertificateChainEngine CharUpperNoDBCSW "
   "CheckBannedOneCoreTransformApi CheckDesktopByThreadId CheckElevationEnabled CheckForReadOnlyResourceFilter CheckProcessSession CheckXForestLogon ChooseColorW ChooseFontW "
   "ClearCustData ClipCursor CloseCodeAuthzLevel CloseCompartment CloseConsoleHandle CloseEncryptedFileRaw CloseEnhMetaFile CloseEventLog CloseFigure CloseGestureInfoHandle "
   "CloseGetIPPhysicalInterfaceForDestination CloseIoRing CloseMetaFile ClosePackageInfo ClosePrinter ClosePseudoConsole CloseServiceHandle CloseState CloseThemeData "
   "CloseThreadWaitChainSession CloseThreadpool CloseThreadpoolCleanupGroup CloseThreadpoolIo CloseThreadpoolTimer CloseThreadpoolWait CloseThreadpoolWork "
   "CloseTouchInputHandle CloseWindow CmdBatNotification CoAllowUnmarshalerCLSID CoDisableCallCancellation CoDisconnectContext CoEnableCallCancellation CoFileTimeNow "
   "CoFreeLibrary CoGetCallerTID CoGetContextToken CoGetCurrentLogicalThreadId CoGetProcessIdentifier CoGetState CoInternetGetMobileBrowserAppCompatMode "
   "CoInternetGetMobileBrowserForceDesktopMode CoInternetSetMobileBrowserAppCompatMode CoInternetSetMobileBrowserForceDesktopMode CoInvalidateRemoteMachineBindings "
   "CoIsHandlerConnected CoIsOle1Class CoPopServiceDomain CoPushServiceDomain CoQueryReleaseObject CoRegisterActivationFilter CoRegisterMallocSpy CoRegisterSurrogate "
   "CoReleaseMarshalData CoRetireServer CoRevokeClassObject CoSetCancelObject CoSetMessageDispatcher CoSetState CoUnloadingWOW CoVrfCheckThreadState CoVrfGetThreadState "
   "CoVrfReleaseThreadState ComPs_NdrDllCanUnloadNow ConsoleIMERoutine ConvertDefaultLocale ConvertNLSDayOfWeekToWin32DayOfWeek ConvertThreadToFiber CreateActCtxA "
   "CreateActCtxW CreateActCtxWWorker CreateAntiMoniker CreateAnycastIpAddressEntry CreateColorSpaceA CreateColorSpaceW CreateCompartment CreateDataAdviseHolder "
   "CreateDirectoryJunctionsForUserProfile CreateErrorInfo CreateFontIndirectExA CreateFontIndirectExW CreateHalftonePalette CreateIpForwardEntry CreateIpForwardEntry2 "
   "CreateIpNetEntry CreateIpNetEntry2 CreateMRUListW CreateMemoryResourceNotification CreateMetaFileA CreateMetaFileW CreateOleAdviseHolder CreatePropertySheetPage "
   "CreatePropertySheetPageA CreatePropertySheetPageW CreateThreadpool CreateUnicastIpAddressEntry CreateWindowIndirect CredFree CredIsMarshaledCredentialA "
   "CredIsMarshaledCredentialW CredpDecodeCredential CredpEncodeCredential CryptCloseAsyncHandle CryptDestroyHash CryptDestroyKey CryptFindLocalizedName CryptMemAlloc "
   "CryptMemFree CryptMsgClose CryptMsgDuplicate CryptObjectLocatorFree CryptObjectLocatorGetContent CryptObjectLocatorGetUpdated CryptObjectLocatorIsChanged "
   "CryptSIPAddProvider CryptSIPRemoveProvider CryptUnregisterOIDInfo CtfImmGetCompatibleKeyboardLayout CtfImmIsGuidMapEnable CtfImmLastEnabledWndDestroy "
   "CtfImmRestoreToolbarWnd CtfImmSetAppCompatFlags CtfImmSetCiceroStartInThread CtrlRoutine D3DKMTAbandonSwapChain D3DKMTAcquireKeyedMutex D3DKMTAcquireKeyedMutex2 "
   "D3DKMTAcquireSwapChain D3DKMTAddSurfaceToSwapChain D3DKMTAdjustFullscreenGamma D3DKMTCacheHybridQueryValue D3DKMTChangeVideoMemoryReservation D3DKMTCheckMonitorPowerState "
   "D3DKMTCheckMultiPlaneOverlaySupport D3DKMTCheckMultiPlaneOverlaySupport2 D3DKMTCheckMultiPlaneOverlaySupport3 D3DKMTCheckOcclusion D3DKMTCheckSharedResourceAccess "
   "D3DKMTCheckVidPnExclusiveOwnership D3DKMTCloseAdapter D3DKMTConfigureSharedResource D3DKMTCreateAllocation D3DKMTCreateAllocation2 D3DKMTCreateBundleObject "
   "D3DKMTCreateContext D3DKMTCreateContextVirtual D3DKMTCreateDCFromMemory D3DKMTCreateDevice D3DKMTCreateHwContext D3DKMTCreateHwQueue D3DKMTCreateKeyedMutex "
   "D3DKMTCreateKeyedMutex2 D3DKMTCreateOutputDupl D3DKMTCreateOverlay D3DKMTCreatePagingQueue D3DKMTCreateProtectedSession D3DKMTCreateSwapChain "
   "D3DKMTCreateSynchronizationObject D3DKMTCreateSynchronizationObject2 D3DKMTCreateTrackedWorkload D3DKMTDDisplayEnum D3DKMTDestroyAllocation D3DKMTDestroyAllocation2 "
   "D3DKMTDestroyContext D3DKMTDestroyDCFromMemory D3DKMTDestroyDevice D3DKMTDestroyHwContext D3DKMTDestroyHwQueue D3DKMTDestroyKeyedMutex D3DKMTDestroyOutputDupl "
   "D3DKMTDestroyOverlay D3DKMTDestroyPagingQueue D3DKMTDestroyProtectedSession D3DKMTDestroySynchronizationObject D3DKMTDestroyTrackedWorkload D3DKMTDispMgrCreate "
   "D3DKMTDispMgrOperation D3DKMTDispMgrSourceOperation D3DKMTDispMgrTargetOperation D3DKMTDisplayPortOperation D3DKMTDuplicateHandle D3DKMTEnumAdapters D3DKMTEnumAdapters2 "
   "D3DKMTEnumAdapters3 D3DKMTEscape D3DKMTEvict D3DKMTExtractBundleObject D3DKMTFlipOverlay D3DKMTFlushHeapTransitions D3DKMTFreeGpuVirtualAddress "
   "D3DKMTGetAllocationPriority D3DKMTGetAvailableTrackedWorkloadIndex D3DKMTGetCachedHybridQueryValue D3DKMTGetContextInProcessSchedulingPriority "
   "D3DKMTGetContextSchedulingPriority D3DKMTGetDWMVerticalBlankEvent D3DKMTGetDeviceState D3DKMTGetDisplayModeList D3DKMTGetMemoryBudgetTarget D3DKMTGetMultiPlaneOverlayCaps "
   "D3DKMTGetMultisampleMethodList D3DKMTGetOverlayState D3DKMTGetPostCompositionCaps D3DKMTGetPresentHistory D3DKMTGetProcessDeviceRemovalSupport D3DKMTGetProcessList "
   "D3DKMTGetProcessSchedulingPriorityBand D3DKMTGetResourcePresentPrivateDriverData D3DKMTGetRuntimeData D3DKMTGetScanLine D3DKMTGetSetSwapChainMetadata "
   "D3DKMTGetSharedPrimaryHandle D3DKMTGetSharedResourceAdapterLuid D3DKMTGetTrackedWorkloadStatistics D3DKMTGetYieldPercentage D3DKMTInvalidateActiveVidPn "
   "D3DKMTInvalidateCache D3DKMTLock D3DKMTLock2 D3DKMTMakeResident D3DKMTMapGpuVirtualAddress D3DKMTMarkDeviceAsError D3DKMTNetDispQueryMiracastDisplayDeviceSupport "
   "D3DKMTNetDispStartMiracastDisplayDeviceEx D3DKMTOfferAllocations D3DKMTOpenAdapterFromDeviceName D3DKMTOpenAdapterFromGdiDisplayName D3DKMTOpenAdapterFromHdc "
   "D3DKMTOpenAdapterFromLuid D3DKMTOpenBundleObjectNtHandleFromName D3DKMTOpenKeyedMutex D3DKMTOpenKeyedMutex2 D3DKMTOpenKeyedMutexFromNtHandle D3DKMTOpenNtHandleFromName "
   "D3DKMTOpenProtectedSessionFromNtHandle D3DKMTOpenResource D3DKMTOpenResource2 D3DKMTOpenResourceFromNtHandle D3DKMTOpenSwapChain D3DKMTOpenSyncObjectFromNtHandle "
   "D3DKMTOpenSyncObjectFromNtHandle2 D3DKMTOpenSyncObjectNtHandleFromName D3DKMTOpenSynchronizationObject D3DKMTOutputDuplGetFrameInfo D3DKMTOutputDuplGetMetaData "
   "D3DKMTOutputDuplGetPointerShapeData D3DKMTOutputDuplPresent D3DKMTOutputDuplPresentToHwQueue D3DKMTOutputDuplReleaseFrame D3DKMTPinDirectFlipResources D3DKMTPinResources "
   "D3DKMTPollDisplayChildren D3DKMTPresent D3DKMTPresentMultiPlaneOverlay D3DKMTPresentMultiPlaneOverlay2 D3DKMTPresentMultiPlaneOverlay3 D3DKMTPresentRedirected "
   "D3DKMTQueryAdapterInfo D3DKMTQueryAllocationResidency D3DKMTQueryClockCalibration D3DKMTQueryFSEBlock D3DKMTQueryProcessOfferInfo "
   "D3DKMTQueryProtectedSessionInfoFromNtHandle D3DKMTQueryProtectedSessionStatus D3DKMTQueryRemoteVidPnSourceFromGdiDisplayName D3DKMTQueryResourceInfo "
   "D3DKMTQueryResourceInfoFromNtHandle D3DKMTQueryStatistics D3DKMTQueryVidPnExclusiveOwnership D3DKMTQueryVideoMemoryInfo D3DKMTReclaimAllocations D3DKMTReclaimAllocations2 "
   "D3DKMTRegisterTrimNotification D3DKMTRegisterVailProcess D3DKMTReleaseKeyedMutex D3DKMTReleaseKeyedMutex2 D3DKMTReleaseProcessVidPnSourceOwners D3DKMTReleaseSwapChain "
   "D3DKMTRemoveSurfaceFromSwapChain D3DKMTRender D3DKMTReserveGpuVirtualAddress D3DKMTResetTrackedWorkloadStatistics D3DKMTSetAllocationPriority "
   "D3DKMTSetContextInProcessSchedulingPriority D3DKMTSetContextSchedulingPriority D3DKMTSetDisplayMode D3DKMTSetDisplayPrivateDriverFormat D3DKMTSetDodIndirectSwapchain "
   "D3DKMTSetFSEBlock D3DKMTSetGammaRamp D3DKMTSetHwProtectionTeardownRecovery D3DKMTSetMemoryBudgetTarget D3DKMTSetMonitorColorSpaceTransform "
   "D3DKMTSetProcessDeviceRemovalSupport D3DKMTSetProcessSchedulingPriorityBand D3DKMTSetQueuedLimit D3DKMTSetStablePowerState D3DKMTSetStereoEnabled "
   "D3DKMTSetSyncRefreshCountWaitTarget D3DKMTSetVidPnSourceHwProtection D3DKMTSetVidPnSourceOwner D3DKMTSetVidPnSourceOwner1 D3DKMTSetVidPnSourceOwner2 "
   "D3DKMTSetYieldPercentage D3DKMTSharedPrimaryLockNotification D3DKMTSharedPrimaryUnLockNotification D3DKMTSignalSynchronizationObject D3DKMTSignalSynchronizationObject2 "
   "D3DKMTSignalSynchronizationObjectFromCpu D3DKMTSignalSynchronizationObjectFromGpu D3DKMTSignalSynchronizationObjectFromGpu2 D3DKMTSubmitCommand "
   "D3DKMTSubmitCommandToHwQueue D3DKMTSubmitPresentBltToHwQueue D3DKMTSubmitPresentToHwQueue D3DKMTSubmitSignalSyncObjectsToHwQueue D3DKMTSubmitWaitForSyncObjectsToHwQueue "
   "D3DKMTTrimProcessCommitment D3DKMTUnOrderedPresentSwapChain D3DKMTUnlock D3DKMTUnlock2 D3DKMTUnpinDirectFlipResources D3DKMTUnpinResources "
   "D3DKMTUnregisterTrimNotification D3DKMTUpdateAllocationProperty D3DKMTUpdateGpuVirtualAddress D3DKMTUpdateOverlay D3DKMTUpdateTrackedWorkload D3DKMTWaitForIdle "
   "D3DKMTWaitForSynchronizationObject D3DKMTWaitForSynchronizationObject2 D3DKMTWaitForSynchronizationObjectFromCpu D3DKMTWaitForSynchronizationObjectFromGpu "
   "D3DKMTWaitForVerticalBlankEvent D3DKMTWaitForVerticalBlankEvent2 DAD_ShowDragImage DDCCISaveCurrentSettings DPA_Create DPA_DeleteAllPtrs DPA_Destroy DPA_GetSize DSA_Clone "
   "DSA_DeleteAllItems DSA_Destroy DSA_GetSize DavDeleteConnection DavFlushFile DdeDisconnect DdeDisconnectList DdeFreeDataHandle DdeGetLastError DdeImpersonateClient "
   "DdeReconnect DdeUnaccessData DdeUninitialize DeactivatePackageVirtualizationContext DebugActiveProcess DebugActiveProcessStop DebugBreakProcess DebugSetProcessKillOnExit "
   "DecodeSystemPointer DeleteAnycastIpAddressEntry DeleteAppContainerProfile DeleteAtom DeleteBoundaryDescriptor DeleteColorSpace DeleteCompartment DeleteEnhMetaFile "
   "DeleteFiber DeleteIPAddress DeleteIpForwardEntry DeleteIpForwardEntry2 DeleteIpNetEntry DeleteIpNetEntry2 DeleteMetaFile DeletePrinter DeletePrinterConnectionA "
   "DeletePrinterConnectionW DeletePrinterIC DeletePwrScheme DeleteSecurityContext DeleteSecurityPackageA DeleteSecurityPackageW DeleteService DeleteSynchronizationBarrier "
   "DeleteTimerQueue DeleteUnicastIpAddressEntry DeleteUrlCacheEntry DeleteUrlCacheEntryA DeleteUrlCacheEntryW DeleteVolumeMountPointA DeleteVolumeMountPointW "
   "DeleteWpadCacheForNetworks DeregisterEventSource DeregisterShellHookWindow DestroyCursor DestroyEnvironmentBlock DestroyOPMProtectedOutput DestroyPhysicalMonitorInternal "
   "DestroyPrivateObjectSecurity DestroyPropertySheetPage DestroyReasons DestroySyntheticPointerDevice DetachScrollBars DevQueryPrintEx DevicePowerOpen DisableThreadProfiling "
   "DisassociateCurrentThreadFromCallback DisplayConfigSetDeviceInfo DisplayExitWindowsWarnings DllGetVersion DoesUserHavePrivilege DragFinish DriveType DrvGetModuleHandle "
   "DsGetDcCloseW DsRoleFreeMemory DsRoleServerSaveStateForUpgrade DsValidateSubnetNameA DsValidateSubnetNameW DwmAttachMilContent DwmDetachMilContent DwmEnableComposition "
   "DwmEnableMMCSS DwmInvalidateIconicBitmaps DwmIsCompositionEnabled DwmLockScreenUpdates DwmUnregisterThumbnail DwmpDxgiIsThreadDesktopComposited DwmpFreeSecurityDescriptor "
   "ElfCloseEventLog ElfDeregisterEventSource ElfFlushEventLog EmptyWorkingSet EnableEUDC EnableMouseInPointer EnableNonClientDpiScaling EnableSessionForMMCSS EnableTheming "
   "EncodeSystemPointer EncryptFileA EncryptFileW EndDeferWindowPos EndDoc EndDocPrinter EndFormPage EndPage EndPagePrinter EndPath EngAcquireSemaphore EngCheckAbort "
   "EngDeleteClip EngDeletePalette EngDeletePath EngDeleteSemaphore EngDeleteSurface EngFreeModule EngGetDriverName EngGetPrinterDataFileName EngLoadModule EngLockSurface "
   "EngMarkBandingSurface EngQueryLocalTime EngReleaseSemaphore EngUnlockSurface EnterCriticalPolicySection EnterReaderModeHelper EnumClipboardFormats EventAccessRemove "
   "ExpungeConsoleCommandHistoryA ExpungeConsoleCommandHistoryW FONTOBJ_pfdg FONTOBJ_pifi FONTOBJ_pxoGetXform FatalExit FillPath FindAtomA FindAtomW "
   "FindCloseChangeNotification FindClosePrinterChangeNotification FindCloseUrlCache FindNextChangeNotification FindP3PPolicySymbol FindTextA FindTextW FindVolumeClose "
   "FindVolumeMountPointClose FixSlashesAndColonW FlattenPath FlsGetValue2 FlushEfsCache FlushIpNetTable FlushIpPathTable FontIsLinked ForceSyncFgPolicy FreeAddrInfoEx "
   "FreeAddrInfoExW FreeContextBuffer FreeCredentialsHandle FreeDnsSettings FreeEncryptedFileKeyInfo FreeEncryptedFileMetadata FreeEncryptionCertificateHashList FreeGPOListA "
   "FreeGPOListW FreeInterfaceDnsSettings FreeMRUList FreeMemoryJobObject FreeP3PObject FreePrintPropertyValue FreePrinterNotifyInfo FreeResource FreeVirtualBuffer "
   "GdiCleanCacheDC GdiConvertAndCheckDC GdiConvertBitmap GdiConvertBrush GdiConvertDC GdiConvertEnhMetaFile GdiConvertFont GdiConvertMetaFilePict GdiConvertPalette "
   "GdiConvertRegion GdiConvertToDevmodeW GdiCreateLocalEnhMetaFile GdiCreateLocalMetaFilePict GdiDeleteLocalDC GdiDeleteSpoolFileHandle GdiEndDocEMF GdiGetBitmapBitsSize "
   "GdiGetCodePage GdiGetDC GdiGetLocalBrush GdiGetLocalDC GdiGetLocalFont GdiGetPageCount GdiInitializeLanguagePack GdiIsMetaFileDC GdiIsMetaPrintDC GdiIsPlayMetafileDC "
   "GdiIsScreenDC GdiReleaseDC GdiReleaseLocalDC GdiSetAttrs GdiSetBatchLimit GdiSetLastError GdiStartPageEMF GdiSwapBuffers GdiTrackHCreate GdiTrackHDelete GdiValidateHandle "
   "GdipAlloc GdipClearPathMarkers GdipClosePathFigure GdipClosePathFigures GdipCreateImageAttributes GdipCreateMatrix GdipCreateRegion GdipDeleteBrush GdipDeleteCachedBitmap "
   "GdipDeleteCustomLineCap GdipDeleteFont GdipDeleteFontFamily GdipDeleteGraphics GdipDeleteMatrix GdipDeletePath GdipDeletePathIter GdipDeletePen "
   "GdipDeletePrivateFontCollection GdipDeleteRegion GdipDeleteStringFormat GdipDisposeImage GdipDisposeImageAttributes GdipFree GdipGetGenericFontFamilyMonospace "
   "GdipGetGenericFontFamilySansSerif GdipGetGenericFontFamilySerif GdipImageForceValidation GdipInvertMatrix GdipNewInstalledFontCollection GdipNewPrivateFontCollection "
   "GdipPathIterRewind GdipResetClip GdipResetLineTransform GdipResetPageTransform GdipResetPath GdipResetPathGradientTransform GdipResetPenTransform "
   "GdipResetTextureTransform GdipResetWorldTransform GdipReversePath GdipSetEmpty GdipSetInfinite GdipSetPathMarker GdipStartPathFigure GdipStringFormatGetGenericDefault "
   "GdipStringFormatGetGenericTypographic GdiplusNotificationHook GdiplusNotificationUnhook GdiplusShutdown GetActiveProcessorCount GetActivePwrScheme GetAddSitesFileUrl "
   "GetAddrInfoExCancel GetAddrInfoExOverlappedResult GetAnycastIpAddressEntry GetAppCompatFlags2 GetArcDirection GetAutoRotationState GetBitmapAttributes "
   "GetBitmapDpiScaleValue GetBrushAttributes GetBufferedPaintDC GetBufferedPaintTargetDC GetCIMSSM GetCaretPos GetClipCursor GetColorSpace GetConsoleAliasesLengthA "
   "GetConsoleAliasesLengthW GetConsoleCommandHistoryLengthA GetConsoleCommandHistoryLengthW GetConsoleDisplayMode GetConsoleHistoryInfo GetConsoleKeyboardLayoutNameA "
   "GetConsoleKeyboardLayoutNameW GetConsoleSelectionInfo GetConvertStg GetCurrentActCtx GetCurrentActCtxWorker GetCurrentHwProfileA GetCurrentHwProfileW "
   "GetCurrentInputMessageSource GetCurrentProcessorNumberEx GetCursorInfo GetDCBrushColor GetDCDpiScaleValue GetDCPenColor GetDialogControlDpiChangeBehavior "
   "GetDialogDpiChangeBehavior GetDisplayAutoRotationPreferences GetDnsSettings GetDocumentBitStg GetDpiAwarenessContextForProcess GetDpiFromDpiAwarenessContext "
   "GetDriverModuleHandle GetEUDCTimeStampExW GetEnhMetaFileA GetEnhMetaFileW GetFirmwareType GetFontAssocStatus GetFontLanguageInfo GetFriendlyIfIndex GetGraphicsMode "
   "GetHFONT GetHandleContext GetHookInterface GetIDNFlagsForUri GetIcmpStatistics GetIfEntry GetIfStackTable GetIfTable2 GetInterfaceCompartmentId GetInvertedIfStackTable "
   "GetIpForwardEntry2 GetIpInterfaceEntry GetIpNetEntry2 GetIpPathEntry GetIpStatistics GetJobCompartmentId GetKeyboardLayoutCP GetKeyboardLayoutNameA GetKeyboardLayoutNameW "
   "GetKeyboardType GetLargestConsoleWindowSize GetLastActivePopup GetLastInputInfo GetListBoxInfo GetMagnificationDesktopColorEffect GetMagnificationDesktopSamplingMode "
   "GetMapMode GetMaximumProcessorCount GetMemoryErrorHandlingCapabilities GetMenuContextHelpId GetMetaFileA GetMetaFileW GetMulticastIpAddressEntry GetMultipleTrusteeA "
   "GetMultipleTrusteeOperationA GetMultipleTrusteeOperationW GetMultipleTrusteeW GetNetworkConnectivityHint GetNextVDMCommand GetNumaHighestNodeNumber "
   "GetNumberOfConsoleMouseButtons GetNumberOfInterfaces GetP3PRequestStatus GetPhysicalCursorPos GetPixelFormat GetPolyFillMode GetPrintExecutionData GetProcessDefaultLayout "
   "GetProcessHandleFromHwnd GetProcessUserModeExceptionPolicy GetProcessVersion GetProfileType GetPropertyName GetPwrCapabilities GetSendMessageReceiver "
   "GetSessionCompartmentId GetSiteSidFromToken GetSiteSidFromUrl GetSpoolFileHandle GetSystemDpiForProcess GetSystemPaletteUse GetTapeStatus GetTcpStatistics GetTeredoPort "
   "GetTextCharacterExtra GetTextCharset GetTopLevelWindow GetTopWindow GetTraceLoggerHandle GetTrusteeFormA GetTrusteeFormW GetTrusteeNameA GetTrusteeNameW GetTrusteeTypeA "
   "GetTrusteeTypeW GetUdpStatistics GetUnicastIpAddressEntry GetUserGeoID GetVarConversionLocaleSetting GetWinStationInfo GetWindowContextHelpId GetWindowDpiAwarenessContext "
   "GetWindowDpiHostingBehavior GetWindowTheme GhostWindowFromHungWindow GlobalAddAtomA GlobalAddAtomW GlobalCompact GlobalDeleteAtom GlobalFindAtomA GlobalFindAtomW "
   "GlobalFix GlobalFlags GlobalHandle GlobalSize GlobalUnWire GlobalUnfix GlobalWire Heap32Next HeapDestroy HeapLock HeapUnlock HlinkGoBack HlinkGoForward "
   "HttpCloseDependencyHandle HttpIndicatePageLoadComplete HttpPushClose HungWindowFromGhostWindow IEInstallScope ILClone ILCloneFirst ILCreateFromPath ILFindLastID ILGetNext "
   "ILGetSize ILRemoveLastID IMPQueryIMEA IMPQueryIMEW IStream_Reset IUnknown_AtomicRelease IUnknown_HasFocusIO I_BrowserResetNetlogonState I_BrowserResetStatistics "
   "I_CryptAddRefLruEntry I_CryptAllocTlsEx I_CryptDetachTls I_CryptDisableLruOfEntries I_CryptEnumMatchingLruEntries I_CryptGetAsn1Decoder I_CryptGetAsn1Encoder "
   "I_CryptGetDefaultCryptProv I_CryptGetLruEntryData I_CryptGetLruEntryIdentifier I_CryptGetOssGlobal I_CryptGetTls I_CryptReleaseLruEntry I_CryptUninstallAsn1Module "
   "I_CryptUninstallOssGlobal I_CryptUnregisterSmartCardStore I_NetDfsIsThisADomainName ImageList_DestroyShared ImageList_DragLeave ImageList_DragShowNolock "
   "ImageList_DrawIndirect ImageList_Duplicate ImageList_GetBkColor ImageList_GetFlags ImageList_Read ImmActivateLayout ImmCreateIMCC ImmDestroyContext ImmDestroyIMCC "
   "ImmDestroySoftKeyboard ImmDisableIME ImmDisableIme ImmDisableTextFrameService ImmFreeLayout ImmGenerateMessage ImmGetAppCompatFlags ImmGetDefaultIMEWnd "
   "ImmGetIMCCLockCount ImmGetIMCCSize ImmGetIMCLockCount ImmGetOpenStatus ImmGetVirtualKey ImmIMPQueryIMEA ImmIMPQueryIMEW ImmIsIME ImmLoadIME ImmLockClientImc ImmLockIMC "
   "ImmLockIMCC ImmLockImeDpi ImmPutImeMenuItemsIntoMappedFile ImmUnlockClientImc ImmUnlockIMC ImmUnlockIMCC ImmUnlockImeDpi ImmWINNLSGetEnableStatus ImmWINNLSGetIMEHotkey "
   "ImpersonateAnonymousToken ImpersonateLoggedOnUser ImpersonateNamedPipeClient ImpersonateSecurityContext ImportCookieFileA ImportCookieFileW InSendMessageEx InitAtomTable "
   "InitMUILanguage InitializeCompartmentEntry InitializeFlatSB InitializeIpForwardEntry InitializeIpInterfaceEntry InitializeLpkHooks InitializeProcessForWsWatch "
   "InitializeUnicastIpAddressEntry InitializeWin32EntryTable InstallApplication InstallELAMCertificateInfo InternalCreateIpForwardEntry InternalCreateIpNetEntry "
   "InternalDeleteIpForwardEntry InternalDeleteIpNetEntry InternalDeleteObject InternalIcmpCreateFileEx InternalSetIfEntry InternalSetIpForwardEntry InternalSetIpNetEntry "
   "InternalSetIpStats InternalSetTcpEntry InternalSetTeredoPort InternetAttemptConnect InternetAutodialHangup InternetFreeProxyInfoList InternetInitializeAutoProxyDll "
   "InternetUnlockRequestFile IpReleaseAddress IpRenewAddress IsAdminOverrideActive IsAsyncMoniker IsBadCodePtr IsCharAlphaNumericA IsCharAlphaNumericW IsCharAlphaW "
   "IsCharLowerA IsCharLowerW IsCharSpaceA IsCharSpaceW IsCharUpperA IsCharUpperW IsClipboardFormatAvailable IsDBCSLeadByte IsDWORDProperty IsEnclaveTypeSupported IsGUIThread "
   "IsHungAppWindow IsImmersiveProcess IsInDesktopWindowBand IsLFNDrive IsLFNDriveA IsLFNDriveW IsLoggingEnabledA IsLoggingEnabledW IsNativeVhdBoot IsNetDrive "
   "IsServerSideWindow IsStringProperty IsThemeDialogTextureEnabled IsThreadMessageQueueAttached IsThreadTSFEventAware IsThreadpoolTimerSet IsTokenRestricted IsTokenUntrusted "
   "IsTopLevelWindow IsUserCetAvailableInEnvironment IsValidIid IsValidInterface IsValidLocaleName IsWinEventHookInstalled IsWindowArranged IsWindowInDestroy "
   "IsWindowRedirectedForPrint IsWindowUnicode K32EmptyWorkingSet K32InitializeProcessForWsWatch LeaveCriticalPolicySection LoadCursorFromFileA LoadCursorFromFileW "
   "LocalCompact LocalFlags LocalHandle LocalLock LocalSize LocalUnlock LockServiceDatabase LockSetForegroundWindow LockWindowStation LockWindowUpdate LpkInitialize "
   "LsaClearAuditLog LsaClose LsaConnectUntrusted LsaDelete LsaDeregisterLogonProcess LsaDisableUserArso LsaEnableUserArso LsaFreeReturnBuffer LsaGetDeviceRegistrationInfo "
   "LsaIsUserArsoAllowed LsaNtStatusToWinError LsaProfileDeleted LsaValidateProcUniqueLuid MB_GetString MD4Final MD4Init MD5Final MD5Init MITSetLastInputRecipient "
   "MITSynthesizeTouchInput MakeDragList MakeThreadTSFEventAware MessageBoxIndirectA ModerncoreDeleteDC MyMalloc NeedCurrentDirectoryForExePathA "
   "NeedCurrentDirectoryForExePathW NetApiBufferFree NetRegisterDomainNameChangeNotification NetRplClose NetUnregisterDomainNameChangeNotification "
   "NetValidatePasswordPolicyFree Netbios NetpAllocStrFromWStr NetpAllocWStrFromStr NetpAllocWStrFromWStr NetpApiStatusToNtStatus NetpCleanFtinfoContext NetpCloseConfigData "
   "NetpCopyFtinfoContext NetpDeleteSecurityObject NetpEventlogClose NetpGetComputerName NetpGetDomainName NetpInitFtinfoContext NetpIsUncComputerNameValid NetpNetBiosReset "
   "NetpNetBiosStatusToApiStatus NetpNtStatusToApiStatus NetpParmsUserPropertyFree NetpStoreIntialDcRecord NetpTStrArrayEntryCount NotifyBootConfigStatus OOBEComplete "
   "OemKeyScan OleCreatePropertyFrameIndirect OleCreatePropertyFrameIndirectExt OleDestroyMenuDescriptor OleGetClipboard OleIsCurrentClipboard OleIsRunning "
   "OleQueryCreateFromData OleQueryLinkFromData OleRun OleSetClipboard OpenIcon OpenLsaPerformanceData OpenTraceA OpenTraceW OperationEnd OperationStart PATHOBJ_vEnumStart "
   "PFXIsPFXBlob PageSetupDlgA PageSetupDlgW PaintDesktop PathAddBackslashA PathFindNextComponentA PathFindNextComponentW PathGetArgsA PathGetArgsW PathGetCharTypeA "
   "PathGetCharTypeW PathGetDriveNumberA PathGetDriveNumberW PathGetShortPath PathIsDirectoryEmptyA PathIsDirectoryEmptyW PathIsExe PathIsFileSpecA PathIsFileSpecW "
   "PathIsLFNFileSpecA PathIsLFNFileSpecW PathIsNetworkPathA PathIsNetworkPathW PathIsRootA PathIsRootW PathIsUNCA PathIsUNCServerA PathIsUNCServerShareA "
   "PathIsUNCServerShareW PathIsUNCServerW PathIsUNCW PathIsURLA PathIsURLW PathMakePrettyA PathMakePrettyW PathMakeSystemFolderA PathMakeSystemFolderW PathParseIconLocationA "
   "PathParseIconLocationW PathQualify PathQuoteSpacesA PathQuoteSpacesW PathRemoveArgsA PathRemoveArgsW PathRemoveBackslashA PathRemoveBackslashW PathRemoveBlanksA "
   "PathRemoveBlanksW PathRemoveExtensionA PathSkipRootA PathSkipRootW PathStripToRootA PathStripToRootW PathToRegion PathUndecorateA PathUndecorateW PathUnmakeSystemFolderA "
   "PathUnmakeSystemFolderW PathUnquoteSpacesA PathUnquoteSpacesW PerfCloseQueryHandle PerfOpen PerfRegCloseKey PerfStopProvider PnpRepairWindowsProtectedDriver "
   "PowerCanRestoreIndividualDefaultPowerScheme PowerClearUserAwayPrediction PowerCloseEnvironmentalMonitor PowerCloseLimitsMitigation PowerCloseLimitsPolicy "
   "PowerCreateRequest PowerDeterminePlatformRoleEx PowerGetActualOverlayScheme PowerGetEffectiveOverlayScheme PowerGetUserAwayMinPredictionConfidence "
   "PowerInternalRestoreIndividualDefaultPowerScheme PowerReportLimitsEvent PowerReportThermalEvent PowerRestoreIndividualDefaultPowerScheme PowerSetActiveOverlayScheme "
   "PowerSetAlsBrightnessOffset PowerSetBrightnessAndTransitionTimes PowerSettingUnregisterNotification PowerUnregisterFromEffectivePowerModeNotifications "
   "PowerUnregisterSuspendResumeNotification PrintDlgA PrintDlgExA PrintDlgExW PrintDlgW PrivateRegisterICSProc PropSysAllocString PropSysFreeString PropVariantClear "
   "PropertySheet PropertySheetA PropertySheetW PssWalkMarkerFree PssWalkMarkerRewind PssWalkMarkerSeekToBeginning QueryIoRingCapabilities QuerySendMessage "
   "QueryWindows31FilesMigration QuirkIsEnabledWorker RIMObserveNextInput RIMOnPnpNotification RIMRemoveInputObserver RIMSetTestModeStatus RIMUnregisterForInput "
   "RaiseInvalid16BitExeError ReadGlobalPwrPolicy ReasonCodeNeedsBugID ReasonCodeNeedsComment RecordShutdownReason RefreshPolicy RegDisableReflectionKey "
   "RegEnableReflectionKey RegisterBadMemoryNotification RegisterClassNameW RegisterConsoleOS2 RegisterMessagePumpHook RegisterServicesProcess RegisterSessionPort "
   "RegisterShellHookWindow RegisterTasklist RegisterUserApiHook RegisterWaitForInputIdle RegisterWebPlatformPermanentSecurityManager RegisterWowBaseHandlers RegisterWowExec "
   "ReleaseActCtx ReleaseActCtxWorker ReleaseBindInfo ReleasePackageVirtualizationContext ReleasePseudoConsole ReleaseStgMedium RemoveClipboardFormatListener "
   "RemoveDllDirectory RemoveFontMemResourceEx RemoveFontResourceA RemoveFontResourceW RemoveInjectionDevice RemoveSecureMemoryCacheCallback RemoveThreadTSFEventAwareness "
   "RemoveTraceCallback RemoveVisualIdentifier ReplaceTextA ReplaceTextW ReplyMessage RequestDeviceWakeup RequestWakeupLatency ResolveDesktopForWOW RestoreLastError "
   "RestrictHTTP2 RevertSecurityContext RevokeDragDrop RtlCaptureContext SHAlloc SHBrowseForFolder SHChangeNotification_Unlock SHChangeNotifyDeregister "
   "SHChangeNotifyRegisterThread SHCreateProcessAsUserW SHCreateQueryCancelAutoPlayMoniker SHCreateShellPalette SHDestroyPropSheetExtArray SHFileOperation SHFree "
   "SHFreeDataBlockList SHFreeNameMappings SHGetDesktopFolder SHGetInstanceExplorer SHGetMalloc SHGetThreadRef SHHandleUpdateImage SHIsLowMemoryMachine SHLoadInProc "
   "SHPinDllOfCLSID SHQueryUserNotificationState SHRegCloseUSKey SHRegDuplicateHKey SHRegisterClassW SHRemoveDefaultDialogFont SHRemoveLocalizedName SHResolveLibrary "
   "SHRestricted SHSetInstanceExplorer SHSetThreadRef SHSimpleIDListFromPath SHStripMneumonicA SHStripMneumonicW SHUnlockShared STROBJ_dwGetCodePage STROBJ_vEnumStart "
   "SafeArrayAllocData SafeArrayDestroy SafeArrayDestroyData SafeArrayDestroyDescriptor SafeArrayGetDim SafeArrayGetElemsize SafeArrayLock SafeArrayUnaccessData "
   "SafeArrayUnlock SaferCloseLevel ScriptFreeCache ScriptStringFree ScriptStringValidate ScriptString_pLogAttr ScriptString_pSize ScriptString_pcOutChars SecpFreeMemory "
   "SetCaretBlinkTime SetClientTimeZoneInformation SetClipboardViewer SetComPlusPackageInstallStatus SetComputerNameA SetComputerNameW SetConsoleActiveScreenBuffer "
   "SetConsoleCommandHistoryMode SetConsoleHistoryInfo SetConsoleIcon SetConsoleInputExeNameA SetConsoleInputExeNameW SetConsoleMenuClose SetConsoleOS2OemFormat "
   "SetConsoleTitleW SetCurrentThreadCompartmentId SetCurrentThreadCompartmentScope SetDebugErrorLevel SetDefaultPrinterA SetDefaultPrinterW SetDeskWallpaper "
   "SetDesktopColorTransform SetDisplayAutoRotationPreferences SetDllDirectoryA SetDllDirectoryW SetDnsSettings SetDoubleClickTime SetDynamicTimeZoneInformation "
   "SetEnvironmentStringsA SetEnvironmentStringsW SetFontEnumeration SetHandleCount SetIfEntry SetImmersiveBackgroundWindow SetIpForwardEntry SetIpForwardEntry2 "
   "SetIpInterfaceEntry SetIpNetEntry SetIpNetEntry2 SetIpStatistics SetIpTTL SetLocalTime SetLogonNotifyWindow SetMagnificationDesktopColorEffect "
   "SetMagnificationDesktopMagnifierOffsetsDWMUpdated SetMagnificationDesktopSamplingMode SetMessageExtraInfo SetMessageQueue SetMetaRgn SetProcessDEPPolicy "
   "SetProcessDpiAwarenessInternal SetProcessRestrictionExemption SetProcessUserModeExceptionPolicy SetProgmanWindow SetSearchPathMode SetShellChangeNotifyWindow "
   "SetShellWindow SetSystemTime SetTaskmanWindow SetTcpEntry SetTermsrvAppInstallMode SetThemeAppProperties SetThreadDpiHostingBehavior SetThreadExecutionState "
   "SetTimeZoneInformation SetUnicastIpAddressEntry SetUserFileEncryptionKey SetUserGeoID SetUserGeoName SetVarConversionLocaleSetting SetupCloseFileQueue SetupCloseInfFile "
   "SetupDestroyDiskSpaceList SetupDiCancelDriverInfoSearch SetupDiDestroyClassImageList SetupDiGetClassImageList SetupGetFieldCount SetupInitDefaultQueueCallback "
   "SetupOpenLog SetupQueueCopyIndirectA SetupQueueCopyIndirectW SetupSetNonInteractiveMode SetupSetPlatformPathOverrideA SetupSetPlatformPathOverrideW "
   "SetupTermDefaultQueueCallback SetupTerminateFileLog SheChangeDirA SheChangeDirExA SheChangeDirExW SheChangeDirW SheGetPathOffsetW SheRemoveQuotesA SheRemoveQuotesW "
   "SheSetCurDrive ShellExecuteEx ShouldDisplayPunycodeForUri ShouldShowIntranetWarningSecband ShowClientAuthCerts ShowStartGlass ShowSystemCursor ShutdownBlockReasonDestroy "
   "SignalFileOpen SizeBoxHwnd SkipPointerFrameMessages SoftModalMessageBox SortCloseHandle SplDriverUnloadComplete SspiDecryptAuthIdentity SspiEncryptAuthIdentity "
   "SspiFreeAuthIdentity SspiIsAuthIdentityEncrypted SspiLocalFree SspiValidateAuthIdentity SspiZeroAuthIdentity StartFormPage StartPage StartPagePrinter "
   "StartServiceCtrlDispatcherA StartServiceCtrlDispatcherW StartThreadpoolIo StgIsStorageFile StgIsStorageILockBytes StrDupA StrDupW StrToIntA StrToIntW StrokeAndFillPath "
   "StrokePath SubmitThreadpoolWork SvchostPushServiceGlobals SwapBuffers SwapMouseButton SwitchToFiber SystemFunction035 TermsrvDeleteKey TermsrvSyncUserIniFileExt "
   "TlsGetValue2 TrimVirtualBuffer UTUnRegister UnRegisterForPrintAsyncNotifications UnhookWinEvent UnhookWindowsHookEx UninitializeFlatSB UnloadKeyboardLayout "
   "UnloadNetworkFonts UnlockServiceDatabase UnlockWindowStation UnregisterBadMemoryNotification UnregisterDeviceNotification UnregisterGPNotification "
   "UnregisterPowerSettingNotification UnregisterSuspendResumeNotification UnregisterTouchWindow UnregisterWaitUntilOOBECompleted UpdateCalendarDayOfWeek "
   "UpdatePerUserSystemParameters UpdateUrlCacheContentPath UrlCacheCloseEntryHandle UrlCacheFreeEntryInfo UrlGetLocationA UrlGetLocationW UrlIsNoHistoryA UrlIsNoHistoryW "
   "UrlIsOpaqueA UrlIsOpaqueW User32InitializeImmEntryTable UserBSTR_free_inst UserBSTR_free_local UserEXCEPINFO_free_inst UserEXCEPINFO_free_local UserHWND_free_inst "
   "UserHWND_free_local UserMSG_free_inst UserMSG_free_local UserRealizePalette UserVARIANT_free_inst UserVARIANT_free_local VDMOperationStarted VerifyCatalogFile "
   "VerifyConsoleIoHandle VkKeyScanA VkKeyScanW WINNLSGetEnableStatus WINNLSGetIMEHotkey WNetClearConnections WNetCloseEnum WNetConnectionDialog1A WNetConnectionDialog1W "
   "WNetDisconnectDialog1A WNetDisconnectDialog1W WNetFMXGetPermCaps WNetGetFormatNameProc WNetGetSearchDialog WNetSupportGlobalEnum WOWAppExit WSACancelAsyncRequest "
   "WSAInstallServiceClassA WSAInstallServiceClassW WSALookupServiceEnd WSARemoveServiceClass WSASetBlockingHook WSAUnadvertiseProvider WSApSetPostRoutine "
   "WSCUnInstallNameSpace WTSCloseServer WTSFreeMemory WTSOpenServerA WTSOpenServerW WTSStopRemoteControlSession WTSUnRegisterSessionNotification WTSVirtualChannelClose "
   "WTSVirtualChannelPurgeInput WTSVirtualChannelPurgeOutput WahCloseApcHelper WahCloseHandleHelper WahCloseNotificationHandleHelper WahCreateHandleContextTable "
   "WahDestroyHandleContextTable WahNotifyAllProcesses WahOpenApcHelper WahOpenHandleHelper WahOpenNotificationHandleHelper WdtpInterfacePointer_UserFree "
   "WerRegisterAppLocalDump WerSetFlags WerSetFlagsWorker WerUnregisterAdditionalProcess WerUnregisterCustomMetadata WerUnregisterExcludedMemoryBlock WerUnregisterFile "
   "WerUnregisterFileWorker WerUnregisterMemoryBlock WerUnregisterMemoryBlockWorker WerpInitiateRemoteRecovery WerpNotifyUseStringResource WidenPath Win32DeleteFile "
   "WinHttpCloseHandle WinHttpConnectionFreeNameList WinHttpConnectionFreeProxyInfo WinHttpConnectionFreeProxyList WinHttpConnectionGetNameList WinHttpFreeProxyResult "
   "WinHttpFreeProxyResultEx WinHttpFreeProxySettings WinHttpGetDefaultProxyConfiguration WinHttpGetIEProxyConfigForCurrentUser WinHttpSetDefaultProxyConfiguration "
   "WinHttpSetProxySettingsPerUser WindowFromDC WmiCloseBlock WmiFreeBuffer Wow64DisableWow64FsRedirection Wow64EnableWow64FsRedirection Wow64RevertWow64FsRedirection "
   "Wow64SuspendThread WriteCabinetState WriteGlobalPwrPolicy WriteHitLogging WspiapiFreeAddrInfo WspiapiLegacyFreeAddrInfo WspiapiLoad WspiapiStrdup ZombifyActCtx "
   "ZombifyActCtxWorker ZonesReInit getprotobyname getprotobynumber joyConfigChanged joyReleaseCapture lstrlen mciDriverYield mciExecute mciFreeCommandResource "
   "mciGetCreatorTask mciGetDeviceIDA mciGetDeviceIDW mciGetDriverData midiInClose midiInReset midiInStart midiInStop midiOutClose midiOutReset midiStreamClose "
   "midiStreamPause midiStreamRestart midiStreamStop mixerClose mmTaskBlock mmTaskSignal pSetupCenterWindowRelativeToParent pSetupDoesUserHavePrivilege pSetupDuplicateString "
   "pSetupFree pSetupGetCurrentDriverSigningPolicy pSetupGetFileTitle pSetupGetQueueFlags pSetupGetRealSystemTime pSetupIsBiDiLocalizedSystemEx pSetupIsGuidNull "
   "pSetupMakeSurePathExists pSetupMalloc pSetupOutOfMemory pSetupSetGlobalFlags pSetupStringTableDestroy pSetupStringTableDuplicate pSetupVerifyCatalogFile "
   "pSetupVerifyQueuedCatalogs pldcGet timeKillEvent waveInClose waveInReset waveInStart waveInStop waveOutBreakLoop winmmSetDebugLevel "},
  {2,
   " A_SHAFinal ActivateActCtx ActivateActCtxWorker ActivateKeyboardLayout ActivatePackageVirtualizationContext AddFontResourceTracking AddIntegrityLabelToBoundaryDescriptor "
   "AddLocalAlternateComputerNameA AddLocalAlternateComputerNameW AddMRUStringW AddSIDToBoundaryDescriptor AddSecurityPackageA AddSecurityPackageW AddUsersToEncryptedFile "
   "AddVisualIdentifier AllocConsoleWithOptions AppCacheDuplicateHandle AppCacheFreeIESpace AppCacheFreeSpace AppCacheGetDownloadList AppCacheGetInfo AppCacheGetManifestUrl "
   "AppPolicyGetClrCompat AppPolicyGetCreateFileAccess AppPolicyGetLifecycleManagement AppPolicyGetMediaFoundationCodecLoading AppPolicyGetProcessTerminationMethod "
   "AppPolicyGetShowDeveloperDiagnostic AppPolicyGetThreadInitializationType AppPolicyGetWindowingModel AppXGetOSMaxVersionTested ApplyControlToken ApplyControlTokenA "
   "ApplyControlTokenW AreAllAccessesGranted AreAnyAccessesGranted AreShortNamesEnabled AssocCopyVerbs AuditEnumerateCategories AuditLookupCategoryGuidFromCategoryId "
   "AuditLookupCategoryIdFromCategoryGuid AuditLookupCategoryNameA AuditLookupCategoryNameW AuditLookupSubCategoryNameA AuditLookupSubCategoryNameW AuditQueryGlobalSaclA "
   "AuditQueryGlobalSaclW AuditQuerySecurity AuditSetGlobalSaclA AuditSetGlobalSaclW AuditSetSecurity AuditSetSystemPolicy AvQuerySystemResponsiveness "
   "BCryptCloseAlgorithmProvider BCryptDeleteContext BCryptEnumRegisteredProviders BCryptFinalizeKeyPair BRUSHOBJ_pvAllocRbrush BSTR_UserFree BackupEventLogA BackupEventLogW "
   "BaseFormatTimeOut BaseIsDosApplication BaseRegDeleteValue BaseRegGetVersion BaseRegUnLoadKey Basep8BitStringToDynamicUnicodeString BasepAnsiStringToDynamicUnicodeString "
   "BasepMapModuleHandle BasepPostSuccessAppXExtension BasepReportFault BeginUpdateResourceA BeginUpdateResourceW BstrFromVector BufferedPaintClear "
   "BufferedPaintRenderAnimation BuildCommDCBA BuildCommDCBW BuildImpersonateTrusteeA BuildImpersonateTrusteeW BuildTrusteeWithNameA CLIPFORMAT_UserFree CLSIDFromProgID "
   "CLSIDFromProgIDEx CMP_Report_LogOn CM_Connect_MachineA CM_Connect_MachineW CM_Create_Range_List CM_Delete_Class_Key CM_Delete_Device_Interface_KeyA "
   "CM_Delete_Device_Interface_KeyW CM_Delete_PowerScheme CM_Disable_DevNode CM_Enable_DevNode CM_Free_Log_Conf CM_Free_Range_List CM_Get_Global_State "
   "CM_Get_Resource_Conflict_Count CM_Is_Dock_Station_Present_Ex CM_Is_Version_Available_Ex CM_Query_Remove_SubTree CM_Reenumerate_DevNode CM_Register_Device_Driver "
   "CM_Remove_SubTree CM_Restore_DefaultPowerScheme CM_Run_Detection_Ex CM_Set_ActiveScheme CM_Set_HW_Prof CM_Setup_DevNode CM_Uninstall_DevNode "
   "CM_Unregister_Device_InterfaceA CM_Unregister_Device_InterfaceW CalcChildScroll CallMsgFilter CallMsgFilterA CallMsgFilterW CancelTimerQueueTimer "
   "CaptureInterfaceHardwareCrossTimestamp CascadeChildWindows CertAddEnhancedKeyUsageIdentifier CertCloseServerOcspResponse CertCloseStore CertCompareIntegerBlob "
   "CertCreateCertificateChainEngine CertEnumCRLContextProperties CertEnumCRLsInStore CertEnumCTLContextProperties CertEnumCTLsInStore CertEnumCertificateContextProperties "
   "CertEnumCertificatesInStore CertFindRDNAttr CertGetPublicKeyLength CertOpenSystemStoreA CertOpenSystemStoreW CertRemoveEnhancedKeyUsageIdentifier "
   "CertRemoveStoreFromCollection CertSetEnhancedKeyUsage CertUnregisterSystemStore CertVerifyCRLTimeValidity CertVerifyTimeValidity CertVerifyValidityNesting "
   "ChangeClipboardChain ChangeDisplaySettingsA ChangeDisplaySettingsW ChangeWindowMessageFilter CharLowerBuffA CharLowerBuffW CharToOemA CharToOemW CharUpperBuffA "
   "CheckEscapesW CheckForHiberboot CheckForReadOnlyResource CheckProcessForClipboardAccess CheckRemoteDebuggerPresent CheckWindowThreadDesktop ChoosePixelFormat ChrCmpIA "
   "ChrCmpIW ClearBitmapAttributes ClearBrushAttributes ClearEventLogA ClearEventLogW ClosePrivateNamespace CloseSpoolFileHandle CloseTrace CoAllowSetForegroundWindow "
   "CoCancelCall CoCopyProxy CoCreateFreeThreadedMarshaler CoDeactivateObject CoDisconnectObject CoFreeUnusedLibrariesEx CoGetApartmentID CoGetCallContext CoGetCallState "
   "CoGetComCatalog CoGetMalloc CoGetModuleType CoGetObjectContext CoGetPSClsid CoGetSystemSecurityPermissions CoGetTreatAsClass CoInitializeWOW CoInternetIsFeatureEnabled "
   "CoLoadLibrary CoMarshalHresult CoQueryAuthenticationServices CoReactivateObject CoRegisterChannelHook CoRegisterInitializeSpy CoRegisterMessageFilter CoRegisterPSClsid "
   "CoRegisterSurrogateEx CoRevokeInitializeSpy CoSwitchCallContext CoTreatAsClass CoUnmarshalHresult CompleteAuthToken ConnectToPrinterDlg ControlMagnification "
   "ConvertCalDateTimeToSystemTime ConvertCompartmentGuidToId ConvertCompartmentIdToGuid ConvertInterfaceAliasToLuid ConvertInterfaceGuidToLuid ConvertInterfaceLuidToIndex "
   "ConvertInterfaceNameToLuidA ConvertInterfaceNameToLuidW ConvertIpv4MaskToLength ConvertLengthToIpv4Mask ConvertStringToGuidA ConvertStringToGuidW "
   "ConvertStringToInterfacePhysicalAddress ConvertThreadToFiberEx CopyBindInfo CopyEnhMetaFileA CopyEnhMetaFileW CopyMetaFileA CopyMetaFileW CopyStgMedium CreateBindCtx "
   "CreateBoundaryDescriptorA CreateBoundaryDescriptorW CreateClassMoniker CreateDIBPatternBrush CreateDIBPatternBrushPt CreateFileMoniker CreateOPMProtectedOutput "
   "CreateObjrefMoniker CreatePackageVirtualizationContext CreatePointerMoniker CreatePrinterIC CreateTraceInstanceId CreateUrlCacheGroup CredGetSessionTypes CredIsProtectedA "
   "CredIsProtectedW CredWriteA CredWriteW CredpConvertOneCredentialSize CryptCreateAsyncHandle CryptFreeOIDFunctionAddress CryptInitOIDFunctionSet CryptMemRealloc "
   "CryptObjectLocatorRelease CryptRegisterOIDInfo CryptSIPGetCaps CryptSIPRemoveSignedDataMsg CryptSIPVerifyIndirectData CryptSetProviderA CryptSetProviderU "
   "CryptSetProviderW CtfImmGenerateMessage CtfImmGetIMEFileName CtfImmSetDefaultRemoteKeyboardLayout CtfImmTIMActivate CveEventWrite D3DKMTGetPresentQueueEvent "
   "D3DKMTGetProcessSchedulingPriorityClass D3DKMTNetDispQueryMiracastDisplayDeviceStatus D3DKMTNetDispStartMiracastDisplayDevice D3DKMTNetDispStopMiracastDisplayDevice "
   "D3DKMTSetProcessSchedulingPriorityClass D3DKMTVailPromoteCompositionSurface DAD_DragMove DAD_SetDragImage DDCCIGetCapabilitiesStringLength DDCCIGetTimingReport DPA_Clone "
   "DPA_CreateEx DPA_DeletePtr DPA_GetPtr DPA_GetPtrIndex DPA_Grow DSA_Create DSA_DeleteItem DSA_GetItemPtr DdDestroyFullscreenSprite DdNotifyFullscreenSpriteUpdate "
   "DdeAccessData DdeCmpStringHandles DdeFreeStringHandle DdeKeepStringHandle DdeQueryNextServer DeactivateActCtx DeactivateActCtxWorker DecryptFileA DecryptFileW "
   "DelayLoadFailureHook DeleteAce DeleteAppContainerProfileInternal DeleteFileTransactedA DeleteFileTransactedW DeleteFormA DeleteFormW DeleteGroup "
   "DeletePersistentTcpPortReservation DeletePersistentUdpPortReservation DeletePrinterDataA DeletePrinterDataW DeletePrinterKeyA DeletePrinterKeyW DeleteTimerQueueEx "
   "DeleteUrlCacheContainerA DeleteUrlCacheContainerW DeriveAppContainerSidFromAppContainerName DestroyDCompositionHwndTarget DevicePropertySheets DisableMediaSense "
   "DllDebugObjectRPCHook DllInstall DoEnvironmentSubstA DoEnvironmentSubstW DocumentPropertySheets DragAcceptFiles DragQueryPoint DriverStoreEnumDriverPackageA "
   "DriverStoreEnumDriverPackageW DsGetSiteNameA DsGetSiteNameW DsRoleCancel DsRoleIfmHandleFree DupWideToAnsi DuplicatePackageVirtualizationContext DwmEnableBlurBehindWindow "
   "DwmExtendFrameIntoClientArea DwmGetColorizationColor DwmGetCompositionTimingInfo DwmGetGraphicsStreamClient DwmGetGraphicsStreamTransformHint DwmQueryThumbnailSourceSize "
   "DwmSetDxFrameDuration DwmSetPresentParameters DwmShowContact DwmStartRedirection DwmTransitionOwnedWindow DwmUpdateThumbnailProperties DwmValidateWindow "
   "DwmpAllocateSecurityDescriptor DwmpDxUnbindSwapChain ElfBackupEventLogFileA ElfBackupEventLogFileW ElfChangeNotify ElfClearEventLogFileA ElfClearEventLogFileW "
   "ElfNumberOfRecords ElfOldestRecord EnableHookObject EnableProcessOptionalXStateFeatures EnableRouter EnableThemeDialogTexture EncryptionDisable EndBufferedAnimation "
   "EndBufferedPaint EndDeferWindowPosEx EndPanningFeedback EndUpdateResourceA EndUpdateResourceW EngGetCurrentCodePage EngQueryEMFInfo EnterSynchronizationBarrier "
   "EnumPageFilesA EnumPageFilesW EnumPropsA EnumPropsW EnumPwrSchemes EnumSystemCodePagesA EnumSystemCodePagesW EnumSystemLocalesA EnumWindowStationsA EnumWindowStationsW "
   "EnumWindows EnumerateSecurityPackagesA EnumerateSecurityPackagesW EscapeCommFunction EudcUnloadLinkW EventActivityIdControl EventUnregister ExcludeUpdateRgn ExitVDM "
   "ExportCookieFileA ExportCookieFileW ExtendVirtualBuffer Extract FDSA_DeleteItem FONTOBJ_cGetAllGlyphHandles FONTOBJ_pQueryGlyphAttrs FONTOBJ_pvTrueTypeFontFile "
   "FatalAppExitA FatalAppExitW FileBearsMarkOfTheWeb FileEncryptionStatusA FileEncryptionStatusW FileTimeToLocalFileTime FindFirstFreeAce FindFirstVolumeA FindFirstVolumeW "
   "FindMediaType FindNextStreamW FindWindowW FlatSB_GetScrollPos FlushIpNetTable2 FmtIdToPropStgName FreeDDElParam FreeIconList FreeLibraryWhenCallbackReturns "
   "FreePrintNamedPropertyArray FreePropVariantArray FrostCrashedWindow FtpCreateDirectoryA FtpCreateDirectoryW FtpDeleteFileA FtpDeleteFileW FtpGetFileSize "
   "FtpRemoveDirectoryA FtpRemoveDirectoryW FtpSetCurrentDirectoryA FtpSetCurrentDirectoryW GUIDFormatToGlobalPowerPolicy GUIDFormatToPowerPolicy GdiAddGlsBounds "
   "GdiArtificialDecrementDriver GdiDllInitialize GdiEndPageEMF GdiGetEntry GdiRealizationInfo GdiResetDCEMF GdiSetPixelFormat GdiSetServerAttr GdiStartDocEMF "
   "GdipBeginContainer2 GdipBitmapUnlockBits GdipCloneBrush GdipCloneCustomLineCap GdipCloneFont GdipCloneFontFamily GdipCloneImage GdipCloneImageAttributes GdipCloneMatrix "
   "GdipClonePath GdipClonePen GdipCloneRegion GdipCloneStringFormat GdipCreateBitmapFromDirectDrawSurface GdipCreateBitmapFromFile GdipCreateBitmapFromFileICM "
   "GdipCreateBitmapFromHICON GdipCreateBitmapFromStream GdipCreateBitmapFromStreamICM GdipCreateFontFromDC GdipCreateFromHDC GdipCreateFromHWND GdipCreateFromHWNDICM "
   "GdipCreateHICONFromBitmap GdipCreateMetafileFromFile GdipCreateMetafileFromStream GdipCreatePath GdipCreatePathGradientFromPath GdipCreatePathIter GdipCreateRegionHrgn "
   "GdipCreateRegionPath GdipCreateRegionRect GdipCreateRegionRectI GdipCreateSolidFill GdipEndContainer GdipFlush GdipGetAdjustableArrowCapFillState "
   "GdipGetAdjustableArrowCapHeight GdipGetAdjustableArrowCapMiddleInset GdipGetAdjustableArrowCapWidth GdipGetBrushType GdipGetClip GdipGetClipBounds GdipGetClipBoundsI "
   "GdipGetCompositingMode GdipGetCompositingQuality GdipGetCustomLineCapBaseCap GdipGetCustomLineCapBaseInset GdipGetCustomLineCapStrokeJoin GdipGetCustomLineCapType "
   "GdipGetCustomLineCapWidthScale GdipGetDC GdipGetDpiX GdipGetDpiY GdipGetFamily GdipGetFontCollectionFamilyCount GdipGetFontSize GdipGetFontStyle GdipGetFontUnit "
   "GdipGetHatchBackgroundColor GdipGetHatchForegroundColor GdipGetHatchStyle GdipGetHemfFromMetafile GdipGetImageDecodersSize GdipGetImageEncodersSize GdipGetImageFlags "
   "GdipGetImageGraphicsContext GdipGetImageHeight GdipGetImageHorizontalResolution GdipGetImagePaletteSize GdipGetImagePixelFormat GdipGetImageRawFormat GdipGetImageType "
   "GdipGetImageVerticalResolution GdipGetImageWidth GdipGetInterpolationMode GdipGetLineBlendCount GdipGetLineColors GdipGetLineGammaCorrection GdipGetLinePresetBlendCount "
   "GdipGetLineRect GdipGetLineRectI GdipGetLineTransform GdipGetLineWrapMode GdipGetMatrixElements GdipGetMetafileDownLevelRasterizationLimit GdipGetMetafileHeaderFromEmf "
   "GdipGetMetafileHeaderFromFile GdipGetMetafileHeaderFromMetafile GdipGetMetafileHeaderFromStream GdipGetNearestColor GdipGetPageScale GdipGetPageUnit GdipGetPathData "
   "GdipGetPathFillMode GdipGetPathGradientBlendCount GdipGetPathGradientCenterColor GdipGetPathGradientCenterPoint GdipGetPathGradientCenterPointI "
   "GdipGetPathGradientGammaCorrection GdipGetPathGradientPath GdipGetPathGradientPointCount GdipGetPathGradientPresetBlendCount GdipGetPathGradientRect "
   "GdipGetPathGradientRectI GdipGetPathGradientSurroundColorCount GdipGetPathGradientTransform GdipGetPathGradientWrapMode GdipGetPathLastPoint GdipGetPenBrushFill "
   "GdipGetPenColor GdipGetPenCompoundCount GdipGetPenCustomEndCap GdipGetPenCustomStartCap GdipGetPenDashCap197819 GdipGetPenDashCount GdipGetPenDashOffset "
   "GdipGetPenDashStyle GdipGetPenEndCap GdipGetPenFillType GdipGetPenLineJoin GdipGetPenMiterLimit GdipGetPenMode GdipGetPenStartCap GdipGetPenTransform GdipGetPenUnit "
   "GdipGetPenWidth GdipGetPixelOffsetMode GdipGetPointCount GdipGetPropertyCount GdipGetRegionDataSize GdipGetSmoothingMode GdipGetSolidFillColor GdipGetStringFormatAlign "
   "GdipGetStringFormatFlags GdipGetStringFormatHotkeyPrefix GdipGetStringFormatLineAlign GdipGetStringFormatMeasurableCharacterRangeCount GdipGetStringFormatTabStopCount "
   "GdipGetStringFormatTrimming GdipGetTextContrast GdipGetTextRenderingHint GdipGetTextureImage GdipGetTextureTransform GdipGetTextureWrapMode GdipGetVisibleClipBounds "
   "GdipGetVisibleClipBoundsI GdipGetWorldTransform GdipGraphicsClear GdipImageGetFrameDimensionsCount GdipImageRotateFlip GdipIsClipEmpty GdipIsMatrixIdentity "
   "GdipIsMatrixInvertible GdipIsVisibleClipEmpty GdipLoadImageFromFile GdipLoadImageFromFileICM GdipLoadImageFromStream GdipLoadImageFromStreamICM GdipPathIterGetCount "
   "GdipPathIterGetSubpathCount GdipPathIterHasCurve GdipPathIterIsValid GdipPrivateAddFontFile GdipReleaseDC GdipRemovePropertyItem GdipResetImageAttributes "
   "GdipRestoreGraphics GdipSaveAdd GdipSaveGraphics GdipSetAdjustableArrowCapFillState GdipSetAdjustableArrowCapHeight GdipSetAdjustableArrowCapMiddleInset "
   "GdipSetAdjustableArrowCapWidth GdipSetCompositingMode GdipSetCompositingQuality GdipSetCustomLineCapBaseCap GdipSetCustomLineCapBaseInset GdipSetCustomLineCapStrokeJoin "
   "GdipSetCustomLineCapWidthScale GdipSetImageAttributesCachedBackground GdipSetImageAttributesToIdentity GdipSetImagePalette GdipSetInterpolationMode "
   "GdipSetLineGammaCorrection GdipSetLineTransform GdipSetLineWrapMode GdipSetMetafileDownLevelRasterizationLimit GdipSetPageScale GdipSetPageUnit GdipSetPathFillMode "
   "GdipSetPathGradientCenterColor GdipSetPathGradientCenterPoint GdipSetPathGradientCenterPointI GdipSetPathGradientGammaCorrection GdipSetPathGradientPath "
   "GdipSetPathGradientTransform GdipSetPathGradientWrapMode GdipSetPenBrushFill GdipSetPenColor GdipSetPenCustomEndCap GdipSetPenCustomStartCap GdipSetPenDashCap197819 "
   "GdipSetPenDashOffset GdipSetPenDashStyle GdipSetPenEndCap GdipSetPenLineJoin GdipSetPenMiterLimit GdipSetPenMode GdipSetPenStartCap GdipSetPenTransform GdipSetPenUnit "
   "GdipSetPenWidth GdipSetPixelOffsetMode GdipSetPropertyItem GdipSetSmoothingMode GdipSetSolidFillColor GdipSetStringFormatAlign GdipSetStringFormatFlags "
   "GdipSetStringFormatHotkeyPrefix GdipSetStringFormatLineAlign GdipSetStringFormatTrimming GdipSetTextContrast GdipSetTextRenderingHint GdipSetTextureTransform "
   "GdipSetTextureWrapMode GdipSetWorldTransform GdipTestControl GdipTransformPath GdipTransformRegion GenerateConsoleCtrlEvent GetAcceptLanguagesA GetAcceptLanguagesW "
   "GetAdapterIndex GetAdaptersInfo GetAllUsersProfileDirectoryA GetAllUsersProfileDirectoryW GetAltMonthNames GetAnycastIpAddressTable GetAppCompatFlags "
   "GetAppContainerFolderPath GetAppContainerRegistryLocation GetAspectRatioFilterEx GetBinaryType GetBinaryTypeA GetBitmapDimensionEx GetBrushOrgEx "
   "GetBufferedPaintTargetRect GetCharWidthInfo GetClassFile GetClassURL GetClassWord GetClipboardAccessToken GetColorAdjustment GetComboBoxInfo GetCommMask "
   "GetCommModemStatus GetCommProperties GetCommTimeouts GetComponentIDFromCLSSPEC GetCompressedFileSizeA GetCompressedFileSizeW GetConsoleAliasExesA GetConsoleAliasExesW "
   "GetConsoleFontSize GetConsoleInputExeNameA GetConsoleInputExeNameW GetConsoleNlsMode GetConsoleOriginalTitleA GetConsoleOriginalTitleW GetConsoleProcessList "
   "GetConsoleScreenBufferInfoEx GetConsoleTitleA GetConsoleTitleW GetCurrentApplicationUserModelId GetCurrentDpiInfo GetCurrentPackageFamilyName GetCurrentPackageFullName "
   "GetCurrentPackageId GetCurrentPackagePath GetCurrentPositionEx GetCurrentPowerPolicies GetCurrentThreadCompartmentScope GetDCOrgEx GetDefaultPrinterA GetDefaultPrinterW "
   "GetDefaultUserProfileDirectoryA GetDefaultUserProfileDirectoryW GetDesktopID GetDeviceGammaRamp GetDevicePowerState GetDiskSpaceInformationA GetDiskSpaceInformationW "
   "GetDllDirectoryA GetDllDirectoryW GetETM GetEncryptedFileVersionExt GetErrorInfo GetExtendedPointerDeviceProperty GetFileVersionInfoSizeA GetFileVersionInfoSizeW "
   "GetFontRealizationInfo GetFontUnicodeRanges GetGUIThreadInfo GetGestureInfo GetGuiResources GetHGlobalFromILockBytes GetHGlobalFromStream GetHostNameW GetIUriPriv "
   "GetIUriPriv2 GetIcmpStatisticsEx GetIconInfoExA GetIconInfoExW GetIfEntry2Ex GetIfTable2Ex GetInputLocaleInfo GetInterfaceCurrentTimestampCapabilities "
   "GetInterfaceHardwareTimestampCapabilities GetInterfaceInfo GetIoRingInfo GetIpNetTable2 GetIpPathTable GetIpStatisticsEx GetLogicalProcessorInformation "
   "GetMachineTypeAttributes GetManagedApplicationCategories GetMenuInfo GetMenuPosFromID GetMetaRgn GetMiterLimit GetMulticastIpAddressTable GetNamedPipeClientSessionId "
   "GetNamedPipeServerSessionId GetNearestColor GetNearestPaletteIndex GetNetworkConnectivityHintForInterface GetNetworkParams GetNextFgPolicyRefreshInfo "
   "GetNumaAvailableMemoryNode GetNumaAvailableMemoryNodeEx GetNumaNodeNumberFromHandle GetNumaNodeProcessorMask GetNumaNodeProcessorMaskEx GetNumaProcessorNode "
   "GetNumaProcessorNodeEx GetNumaProximityNode GetNumaProximityNodeEx GetNumberOfEventLogRecords GetNumberOfPhysicalMonitors GetOPMRandomNumber GetOldestEventLogRecord "
   "GetOleaccVersionInfo GetPerformanceInfo GetPointerCursorId GetPointerDevice GetPointerDeviceInputSpace GetPointerDeviceOrientation GetPointerDevices GetPointerInfo "
   "GetPointerPenInfo GetPointerTouchInfo GetPointerType GetPortFromUrlScheme GetPreviousFgPolicyRefreshInfo GetPriorityClipboardFormat GetProcessDpiAwarenessInternal "
   "GetProcessHandleCount GetProcessHeaps GetProcessIoCounters GetProcessPriorityBoost GetProcessShutdownParameters GetProcessUIContextInformation GetProfilesDirectoryA "
   "GetProfilesDirectoryW GetPropertyFromName GetPwrDiskSpindownRange GetRasterizerCaps GetRecordInfoFromTypeInfo GetRelAbs GetRunningObjectTable GetScrollPos "
   "GetSecurityDescriptorRMControl GetSiteNameFromSid GetSoftwareUpdateInfo GetSuggestedOPMProtectedOutputArraySize GetSystemDefaultLocaleName GetSystemRegistryQuota "
   "GetSystemWindowsDirectoryA GetSystemWindowsDirectoryW GetSystemWow64DirectoryA GetSystemWow64DirectoryW GetTcpStatisticsEx GetTcpStatisticsEx2 GetTempPath2A GetTempPath2W "
   "GetThemeSysBool GetThemeSysColor GetThemeSysColorBrush GetThemeSysSize GetThreadContext GetThreadGroupAffinity GetThreadIdealProcessorEx GetThreadPriorityBoost "
   "GetTitleBarInfo GetTraceEnableFlags GetTraceEnableLevel GetUdpStatisticsEx GetUdpStatisticsEx2 GetUniDirectionalAdapterInfo GetUrlCacheHeaderData GetUserDefaultGeoName "
   "GetVDMCurrentDirectories GetViewportExtEx GetWindowBand GetWindowCompositionAttribute GetWindowCompositionInfo GetWindowDisplayAffinity GetWindowExtEx GetWindowInfo "
   "GetWindowMinimizeRect GetWindowProcessHandle GetWindowRgn GetWindowRgnBox GetWindowWord GetWorldTransform GetXStateFeaturesMask GetZoneFromAlternateDataStreamEx "
   "GlobalAddAtomExA GlobalAddAtomExW GopherGetLocatorTypeA GopherGetLocatorTypeW HACCEL_UserFree HBITMAP_UserFree HBRUSH_UserFree HDC_UserFree HENHMETAFILE_UserFree "
   "HGLOBAL_UserFree HICON_UserFree HMENU_UserFree HMETAFILEPICT_UserFree HMETAFILE_UserFree HMONITOR_UserFree HPALETTE_UserFree HRGN_UserFree HWND_UserFree "
   "HandleDelegatedInput Heap32ListFirst Heap32ListNext HeapCompact HeapWalk HlinkNavigateMoniker HlinkNavigateString HttpDuplicateDependencyHandle HttpIsHostHstsEnabled "
   "HttpWebSocketCompleteUpgrade IEDllLoader ILCombine ILFindChild ILIsEqual ILLoadFromStreamEx ILSaveToStream IMPGetIMEA IMPGetIMEW IMPSetIMEA IMPSetIMEW IStream_ReadPidl "
   "IStream_ReadStr IStream_Size IStream_WritePidl IStream_WriteStr IUnknown_EnableModeless IUnknown_GetWindow IUnknown_Set IUnknown_SetOwner IUnknown_SetSite "
   "IUnknown_TranslateAcceleratorIO I_BrowserDebugTrace I_BrowserQueryStatistics I_CertChainEngineIsDisallowedCertificate I_CertSyncStore I_CryptCreateLruCache "
   "I_CryptEnableLruOfEntries I_CryptFindLruEntry I_CryptFreeTls I_CryptInsertLruEntry I_CryptReadTrustedPublisherDWORDValueFromRegistry I_CryptSetTls I_CryptTouchLruEntry "
   "I_NetDfsGetVersion I_NetDfsManagerReportSiteInfo Icmp6ParseReplies IcmpParseReplies ImageList_AddIcon ImageList_DragMove ImageList_GetDragImage ImageList_Remove "
   "ImageList_SetFlags ImageList_SetImageCount ImageList_Write ImmAssociateContext ImmGetCandidateListCountA ImmGetCandidateListCountW ImmGetCompositionFontA "
   "ImmGetCompositionFontW ImmGetCompositionWindow ImmGetProperty ImmGetStatusWindowPos ImmIMPGetIMEA ImmIMPGetIMEW ImmIMPSetIMEA ImmIMPSetIMEW ImmInstallIMEA ImmInstallIMEW "
   "ImmLoadLayout ImmReSizeIMCC ImmRegisterClient ImmSendIMEMessageExA ImmSendIMEMessageExW ImmSetActiveContextConsoleIME ImmSetCandidateWindow ImmSetCompositionFontW "
   "ImmSetOpenStatus ImmSetStatusWindowPos ImmShowSoftKeyboard ImmSimulateHotKey ImmWINNLSEnableIME ImpersonateDdeClientWindow IncrementUrlCacheHeaderData "
   "InheritWindowMonitor InitializeGenericHidInjection InitializeTouchInjection InjectKeyboardInput InjectMouseInput InjectTouchInput InternalCleanupPersistentStore "
   "InternalCreateAnycastIpAddressEntry InternalCreateIpForwardEntry2 InternalCreateIpNetEntry2 InternalCreateOrRefIpForwardEntry2 InternalCreateUnicastIpAddressEntry "
   "InternalDeleteAnycastIpAddressEntry InternalDeleteDC InternalDeleteIpForwardEntry2 InternalDeleteIpNetEntry2 InternalDeleteUnicastIpAddressEntry "
   "InternalFindInterfaceByAddress InternalGetAnycastIpAddressEntry InternalGetIfEntry2 InternalGetIfTable2 InternalGetIpForwardEntry2 InternalGetIpInterfaceEntry "
   "InternalGetIpNetEntry2 InternalGetMulticastIpAddressEntry InternalGetTunnelPhysicalAdapter InternalGetUnicastIpAddressEntry InternalGetWindowIcon "
   "InternalSetIpForwardEntry2 InternalSetIpInterfaceEntry InternalSetIpNetEntry2 InternalSetUnicastIpAddressEntry InternetAutodial InternetAutodialCallback "
   "InternetFindNextFileA InternetFindNextFileW InternetFreeCookies InternetGetPerSiteCookieDecisionA InternetGetPerSiteCookieDecisionW InternetHangUp InternetLockRequestFile "
   "InternetQueryFortezzaStatus InternetSetPerSiteCookieDecisionA InternetSetPerSiteCookieDecisionW InternetSetStatusCallback InternetSetStatusCallbackA "
   "InternetSetStatusCallbackW InternetShowSecurityInfoByURL InternetShowSecurityInfoByURLA InternetShowSecurityInfoByURLW InvalidateConsoleDIBits InvertRgn IsBadHugeReadPtr "
   "IsBadHugeWritePtr IsBadStringPtrA IsBadStringPtrW IsChild IsDialogMessage IsDomainLegalCookieDomainA IsDomainLegalCookieDomainW IsEqualGUID IsIoRingOpSupported "
   "IsProcessCritical IsTouchWindow IsValidCalDateTime IsValidDevmodeA IsValidDevmodeW IsValidEnhMetaRecord IsValidLanguageGroup IsValidPtrIn IsValidPtrOut IsWellKnownSid "
   "IsWow64GuestMachineSupported K32EnumPageFilesA K32EnumPageFilesW K32GetPerformanceInfo KillSystemTimer LPSAFEARRAY_UserFree LeaveCriticalSectionWhenCallbackReturns "
   "LoadKeyboardLayoutA LoadKeyboardLayoutW LoadModule LoadPackagedLibrary LoadTypeLib LoadUserProfileA LoadUserProfileW LocalShrink LocaleNameToLCID LogicalToPhysicalPoint "
   "LogicalToPhysicalPointForPerMonitorDPI LookupAppContainerDisplayName LpkpInitializeEditControl LsaAddPrivilegesToAccount LsaDeleteTrustedDomain LsaEnumerateLogonSessions "
   "LsaEnumeratePrivilegesOfAccount LsaGetLogonSessionData LsaGetQuotasForAccount LsaGetSystemAccessAccount LsaGetUserName LsaIsUserArsoEnabled "
   "LsaRegisterPolicyChangeNotification LsaSetQuotasForAccount LsaSetSystemAccessAccount LsaUnregisterPolicyChangeNotification MITSetForegroundRoutingInfo "
   "MITSetInputDelegationMode MakeAbsoluteSD2 MapGenericMask MirrorRgn Module32First Module32FirstW Module32Next Module32NextW MultinetGetConnectionPerformanceA "
   "MultinetGetConnectionPerformanceW MyRealloc NTTimeToNTPTime NdrOleInitializeExtension NetAccessDel NetApiBufferAllocate NetApiBufferSize NetDfsManagerInitialize "
   "NetDfsRename NetEnumerateTrustedDomains NetFileClose NetGroupDel NetLocalGroupDel NetMessageNameAdd NetMessageNameDel NetRemoteTOD NetReplExportDirDel "
   "NetReplExportDirLock NetReplImportDirDel NetReplImportDirLock NetRplAdapterDel NetRplConfigDel NetRplOpen NetRplProfileDel NetRplVendorDel NetRplWkstaDel "
   "NetServerComputerNameDel NetUserDel NetapipBufferAllocate NetpAddTlnFtinfoEntry NetpDbgDisplayServerInfo NetpEventlogOpen NetpGetPrivilege NetpHexDump NetpInitOemString "
   "NetpNetBiosDelName NetpNetBiosGetAdapterNumbers NetpNetBiosHangup NlBindingAddServerToCache NlBindingRemoveServerFromCache NlsCheckPolicy NlsUpdateLocale "
   "NlsUpdateSystemLocale NotifyAddrChange NotifyChangeEventLog NotifyOverlayWindow NotifyRouteChange OemToCharA OemToCharW OleConvertIStorageToOLESTREAM "
   "OleCreateMenuDescriptor OleDoAutoConvert OleGetAutoConvert OleGetIconOfFile OleIconToCursor OleIconToCursorExt OleInitializeWOW OleNoteObjectVisible OleRegEnumVerbs "
   "OleSavePictureFile OleSavePictureFileExt OleSaveToStream OleSetAutoConvert OleSetContainedObject OpenBackupEventLogA OpenBackupEventLogW OpenCompartment OpenEventLogA "
   "OpenEventLogW OpenPrivateNamespaceA OpenPrivateNamespaceW OpenStateExplicit OpenThemeData OpenThreadWaitChainSession PATHOBJ_bEnum PATHOBJ_vGetBounds "
   "PackTouchHitTestingProximityEvaluation ParseURLA ParseURLW PathAddExtensionA PathAddExtensionW PathBuildRootA PathBuildRootW PathCanonicalizeA PathCanonicalizeW "
   "PathCleanupSpec PathFileExistsAndAttributesA PathFileExistsDefExtW PathFindOnPathA PathFindOnPathW PathIsContentTypeA PathIsContentTypeW PathIsPrefixA PathIsPrefixW "
   "PathIsSameRootA PathIsSameRootW PathIsSlowA PathIsSlowW PathIsSystemFolderA PathIsSystemFolderW PathMatchSpecA PathMatchSpecW PathRenameExtensionA PathRenameExtensionW "
   "PerfDeleteInstance PerfOpenQueryHandle PhysicalToLogicalPoint PhysicalToLogicalPointForPerMonitorDPI PifMgr_CloseProperties PingComputer PlayMetaFile PnpEnumDrpFile "
   "PnpIsFileAclIntact PnpIsFileContentIntact PnpIsFilePnpDriver PopIoRingCompletion PowerApplySettingChanges PowerClearRequest PowerDeleteScheme PowerEnumerateSettings "
   "PowerGetActiveScheme PowerGetProfiles PowerInternalDeleteScheme PowerInternalSetActiveScheme PowerIsSettingRangeDefined PowerPolicyToGUIDFormat PowerReadSettingAttributes "
   "PowerRegisterEnvironmentalMonitor PowerRegisterLimitsMitigation PowerRegisterLimitsPolicy PowerRemovePowerSetting PowerSetActiveScheme PowerSetRequest "
   "PowerSettingAccessCheck PowerUpdateLimitsMitigation PrinterProperties PrivateSetDbgTag PrivateSetRipFlags ProcessIdToSessionId ProgIDFromCLSID PropStgNameToFmtId "
   "PropVariantCopy PssFreeSnapshot PssWalkMarkerCreate PssWalkMarkerGetPosition PssWalkMarkerSeek PssWalkMarkerSetPosition PssWalkMarkerTell PurgeComm "
   "QueryIdleProcessorCycleTime QueryMemoryResourceNotification QueryProcessAffinityUpdateMode QueryProcessCycleTime QueryProtectedPolicy QueryRecoveryAgentsOnEncryptedFile "
   "QuerySecurityAccessMask QuerySecurityContextToken QuerySecurityPackageInfoA QuerySecurityPackageInfoW QueryServiceStatus QueryThreadCycleTime QueryThreadProfiling "
   "QueryThreadpoolStackInformation QueryUsersOnEncryptedFile QuirkGetData2Worker QuirkGetDataWorker QuirkIsEnabled3Worker RIMFreeInputBuffer RIMGetDevicePropertiesLockfree "
   "RIMOnTimerNotification RIMQueryDevicePath ReadCabinetState ReadClassStg ReadClassStm ReadProcessorPwrScheme ReadPwrScheme ReadStringStream RealDriveType RectVisible "
   "RefreshPolicyEx RegDeleteValueU RegOpenCurrentUser RegQueryReflectionKey RegUnLoadKeyA RegUnLoadKeyW RegenerateUserEnvironment RegisterApplicationRestart "
   "RegisterBSDRWindow RegisterConsoleIME RegisterDragDrop RegisterErrorReportingDialog RegisterEventSourceA RegisterEventSourceW RegisterForTooltipDismissNotification "
   "RegisterFrostWindow RegisterGPNotification RegisterGhostWindow RegisterLogonProcess RegisterPointerDeviceNotifications RegisterPointerInputTarget "
   "RegisterServiceCtrlHandlerA RegisterServiceCtrlHandlerW RegisterSuspendResumeNotification RegisterSystemThread RegisterTouchHitTestingWindow RegisterTouchWindow "
   "RegisterWaitChainCOMCallback ReleaseMutexWhenCallbackReturns RemoveDirectoryTransactedA RemoveDirectoryTransactedW RemoveFontResourceTracking "
   "RemoveLocalAlternateComputerNameA RemoveLocalAlternateComputerNameW RemoveUsersFromEncryptedFile ResetDCA ResetDCW ResetPrinterA ResetPrinterW ResetWriteWatch "
   "ResizePalette ResizePseudoConsole ResolveIpNetEntry2 RestoreConnectionA0 RestoreMediaSense ResumeSuspendedDownload RevokeActiveObject RevokeActiveObjectExt "
   "RevokeBindStatusCallback RevokeFormatEnumerator RtlSecureZeroMemory RtlZeroMemory RxNetAccessDel SHAddDataBlock SHAddDefaultPropertiesByExt SHAutoComplete "
   "SHCLSIDFromString SHCreateAssociationRegistration SHCreateDefaultExtractIcon SHCreateDefaultPropertiesOp SHCreateDirectory SHCreateMemStream SHCreateShellFolderView "
   "SHCreateShellFolderViewEx SHCreateThreadRef SHDeleteEmptyKeyA SHDeleteEmptyKeyW SHDeleteKeyA SHDeleteKeyW SHDeleteOrphanKeyA SHDeleteOrphanKeyW SHEnableServiceObject "
   "SHExpandEnvironmentStringsAlloc SHFindDataBlock SHFindFiles SHFreeShared SHGetDriveMedia SHGetIDListFromObject SHGetIconOverlayIndexA SHGetIconOverlayIndexW "
   "SHGetInverseCMAP SHGetMenuFromID SHGetSettings SHIsChildOrSelf SHIsExpandableFolder SHIsFileAvailableOffline SHLimitInputEdit SHLoadFromPropertyBag SHLoadMenuPopup "
   "SHLockShared SHMenuIndexFromID SHMultiFileProperties SHOpenWithDialog SHQueryRecycleBinA SHQueryRecycleBinW SHReadDataBlockList SHRegisterValidateTemplate "
   "SHRemoveDataBlock SHRunIndirectRegClientCommand SHSetDefaultDialogFont SHSkipJunction SHStrDupA SHStrDupW SHTestTokenMembership SHWeakReleaseInterface "
   "SHWriteDataBlockList SNB_UserFree STGMEDIUM_UserFree SafeArrayAccessData SafeArrayAllocDescriptor SafeArrayCopy SafeArrayCopyData SafeArrayGetIID SafeArrayGetRecordInfo "
   "SafeArrayGetVartype SafeArrayRedim SafeArraySetIID SafeArraySetRecordInfo SaferiChangeRegistryScope SaferiIsDllAllowed SaferiIsExecutableFileType "
   "SaferiPopulateDefaultsInRegistry SaferiRegisterExtensionDll SaslEnumerateProfilesA SaslEnumerateProfilesW SaslGetProfilePackageA SaslGetProfilePackageW "
   "SaslIdentifyPackageA SaslIdentifyPackageW ScaleRgn ScheduleJob ScriptStringGetLogicalWidths ScriptStringGetOrder SeciAllocateAndSetCallFlags SelectBrushLocal "
   "SelectClipPath SelectFontLocal SendIMEMessageExA SendIMEMessageExW SetAbortProc SetArcDirection SetBitmapAttributes SetBrushAttributes SetColorAdjustment SetColorSpace "
   "SetCommMask SetComputerNameExA SetComputerNameExW SetConsoleCursor SetConsoleFont SetConsoleMaximumWindowSize SetConsoleNlsMode SetConsoleNumberOfCommandsA "
   "SetConsoleNumberOfCommandsW SetConsoleReserveKeys SetConsoleScreenBufferInfoEx SetConvertStg SetCoreWindow SetCursorContents SetCursorPos SetDCBrushColor SetDCPenColor "
   "SetDeviceGammaRamp SetDocumentBitStg SetEnhMetaFileBits SetErrorInfo SetEventWhenCallbackReturns SetFileCompletionNotificationModes SetFileShortNameA SetFileShortNameW "
   "SetHandleContext SetICMMode SetICMProfileA SetICMProfileW SetIoRateControlInformationJobObject SetIoRingCompletionEvent SetIpStatisticsEx SetJobCompartmentId "
   "SetLastErrorEx SetLocalPrimaryComputerNameA SetLocalPrimaryComputerNameW SetMailslotInfo SetMenuContextHelpId SetMessageWaitingIndicator SetMetaFileBitsEx "
   "SetMirrorRendering SetOPMSigningKeyAndSequenceNumbers SetParent SetPhysicalCursorPos SetProcessAffinityMask SetProcessAffinityUpdateMode SetProcessLaunchForegroundPolicy "
   "SetProcessPriorityBoost SetProcessShutdownParameters SetRelAbs SetSecurityAccessMask SetSecurityDescriptorRMControl SetServiceStatus SetSessionCompartmentId "
   "SetShellWindowEx SetSystemCursor SetSystemMenu SetSystemPaletteUse SetSystemPowerState SetSystemTimeAdjustment SetThreadContext SetThreadErrorMode SetThreadInputBlocked "
   "SetThreadToken SetThreadpoolStackInformation SetThreadpoolThreadMaximum SetThreadpoolThreadMinimum SetTraceCallback SetUrlCacheConfigInfoA SetUrlCacheConfigInfoW "
   "SetUrlCacheHeaderData SetVDMCurrentDirectories SetVolumeLabelA SetVolumeLabelW SetVolumeMountPointA SetVolumeMountPointW SetVolumeMountPointWStub "
   "SetWindowCompositionAttribute SetWindowContextHelpId SetWindowDisplayAffinity SetWindowsHookA SetWindowsHookW SetWorldTransform SetupAddToSourceListA "
   "SetupAddToSourceListW SetupDiAskForOEMDisk SetupDiChangeState SetupDiCreateDeviceInfoList SetupDiDeleteDeviceInfo SetupDiDeleteDeviceInterfaceData "
   "SetupDiGetClassBitmapIndex SetupDiGetDeviceInfoListClass SetupDiGetDeviceInfoListDetailA SetupDiGetDeviceInfoListDetailW SetupDiGetSelectedDevice SetupDiInstallDevice "
   "SetupDiInstallDeviceInterfaces SetupDiInstallDriverFiles SetupDiMoveDuplicateDevice SetupDiOpenClassRegKey SetupDiRegisterCoDeviceInstallers SetupDiRemoveDevice "
   "SetupDiRemoveDeviceInterface SetupDiRestartDevices SetupDiSelectBestCompatDrv SetupDiSelectDevice SetupDiSetSelectedDevice SetupDiUnremoveDevice SetupEnumPublishedInfA "
   "SetupEnumPublishedInfW SetupFindNextLine SetupFreeSourceListA SetupFreeSourceListW SetupGetBackupInformationA SetupGetBackupInformationW SetupGetFileQueueFlags "
   "SetupGetLineCountA SetupGetLineCountW SetupInitializeFileLogA SetupInitializeFileLogW SetupLogErrorA SetupLogErrorW SetupRemoveFromSourceListA SetupRemoveFromSourceListW "
   "SetupSetThreadLogToken SfmDxGetSwapChainStats SfmDxReleaseSwapChain SfmDxSetSwapChainBindingStatus SfmDxSetSwapChainStats SheGetDirA SheGetDirW SheShortenPathA "
   "SheShortenPathW Shell_GetImageLists Shell_NotifyIcon ShowCertificate ShowConsoleCursor ShowOwnedPopups ShowSecurityInfo ShowWindowAsync ShutdownBlockReasonCreate "
   "SspiCopyAuthIdentity SspiGetTargetHostName StartDocA StartDocDlgA StartDocDlgW StartDocW StgGetIFillLockBytesOnFile StgGetIFillLockBytesOnILockBytes StrCSpnA StrCSpnIA "
   "StrCSpnIW StrCSpnW StrCatW StrChrA StrChrIA StrChrIW StrChrW StrCmpCA StrCmpCW StrCmpICA StrCmpICW StrCmpLogicalW StrCmpW StrCpyW StrPBrkA StrPBrkW StrSpnA StrSpnW "
   "StrTrimA StrTrimW Str_SetPtrW SwitchToThisWindow SysAllocStringByteLen SystemFunction003 SystemFunction006 SystemFunction007 SystemFunction028 SystemFunction029 "
   "SystemFunction030 SystemFunction031 SystemFunction032 SystemFunction033 SystemTimeToVariantTime TermsrvConvertSysRootToUserDir TermsrvDeleteValue "
   "TermsrvGetWindowsDirectoryA TermsrvGetWindowsDirectoryW TermsrvOpenUserClasses ThemeInitApiHook Thread32First Thread32Next TileChildWindows TranslateMDISysAccel "
   "TranslateMessageEx TransmitCommChar UndelegateInput UnenableRouter UnhookWindowsHook UnicodeToMultiByte UninstallApplication UnloadUserProfile UnlockUrlCacheEntryFile "
   "UnlockUrlCacheEntryFileA UnlockUrlCacheEntryFileW UnlockUrlCacheEntryStream UnmapViewOfFileEx UnregisterHotKey UnregisterPointerInputTarget UnregisterPointerInputTargetEx "
   "UnregisterTraceGuids UpdateLayeredWindowIndirect UpdateProcessTracing UpdateWindowInputSinkHints UrlCacheContainerSetEntryMaximumAge UrlCacheFindNextEntry "
   "UrlCacheGetContentPaths UrlCacheGetGlobalLimit UrlIsA UrlIsW UserBSTR_from_local UserBSTR_to_local UserEXCEPINFO_from_local UserEXCEPINFO_to_local UserHWND_from_local "
   "UserHWND_to_local UserMSG_from_local UserMSG_to_local UserRegisterWowHandlers UserVARIANT_from_local UserVARIANT_to_local UtGetDvtd16Info UtGetDvtd32Info VARIANT_UserFree "
   "VDMConsoleOperation ValidatePowerPolicies ValidateRect VarAbs VarBoolFromDec VarBoolFromI1 VarBoolFromI2 VarBoolFromI4 VarBoolFromR4 VarBoolFromUI1 VarBoolFromUI2 "
   "VarBoolFromUI4 VarCyFromBool VarCyFromDec VarCyFromI1 VarCyFromI2 VarCyFromI4 VarCyFromR4 VarCyFromUI1 VarCyFromUI2 VarCyFromUI4 VarDateFromBool VarDateFromDec "
   "VarDateFromI1 VarDateFromI2 VarDateFromI4 VarDateFromR4 VarDateFromUI1 VarDateFromUI2 VarDateFromUI4 VarDecAbs VarDecCmp VarDecFix VarDecFromBool VarDecFromI1 "
   "VarDecFromI2 VarDecFromI4 VarDecFromR4 VarDecFromUI1 VarDecFromUI2 VarDecFromUI4 VarDecInt VarDecNeg VarFix VarI1FromBool VarI1FromDec VarI1FromI2 VarI1FromI4 VarI1FromR4 "
   "VarI1FromUI1 VarI1FromUI2 VarI1FromUI4 VarI2FromBool VarI2FromDec VarI2FromI1 VarI2FromI4 VarI2FromR4 VarI2FromUI1 VarI2FromUI2 VarI2FromUI4 VarI4FromBool VarI4FromDec "
   "VarI4FromI1 VarI4FromI2 VarI4FromR4 VarI4FromUI1 VarI4FromUI2 VarI4FromUI4 VarI8FromBool VarI8FromDec VarI8FromI1 VarI8FromI2 VarI8FromR4 VarI8FromUI1 VarI8FromUI2 "
   "VarI8FromUI4 VarInt VarNeg VarNot VarR4FromBool VarR4FromDec VarR4FromI1 VarR4FromI2 VarR4FromI4 VarR4FromUI1 VarR4FromUI2 VarR4FromUI4 VarR8FromBool VarR8FromDec "
   "VarR8FromI1 VarR8FromI2 VarR8FromI4 VarR8FromR4 VarR8FromUI1 VarR8FromUI2 VarR8FromUI4 VarUI1FromBool VarUI1FromDec VarUI1FromI1 VarUI1FromI2 VarUI1FromI4 VarUI1FromR4 "
   "VarUI1FromUI2 VarUI1FromUI4 VarUI2FromBool VarUI2FromDec VarUI2FromI1 VarUI2FromI2 VarUI2FromI4 VarUI2FromR4 VarUI2FromUI1 VarUI2FromUI4 VarUI4FromBool VarUI4FromDec "
   "VarUI4FromI1 VarUI4FromI2 VarUI4FromI4 VarUI4FromR4 VarUI4FromUI1 VarUI4FromUI2 VarUI8FromBool VarUI8FromDec VarUI8FromI1 VarUI8FromI2 VarUI8FromR4 VarUI8FromUI1 "
   "VarUI8FromUI2 VarUI8FromUI4 VariantCopy VariantCopyInd VectorFromBstr VkKeyScanExA VkKeyScanExW WINNLSEnableIME WNetCancelConnectionA WNetCancelConnectionW "
   "WNetConnectionDialog WNetDisconnectDialog WNetGetNetworkInformationA WNetGetNetworkInformationW WNetRestoreConnection WSAAdvertiseProvider WSAEnumNameSpaceProvidersA "
   "WSAEnumNameSpaceProvidersExA WSAEnumNameSpaceProvidersExW WSAEnumNameSpaceProvidersW WSAProviderCompleteAsyncCall WSARecvDisconnect WSASendDisconnect WSCDeinstallProvider "
   "WSCEnableNSProvider WSCUnInstallNameSpaceEx2 WSCWriteNameSpaceOrder WSCWriteProviderOrder WTSQueryUserToken WTSRegisterSessionNotification WTSShutdownSystem "
   "WTSUnRegisterSessionNotificationEx WahCloseSocketHandle WahCloseThread WahCreateNotificationHandle WahCreateSocketHandle WahInsertHandleContext WahOpenCurrentThread "
   "WahReferenceContextByHandle WahRemoveHandleContext WahWriteLSPEvent WaitForDebugEvent WaitForDebugEventEx WaitForPrinterChange WaitForThreadpoolIoCallbacks "
   "WaitForThreadpoolTimerCallbacks WaitForThreadpoolWaitCallbacks WaitForThreadpoolWorkCallbacks WerGetFlags WerGetFlagsWorker WerRegisterAdditionalProcess "
   "WerRegisterCustomMetadata WerRegisterExcludedMemoryBlock WerRegisterMemoryBlock WerRegisterMemoryBlockWorker WerRegisterRuntimeExceptionModule "
   "WerRegisterRuntimeExceptionModuleWorker WerUnregisterRuntimeExceptionModule WerUnregisterRuntimeExceptionModuleWorker WerpGetDebugger WerpStringLookup WinExec "
   "WinHttpAutoProxySvcMain WinHttpConnectionDeletePolicyEntries WinHttpConnectionDeleteProxyInfo WinHttpConnectionGetProxyList WinHttpConnectionUpdateIfIndexTable "
   "WinHttpCreateProxyResolver WinHttpDetectAutoProxyConfigUrl WinHttpGetProxyResult WinHttpGetProxyResultEx WinHttpGetProxySettingsVersion WinHttpPacJsWorkerMain "
   "WinHttpQueryDataAvailable WinHttpReceiveResponse WinHttpResetAutoProxy WinHttpTimeFromSystemTime WinHttpTimeToSystemTime WinHttpWebSocketCompleteUpgrade "
   "WindowFromAccessibleObject WindowFromPhysicalPoint WmiEnumerateGuids WmiQueryGuidInformation Wow64GetThreadContext Wow64SetThreadContext WriteClassStg WriteClassStm "
   "WriteProcessorPwrScheme WriteProfileSectionA WriteProfileSectionW WriteStringStream WspiapiClone WspiapiParseV4Address auxGetVolume auxSetVolume getservbyname "
   "getservbyport joyGetPos joyGetPosEx joyGetThreshold joySetThreshold lstrcat lstrcmp lstrcmpi lstrcpy mciGetDeviceIDFromElementIDA mciGetDeviceIDFromElementIDW "
   "mciGetYieldProc mciSetDriverData midiInGetID midiOutGetID midiOutGetVolume midiOutSetVolume midiOutShortMsg mmioClose mmioFlush mmioStringToFOURCCA mmioStringToFOURCCW "
   "pGetDriverPackageHash pSetupAddMiniIconToList pSetupCaptureAndConvertAnsiArg pSetupDoLastKnownGoodBackup pSetupEnablePrivilege pSetupGetField pSetupGuidFromString "
   "pSetupInfIsInbox pSetupModifyGlobalFlags pSetupMultiByteToUnicode pSetupRealloc pSetupRegistryDelnode pSetupRetrieveServiceConfig pSetupSetQueueFlags "
   "pSetupStringTableInitializeEx pSetupStringTableStringFromId pSetupUnicodeToMultiByte timeGetSystemTime waveInGetID waveOutGetPitch waveOutGetPlaybackRate waveOutSetPitch "
   "waveOutSetPlaybackRate "},
  {3,
   " A_SHAUpdate AccGetRunningUtilityState AccSetRunningUtilityState AddConsoleAliasA AddConsoleAliasW AddFontResourceExA AddFontResourceExW AddFormA AddFormW AddMonitorA "
   "AddMonitorW AddPortA AddPortW AddPrintProvidorA AddPrintProvidorW AddPrinterA AddPrinterDriverA AddPrinterDriverW AddPrinterW AdjustCalendarDate AllocateUserPhysicalPages "
   "AnimateWindow AppCacheGetFallbackUrl AppCacheLookup AssocMakeApplicationByKeyW AttachThreadInput AuditQuerySystemPolicy AuditSetPerUserPolicy AvRtJoinThreadOrderingGroup "
   "AvSetMmMaxThreadCharacteristicsA AvSetMmMaxThreadCharacteristicsW BCryptConfigureContext BCryptCreateContext BCryptEnumContexts BCryptRegisterProvider BSTR_UserMarshal "
   "BSTR_UserSize BSTR_UserUnmarshal BaseElevationPostProcessing BaseReadAppCompatDataForProcessWorker BaseRegLoadKey BaseRegRestoreKey BaseRegSetKeySecurity "
   "BaseUpdateAppcompatCache BaseUpdateAppcompatCacheWorker BasepAppContainerEnvironmentExtension BasepCopyEncryption BasepFreeAppCompatData BasepGetExeArchType "
   "BasepInitAppCompatData BeginGdiRendering BindIoCompletionCallback BufferedPaintSetAlpha BuildCommDCBAndTimeoutsA BuildCommDCBAndTimeoutsW BuildReasonArray "
   "CAuthenticateHostUI_CreateInstance CCEnableScrollBar CCGetScrollInfo CDLGetLongPathNameA CDLGetLongPathNameW CLIPFORMAT_UserMarshal CLIPFORMAT_UserSize "
   "CLIPFORMAT_UserUnmarshal CLIPOBJ_bEnum CLSIDFromOle1Class CMP_GetServerSideDeviceInstallFlags CM_Add_IDA CM_Add_IDW CM_Delete_Class_Key_Ex CM_Delete_DevNode_Key "
   "CM_Delete_Device_Interface_Key_ExA CM_Delete_Device_Interface_Key_ExW CM_Disable_DevNode_Ex CM_Dup_Range_List CM_Duplicate_PowerScheme CM_Enable_DevNode_Ex "
   "CM_Enumerate_Classes CM_Free_Log_Conf_Ex CM_Free_Res_Des CM_Get_Child CM_Get_Depth CM_Get_Device_ID_List_SizeA CM_Get_Device_ID_List_SizeW CM_Get_Device_ID_Size "
   "CM_Get_First_Log_Conf CM_Get_Global_State_Ex CM_Get_Hardware_Profile_InfoA CM_Get_Hardware_Profile_InfoW CM_Get_Log_Conf_Priority CM_Get_Next_Log_Conf CM_Get_Parent "
   "CM_Get_Res_Des_Data_Size CM_Get_Resource_Conflict_DetailsA CM_Get_Resource_Conflict_DetailsW CM_Get_Sibling CM_Import_PowerScheme CM_Locate_DevNodeA CM_Locate_DevNodeW "
   "CM_Move_DevNode CM_Query_Remove_SubTree_Ex CM_Reenumerate_DevNode_Ex CM_Register_Device_Driver_Ex CM_Remove_SubTree_Ex CM_Set_DevNode_Problem CM_Set_HW_Prof_Ex "
   "CM_Setup_DevNode_Ex CM_Uninstall_DevNode_Ex CM_Unregister_Device_Interface_ExA CM_Unregister_Device_Interface_ExW CalculateAspectRatio "
   "CertAddEncodedCertificateToSystemStoreA CertAddEncodedCertificateToSystemStoreW CertCompareCertificate CertCompareCertificateName CertComparePublicKeyInfo "
   "CertCreateCRLContext CertCreateCTLContext CertCreateCertificateContext CertEnumSystemStoreLocation CertFindAttribute CertFindExtension CertGetServerOcspResponseContext "
   "CertGetSubjectCertificateFromStore CertIsStrongHashToSign CertOpenServerOcspResponse CertSetCertificateContextPropertiesFromCTLEntry CertUnregisterPhysicalStore "
   "CertVerifySubjectCertificateContext ChangeServiceConfig2A ChangeServiceConfig2W CharNextExA CharToOemBuffA CharToOemBuffW CheckDirectoryOwnership CheckTokenCapability "
   "ClearCommError CloseDriver CloseThreadpoolCleanupGroupMembers CoDosDateTimeToFileTime CoFileTimeToDosDateTime CoGetCancelObject CoGetClassVersion CoGetDefaultContext "
   "CoGetInterfaceAndReleaseStream CoGetStdMarshalEx CoInternetCanonicalizeIUri CoInternetCompareUrl CoInternetCreateSecurityManager CoInternetCreateZoneManager "
   "CoInternetGetProtocolFlags CoInternetGetSession CoInternetSetFeatureEnabled CoLockObjectExternal CoMarshalInterThreadInterfaceInStream CoUnmarshalInterface "
   "ColorAdjustLuma ColorHLSToRGB ColorMatchToTarget CombineTransform CommConfigDialogA CommConfigDialogW CommandLineFromMsiDescriptor CommitSpoolData CompareCalendarDates "
   "CompatFlagsFromClsid ConfigurePortA ConfigurePortW ConsoleControl ConsoleMenuControl ContinueDebugEvent ControlService ConvertGuidToStringA ConvertGuidToStringW "
   "ConvertInterfaceLuidToAlias ConvertInterfaceLuidToNameA ConvertInterfaceLuidToNameW ConvertInterfacePhysicalAddressToLuid ConvertRemoteInterfaceAliasToLuid "
   "ConvertRemoteInterfaceGuidToLuid ConvertRemoteInterfaceIndexToLuid ConvertRemoteInterfaceLuidToGuid ConvertRemoteInterfaceLuidToIndex ConvertSystemTimeToCalDateTime "
   "CopyContext CopyFile2 CreateDCompositionHwndTarget CreateDirectoryExA CreateDirectoryExW CreateDiscardableBitmap CreateDispTypeInfo CreateEnvironmentBlock CreateFiber "
   "CreateFormatEnumerator CreateGenericComposite CreateHardLinkA CreateHardLinkW CreateILockBytesOnHGlobal CreateItemMoniker CreateJobSet CreatePersistentTcpPortReservation "
   "CreatePersistentUdpPortReservation CreatePrivateNamespaceA CreatePrivateNamespaceW CreateProxyArpEntry CreateStreamOnHGlobal CreateSymbolicLinkA "
   "CreateSyntheticPointerDevice CreateThreadpoolTimer CreateThreadpoolWait CreateThreadpoolWork CreateTypeLib CreateTypeLib2 CreateURLMoniker CreateVirtualBuffer CredDeleteA "
   "CredDeleteW CredEncryptAndMarshalBinaryBlob CredGetTargetInfoA CredGetTargetInfoW CredMarshalCredentialA CredMarshalCredentialW CredMarshalTargetInfo "
   "CredUnmarshalCredentialA CredUnmarshalCredentialW CredWriteDomainCredentialsA CredWriteDomainCredentialsW CryptContextAddRef CryptFindCertificateKeyProvInfo "
   "CryptFindOIDInfo CryptGetMessageSignerCount CryptGetUserKey CryptHashSessionKey CryptLoadSip CryptObjectLocatorGet CryptProtectMemory CryptSIPCreateIndirectData "
   "CryptSIPLoad CryptSIPRetrieveSubjectGuid CryptSIPRetrieveSubjectGuidForCatalogFile CryptUninstallDefaultContext CryptUnprotectMemory CryptUnregisterDefaultOIDFunction "
   "CryptUnregisterOIDFunction CtfImmGetGuidAtom CtfImmNotify D3DKMTNetDispStartMiracastDisplayDevice2 DAD_AutoScroll DAD_DragEnterEx DDCCIGetCapabilitiesString "
   "DDCCISetVCPFeature DPA_DestroyCallback DPA_EnumCallback DPA_InsertPtr DPA_SetPtr DPA_Sort DPtoLP DSA_DestroyCallback DSA_EnumCallback DSA_GetItem DSA_InsertItem "
   "DSA_SetItem DSA_Sort DavGetHTTPFromUNCPath DavGetUNCFromHTTPPath DcomChannelSetHResult DdeAbandonTransaction DdeCreateStringHandleA DdeCreateStringHandleW "
   "DdeEnableCallback DdeGetQualityOfService DdePostAdvise DdeQueryConvInfo DdeSetQualityOfService DdeSetUserHandle DefRawInputProc DefineDosDeviceA DefineDosDeviceW "
   "DeleteJobNamedProperty DeleteMonitorA DeleteMonitorW DeletePortA DeletePortW DeletePrintProcessorA DeletePrintProcessorW DeletePrintProvidorA DeletePrintProvidorW "
   "DeletePrinterDataExA DeletePrinterDataExW DeletePrinterDriverA DeletePrinterDriverPackageA DeletePrinterDriverPackageW DeletePrinterDriverW DeleteProfileA "
   "DeleteProfileDirectory DeleteProfileW DeleteProxyArpEntry DeleteTimerQueueTimer DeriveRestrictedAppContainerSidFromAppContainerSidAndRestrictedName DetectAutoProxyUrl "
   "DevQueryPrint DevicePowerSetDeviceState DllGetClassObject DllGetClassObjectWOW DnsHostnameToComputerNameA DnsHostnameToComputerNameExW DnsHostnameToComputerNameW "
   "DoesStringRoundTripW DosDateTimeToFileTime DosDateTimeToVariantTime DosPathToSessionPathA DosPathToSessionPathW DragDetect DrawInsert DrawThemeParentBackground "
   "DriverStoreDeleteDriverPackageA DriverStoreDeleteDriverPackageW DsGetDcSiteCoverageA DsGetDcSiteCoverageW DsRoleDcAsReplica DsRoleGetDcOperationProgress "
   "DsRoleGetDcOperationResults DsRoleGetPrimaryDomainInformation DwmGetDxRgn DwmGetTransportAttributes DwmModifyPreviousDxFrameDuration DwmRegisterThumbnail "
   "DwmSetIconicThumbnail DwmpDxBindSwapChain DwmpRenderFlick ElfOpenBackupEventLogA ElfOpenBackupEventLogW ElfOpenEventLogA ElfOpenEventLogW ElfRegisterEventSourceA "
   "ElfRegisterEventSourceW EnableScrollBar EncryptedFileKeyInfo EndTask EngAssociateSurface EngComputeGlyphSet EngEraseSurface EnumDateFormatsA EnumDateFormatsExA "
   "EnumDateFormatsExW EnumDateFormatsW EnumDesktopWindows EnumDesktopsA EnumDesktopsW EnumDeviceDrivers EnumICMProfilesA EnumICMProfilesW EnumPropsExA EnumPropsExW "
   "EnumResourceTypesA EnumResourceTypesW EnumSystemFirmwareTables EnumSystemGeoID EnumSystemGeoNames EnumSystemLanguageGroupsA EnumSystemLanguageGroupsW EnumThreadWindows "
   "EnumTimeFormatsA EnumTimeFormatsW EnumUILanguagesA EnumerateTraceGuids EqualDomainSid EraseTape EvaluateProximityToRect EventAccessQuery EventEnabled ExtCreateRegion "
   "ExtensionPropSheetPageProc FDSA_InsertItem FONTOBJ_vGetInfo FileTimeToDosDateTime FindExecutableA FindExecutableW FindFirstChangeNotificationA "
   "FindFirstChangeNotificationW FindFirstUrlCacheEntryA FindFirstUrlCacheEntryW FindFirstVolumeMountPointA FindFirstVolumeMountPointW FindNextFileNameW "
   "FindNextUrlCacheContainerA FindNextUrlCacheContainerW FindNextUrlCacheEntryA FindNextUrlCacheEntryW FindNextUrlCacheGroup FindNextVolumeA FindNextVolumeMountPointA "
   "FindNextVolumeMountPointW FindNextVolumeW FlatSB_EnableScrollBar FlatSB_GetScrollInfo FlatSB_GetScrollProp FlatSB_ShowScrollBar FreeInheritedFromArray FreeUrlCacheSpaceA "
   "FreeUrlCacheSpaceW FreeUserPhysicalPages FtpGetCurrentDirectoryA FtpGetCurrentDirectoryW FtpRenameFileA FtpRenameFileW Gdi32DllInitialize GdiAddFontResourceW GdiComment "
   "GdiDrawStream GdiGetCharDimensions GdiGetPageHandle GdiGetSpoolFileHandle GdiPlayPrivatePageEMF GdiPrinterThunk GdiQueryFonts GdipAddPathBeziers GdipAddPathBeziersI "
   "GdipAddPathClosedCurve GdipAddPathClosedCurveI GdipAddPathCurve GdipAddPathCurveI GdipAddPathLine2 GdipAddPathLine2I GdipAddPathPath GdipAddPathPolygon "
   "GdipAddPathPolygonI GdipAddPathRectangles GdipAddPathRectanglesI GdipBitmapSetResolution GdipCombineRegionPath GdipCombineRegionRect GdipCombineRegionRectI "
   "GdipCombineRegionRegion GdipComment GdipCreateBitmapFromGdiDib GdipCreateBitmapFromHBITMAP GdipCreateBitmapFromResource GdipCreateCachedBitmap "
   "GdipCreateFontFamilyFromName GdipCreateFontFromLogfontA GdipCreateFontFromLogfontW GdipCreateFromHDC2 GdipCreateHBITMAPFromBitmap GdipCreateMatrix3 GdipCreateMatrix3I "
   "GdipCreateMetafileFromEmf GdipCreateMetafileFromWmfFile GdipCreateRegionRgnData GdipCreateStreamOnFile GdipCreateStringFormat GdipCreateTexture GdipDrawPath GdipFillPath "
   "GdipFillRegion GdipFlattenPath GdipGetCellAscent GdipGetCellDescent GdipGetCustomLineCapStrokeCaps GdipGetEmHeight GdipGetEncoderParameterListSize GdipGetFamilyName "
   "GdipGetFontHeight GdipGetFontHeightGivenDPI GdipGetImageAttributesAdjustedPalette GdipGetImageBounds GdipGetImageDecoders GdipGetImageDimension GdipGetImageEncoders "
   "GdipGetImagePalette GdipGetLineSpacing GdipGetLogFontA GdipGetLogFontW GdipGetMetafileHeaderFromWmf GdipGetPathGradientFocusScales "
   "GdipGetPathGradientSurroundColorsWithCount GdipGetPathPoints GdipGetPathPointsI GdipGetPathTypes GdipGetPenCompoundArray GdipGetPenDashArray GdipGetPropertyIdList "
   "GdipGetPropertyItemSize GdipGetPropertySize GdipGetRegionBounds GdipGetRegionBoundsI GdipGetRegionHRgn GdipGetRegionScansCount GdipGetRenderingOrigin "
   "GdipGetStringFormatDigitSubstitution GdipImageGetFrameCount GdipImageGetFrameDimensionsList GdipImageSelectActiveFrame GdipIsEmptyRegion GdipIsInfiniteRegion "
   "GdipIsMatrixEqual GdipIsStyleAvailable GdipMultiplyLineTransform GdipMultiplyMatrix GdipMultiplyPathGradientTransform GdipMultiplyPenTransform "
   "GdipMultiplyTextureTransform GdipMultiplyWorldTransform GdipPathIterNextMarkerPath GdipPrivateAddMemoryFont GdipRotateLineTransform GdipRotateMatrix "
   "GdipRotatePathGradientTransform GdipRotatePenTransform GdipRotateTextureTransform GdipRotateWorldTransform GdipSaveAddImage GdipSetClipGraphics GdipSetClipHrgn "
   "GdipSetClipPath GdipSetClipRegion GdipSetCustomLineCapStrokeCaps GdipSetImageAttributesNoOp GdipSetLineColors GdipSetLineLinearBlend GdipSetLineSigmaBlend "
   "GdipSetPathGradientFocusScales GdipSetPathGradientLinearBlend GdipSetPathGradientSigmaBlend GdipSetPathGradientSurroundColorsWithCount GdipSetPenCompoundArray "
   "GdipSetPenDashArray GdipSetRenderingOrigin GdipSetStringFormatDigitSubstitution GdipSetStringFormatMeasurableCharacterRanges GdipTransformMatrixPoints "
   "GdipTransformMatrixPointsI GdipTranslateClip GdipTranslateClipI GdipTranslateRegion GdipTranslateRegionI GdipVectorTransformMatrixPoints GdipVectorTransformMatrixPointsI "
   "GdipWindingModeOutline GdiplusStartup GenerateGPNotification GetActiveObject GetActiveObjectExt GetApplicationUserModelId GetAtomNameA GetAtomNameW GetBestRoute "
   "GetBoundsRect GetBufferedPaintBits GetCOPPCompatibleOPMInformation GetCPFileNameFromRegistry GetCPInfoExA GetCPInfoExW GetCalendarDifferenceInDays GetCalendarMonthsInYear "
   "GetCalendarSupportedDateRange GetCertificateSize GetCertificateSizeByHandle GetClassNameA GetClassNameW GetCommConfig GetCompressedFileSizeTransactedA "
   "GetCompressedFileSizeTransactedW GetComputerNameExA GetComputerObjectNameA GetComputerObjectNameW GetConsoleAliasesA GetConsoleAliasesW GetConsoleCharType "
   "GetConsoleCommandHistoryA GetConsoleCommandHistoryW GetConsoleCursorMode GetConsoleHardwareState GetCurrentConsoleFont GetCurrentConsoleFontEx GetDCEx "
   "GetDefaultCommConfigA GetDefaultCommConfigW GetDeviceDriverBaseNameA GetDeviceDriverBaseNameW GetDeviceDriverFileNameA GetDeviceDriverFileNameW "
   "GetDynamicTimeZoneInformationEffectiveYears GetEffectiveClientRect GetEffectiveRightsFromAclA GetEncryptedFileMetadata GetEnhMetaFileBits GetEnhMetaFileDescriptionA "
   "GetEnhMetaFileDescriptionW GetEnhMetaFileHeader GetEnhMetaFilePaletteEntries GetEnhMetaFilePixelFormat GetExplicitEntriesFromAclA GetExplicitEntriesFromAclW GetFileTitleA "
   "GetFileTitleW GetGestureExtraArgs GetICMProfileA GetICMProfileW GetIfTable GetInternalWindowPos GetIpAddrTable GetIpErrorString GetIpForwardTable GetIpNetTable "
   "GetIpNetworkConnectionBandwidthEstimates GetKerningPairs GetKerningPairsA GetKerningPairsW GetKeyNameTextA GetKeyNameTextW GetLocalManagedApplicationData "
   "GetLocalManagedApplications GetLogColorSpaceA GetLogColorSpaceW GetLongProfilePathName GetMagnificationDesktopMagnification GetMangledSiteSid GetMenuDefaultItem "
   "GetMetaFileBitsEx GetNLSVersion GetNLSVersionEx GetNamedPipeClientComputerNameA GetNamedPipeClientComputerNameW GetOPMInformation GetOutlineTextMetricsW "
   "GetPackageFamilyName GetPackageFullName GetPackageId GetPackagePathByFullName GetPerAdapterInfo GetPhysicalMonitorDescription GetPointerDeviceCursors "
   "GetPointerDeviceProperties GetPointerDeviceRects GetPointerFrameArrivalTimes GetPointerFrameInfo GetPointerFramePenInfo GetPointerFrameTimes GetPointerFrameTouchInfo "
   "GetPointerInfoHistory GetPointerInputTransform GetPointerPenInfoHistory GetPointerTouchInfoHistory GetPrivateProfileSectionNamesA GetPrivateProfileSectionNamesW "
   "GetProcessDEPPolicy GetProcessGroupAffinity GetProcessImageFileNameA GetProcessImageFileNameW GetProcessesInVirtualizationContext GetProcessorSystemCycleTime "
   "GetProfileIntW GetProfileSectionA GetProfileSectionW GetRandomRgn GetRawInputBuffer GetRawInputDeviceList GetReasonTitleFromReasonCode GetRegionData "
   "GetRegisteredRawInputDevices GetRngInterface GetRoleTextA GetRoleTextW GetScrollBarInfo GetSecurityUserInfo GetShortPathNameA GetSiteDirectoryA GetSiteDirectoryW "
   "GetStagedPackagePathByFullName GetStateTextA GetStateTextW GetSystemFileCacheSize GetSystemTimeAdjustment GetTcp6Table GetTcp6Table2 GetTcpTable GetTcpTable2 "
   "GetTextCharsetInfo GetTextFaceAliasW GetThemeSysFont GetThemeSysInt GetThreadSelectorEntry GetTransform GetUdp6Table GetUdpTable GetUpdateRect GetUpdateRgn "
   "GetUpdatedClipboardFormats GetUrlCacheConfigInfoA GetUrlCacheConfigInfoW GetUrlCacheEntryInfoA GetUrlCacheEntryInfoW GetUserNameExA GetUserProfileDirectoryA "
   "GetUserProfileDirectoryForUserSidW GetUserProfileDirectoryW GetVolumeNameForVolumeMountPointA GetVolumeNameForVolumeMountPointW GetWindowModuleFileName "
   "GetWindowModuleFileNameA GetWindowModuleFileNameW GetWindowRgnEx GetWindowsAccountDomainSid GetWsChanges GetWsChangesEx GlobalGetAtomNameA GlobalGetAtomNameW "
   "HACCEL_UserMarshal HACCEL_UserSize HACCEL_UserUnmarshal HBITMAP_UserMarshal HBITMAP_UserSize HBITMAP_UserUnmarshal HBRUSH_UserMarshal HBRUSH_UserSize HBRUSH_UserUnmarshal "
   "HDC_UserMarshal HDC_UserSize HDC_UserUnmarshal HENHMETAFILE_UserMarshal HENHMETAFILE_UserSize HENHMETAFILE_UserUnmarshal HGLOBAL_UserMarshal HGLOBAL_UserSize "
   "HGLOBAL_UserUnmarshal HICON_UserMarshal HICON_UserSize HICON_UserUnmarshal HIMAGELIST_QueryInterface HMENU_UserMarshal HMENU_UserSize HMENU_UserUnmarshal "
   "HMETAFILEPICT_UserMarshal HMETAFILEPICT_UserSize HMETAFILEPICT_UserUnmarshal HMETAFILE_UserMarshal HMETAFILE_UserSize HMETAFILE_UserUnmarshal HMONITOR_UserMarshal "
   "HMONITOR_UserSize HMONITOR_UserUnmarshal HPALETTE_UserMarshal HPALETTE_UserSize HPALETTE_UserUnmarshal HRGN_UserMarshal HRGN_UserSize HRGN_UserUnmarshal HWND_UserMarshal "
   "HWND_UserSize HWND_UserUnmarshal HandleScrollCmd Heap32First HeapSummary HttpGetServerCredentials HttpOpenDependencyHandle HttpPushEnable HttpPushWait IECompatLogCSSFix "
   "ILAppendID ILIsParent IStream_Copy IStream_Read IStream_Write IUnknown_CPContainerInvokeIndirect IUnknown_GetSite IUnknown_OnFocusChangeIS "
   "IUnknown_QueryServiceForWebBrowserApp IUnknown_UIActivateIO I_BrowserDebugCall I_BrowserQueryEmulatedDomains I_CertDiagControl I_CryptFindLruEntryData "
   "I_CryptFlushLruCache I_CryptFreeLruCache I_CryptGetDefaultCryptProvForEncrypt I_CryptGetFileVersion I_CryptInstallAsn1Module I_CryptInstallOssGlobal I_CryptRemoveLruEntry "
   "I_CryptWalkAllLruCacheEntries I_NetDfsDeleteLocalPartition I_NetDfsModifyPrefix I_NetDfsSetServerInfo I_NetListTraverse I_NetLogonUasLogoff I_NetLogonUasLogon "
   "I_NetlogonGetTrustRid I_QueryTagInformation I_ScGetCurrentGroupStateW I_ScPnPGetServiceName I_ScQueryServiceConfig I_ScValidatePnPService ImageList_DragEnter "
   "ImageList_GetIcon ImageList_GetIconSize ImageList_GetImageInfo ImageList_GetImageRect ImageList_Resize ImageList_SetFilter ImageList_SetIconSize ImageList_SetOverlayImage "
   "ImageList_WriteEx ImmAssociateContextEx ImmEnumInputContext ImmGetCandidateWindow ImmGetConversionStatus ImmGetDescriptionA ImmGetDescriptionW ImmGetIMEFileNameA "
   "ImmGetIMEFileNameW ImmGetImeInfoEx ImmGetRegisterWordStyleA ImmGetRegisterWordStyleW ImmRequestMessageA ImmRequestMessageW ImmSetActiveContext ImmSetConversionStatus "
   "ImmSystemHandler InitializeSynchronizationBarrier InjectDeviceInput InjectGenericHidInput InjectPointerInput InjectSyntheticPointerInput InstallCatalog InterlockedAnd64 "
   "InterlockedOr64 InterlockedXor64 InternalExtractIconListA InternalExtractIconListW InternalGetAnycastIpAddressTable InternalGetBoundTcp6EndpointTable "
   "InternalGetBoundTcpEndpointTable InternalGetForwardIpTable2 InternalGetIfTable InternalGetIpAddrTable InternalGetIpForwardTable InternalGetIpInterfaceTable "
   "InternalGetIpNetTable InternalGetIpNetTable2 InternalGetMulticastIpAddressTable InternalGetRtcSlotInformation InternalGetTcp6Table2 InternalGetTcp6TableWithOwnerModule "
   "InternalGetTcp6TableWithOwnerPid InternalGetTcpTable InternalGetTcpTable2 InternalGetTcpTableEx InternalGetTcpTableWithOwnerModule InternalGetTcpTableWithOwnerPid "
   "InternalGetUdp6TableWithOwnerModule InternalGetUdp6TableWithOwnerPid InternalGetUdpTable InternalGetUdpTableEx InternalGetUdpTableWithOwnerModule "
   "InternalGetUdpTableWithOwnerPid InternalGetUnicastIpAddressTable InternalGetWindowText InternetCheckConnectionA InternetCheckConnectionW InternetFortezzaCommand "
   "InternetGetCertByURL InternetGetCertByURLA InternetGetLastResponseInfoA InternetGetLastResponseInfoW InternetGetProxyForUrl InternetGetSecurityInfoByURL "
   "InternetGetSecurityInfoByURLA InternetGetSecurityInfoByURLW InternetGoOnline InternetGoOnlineA InternetGoOnlineW InternetSetCookieA InternetSetCookieW "
   "InternetSetDialState InternetSetDialStateA InternetSetDialStateW InternetTimeToSystemTime InternetTimeToSystemTimeA InternetTimeToSystemTimeW "
   "IsAppContainerProfilePresentInternal IsCalendarLeapYear IsHostInProxyBypassList IsNormalizedString IsTextUnicode IsThemeBackgroundPartiallyTransparent IsThemePartDefined "
   "IsUrlCacheEntryExpiredA IsUrlCacheEntryExpiredW IsValidNLSVersion IsValidRelativeSecurityDescriptor IsValidURL K32EnumDeviceDrivers K32GetDeviceDriverBaseNameA "
   "K32GetDeviceDriverBaseNameW K32GetDeviceDriverFileNameA K32GetDeviceDriverFileNameW K32GetProcessImageFileNameA K32GetProcessImageFileNameW K32GetWsChanges "
   "K32GetWsChangesEx K32QueryWorkingSet K32QueryWorkingSetEx LHashValOfNameSys LHashValOfNameSysA LPSAFEARRAY_UserMarshal LPSAFEARRAY_UserSize LPSAFEARRAY_UserUnmarshal "
   "LPtoDP LoadAlterBitmap LoadKeyboardLayoutEx LoadTypeLibEx LocalFileTimeToLocalSystemTime LocalSystemTimeToLocalFileTime LocateXStateFeature "
   "LookupPersistentTcpPortReservation LookupPersistentUdpPortReservation LpkpEditControlSize LresultFromObject LsaGetAppliedCAPIDs LsaGetRemoteUserName "
   "LsaLookupAuthenticationPackage LsaLookupPrivilegeName LsaLookupPrivilegeValue LsaManageSidNameMapping LsaQueryDomainInformationPolicy LsaQueryForestTrustInformation "
   "LsaQueryInfoTrustedDomain LsaQueryInformationPolicy LsaQuerySecurityObject LsaRegisterLogonProcess LsaRemovePrivilegesFromAccount LsaRetrievePrivateData LsaSetCAPs "
   "LsaSetDomainInformationPolicy LsaSetInformationPolicy LsaSetInformationTrustedDomain LsaSetSecret LsaSetSecurityObject LsaStorePrivateData MD4Update MD5Update "
   "MIME_GetExtensionW MLLoadLibraryA MLLoadLibraryW MakeSelfRelativeSD MapUserPhysicalPages MapUserPhysicalPagesScatter ModifyWorldTransform MonikerCommonPrefixWith "
   "NTPTimeToNTFileTime NetAlertRaise NetApiBufferReallocate NetAuditClear NetBrowserStatisticsGet NetConfigGetAll NetDfsGetSupportedNamespaceVersion "
   "NetDfsManagerSendSiteInfo NetDfsMove NetDfsRemove NetDfsRemoveRootTarget NetDfsRemoveStdRoot NetDfsSetFtContainerSecurity NetDfsSetSecurity NetDfsSetStdContainerSecurity "
   "NetErrorLogClear NetGetAnyDCName NetGetDCName NetGetJoinInformation NetGroupAddUser NetGroupDelUser NetIsServiceAccount NetLocalGroupAddMember NetLocalGroupDelMember "
   "NetLogonGetTimeServiceParentDomain NetLogonSetServiceBits NetRemoteComputerSupports NetRemoveServiceAccount NetReplExportDirUnlock NetReplGetInfo NetReplImportDirUnlock "
   "NetRplBootDel NetRplGetInfo NetScheduleJobAdd NetScheduleJobDel NetScheduleJobGetInfo NetServerAliasAdd NetServerAliasDel NetServerComputerNameAdd NetServerGetInfo "
   "NetServerTransportAdd NetServerTransportAddEx NetServerTransportDel NetSessionDel NetShareCheck NetShareDel NetShareDelEx NetShareDelSticky NetUseDel NetUserModalsGet "
   "NetWkstaGetInfo NetWkstaTransportDel NetWkstaUserGetInfo NetpAccessCheck NetpGetConfigTStrArray NetpGetConfigValue NetpLogonPutUnicodeString NetpNetBiosAddName "
   "NetpOpenConfigData NetpPackString NetpSetConfigBool NetpSetConfigDword NetpSetConfigTStrArray NetpSetFileSecurity NetpwNameValidate NetpwPathType "
   "NotifyIfTimestampConfigChange NotifyMountMgr NotifyServiceStatusChange NotifyServiceStatusChangeA NotifyServiceStatusChangeW NpGetUserName OACreateTypeLib2 "
   "ObjectCloseAuditAlarmA ObjectCloseAuditAlarmW ObjectDeleteAuditAlarmA ObjectDeleteAuditAlarmW ObtainUserAgentString OemToCharBuffA OemToCharBuffW OffsetClipRgn "
   "OleConvertOLESTREAMToIStorage OleCreateFontIndirect OleCreateFontIndirectExt OleDuplicateData OleGetIconOfClass OleLoadFromStream OleLockRunning OleRegEnumFormatEtc "
   "OleRegGetMiscStatus OleRegGetUserType OleSave OleTranslateAccelerator OleTranslateColor OleTranslateColorExt OpenDriver OpenEncryptedFileRawA OpenEncryptedFileRawW "
   "OpenFile OpenJobObjectA OpenJobObjectW OpenMutexA OpenOrCreateStream OpenPackageInfoByFullName OpenPrinterA OpenPrinterW OpenSCManagerA OpenSCManagerW OpenSemaphoreA "
   "OpenServiceA OpenServiceW OpenThemeDataEx OpenWaitableTimerA OpenWindowStationA PATHOBJ_bEnumClipLines PFXImportCertStore PFXVerifyPassword PackDDElParam "
   "PackageFamilyNameFromFullName PackageFamilyNameFromId PackageFullNameFromId PaintMonitor PathCommonPrefixA PathCommonPrefixW PathCompactPathA PathCompactPathW "
   "PathCreateFromUrlAlloc PathFileExistsDefExtAndAttributesW PathFindOnPathExW PathFindSuffixArrayA PathFindSuffixArrayW PathMatchSpecExA PathMatchSpecExW PathResolve "
   "PathSearchAndQualifyA PathSearchAndQualifyW PathSetDlgItemPathA PathSetDlgItemPathW PathUnExpandEnvStringsA PathUnExpandEnvStringsW PerfAddCounters PerfDeleteCounters "
   "PerfSetCounterSetInfo PerfStartProvider PerfStartProviderEx PlayEnhMetaFile PolyTextOutA PolyTextOutW PowerCreateSetting PowerDebugDumpPowerPolicy "
   "PowerDebugDumpPowerScheme PowerDebugDumpSystemPowerCapabilities PowerDebugDumpSystemPowerPolicy PowerDuplicateScheme PowerGetAdaptiveStandbyDiagnostics "
   "PowerGetOverlaySchemes PowerImportPowerScheme PowerInternalDuplicateScheme PowerInternalImportPowerScheme PowerOpenSystemPowerKey PowerOpenUserPowerKey "
   "PowerReadSecurityDescriptor PowerRegisterSuspendResumeNotification PowerSettingAccessCheckEx PowerUpdateEnvironmentalMonitorState "
   "PowerUpdateEnvironmentalMonitorThresholds PowerWriteSecurityDescriptor PowerWriteSettingAttributes PrepareTape PrintWindow PrivMoveFileIdentityW PrivilegeCheck "
   "ProcessGroupPolicyCompleted PtVisible QueryAllTracesA QueryAllTracesW QueryClsidAssociation QueryContextAttributesA QueryContextAttributesW QueryCredentialsAttributesA "
   "QueryCredentialsAttributesW QueryDosDeviceA QueryDosDeviceW QueryIdleProcessorCycleTimeEx QueryRemoteFonts QueryServiceDynamicInformation QuerySpoolMode QueryWorkingSet "
   "QueryWorkingSetEx QueueUserWorkItem QuirkIsEnabled2Worker QuirkIsEnabledForProcessWorker RIMAreSiblingDevices RIMEnableMonitorMappingForDevice "
   "RIMGetDevicePreparsedDataLockfree RIMGetDeviceProperties RIMGetPhysicalDeviceRect RIMGetSourceProcessId RIMSetExtendedDeviceProperty ReadEncryptedFileRaw "
   "ReadFmtUserTypeStg ReadThreadProfilingData RealChildWindowFromPoint RealGetWindowClass RealGetWindowClassA RealGetWindowClassW RegConnectRegistryA RegConnectRegistryW "
   "RegCopyTreeA RegCopyTreeW RegDeleteKeyValueA RegDeleteKeyValueW RegLoadKeyA RegLoadKeyW RegRenameKey RegRestoreKeyA RegRestoreKeyW RegSaveKeyA RegSaveKeyW "
   "RegSetKeySecurity RegisterDeviceNotificationA RegisterDeviceNotificationW RegisterFormatEnumerator RegisterMediaTypes RegisterPointerInputTargetEx "
   "RegisterPowerSettingNotification RegisterRawInputDevices RegisterServiceCtrlHandlerExA RegisterServiceCtrlHandlerExW RegisterTypeLib RegisterTypeLibForUser "
   "RegisterWaitUntilOOBECompleted ReleaseSemaphoreWhenCallbackReturns RemapProfile RemoveFontResourceExA RemoveFontResourceExW RemoveWindowSubclass ReplacePartitionUnit "
   "ResolveDelayLoadsFromDll ResolveLocaleName ResolveNeighbor RestartDialog RsopResetPolicySettingStatus RtlFillMemory RtlMoveMemory SHAddFromPropSheetExtArray SHAllocShared "
   "SHAnsiToAnsi SHAnsiToUnicode SHAssocEnumHandlers SHAssocEnumHandlersForProtocolByApplication SHClearViewStatePropertyBag SHCreateDefaultContextMenu SHCreateItemFromIDList "
   "SHCreatePropSheetExtArray SHCreateShellItemArrayFromDataObject SHCreateShellItemArrayFromIDLists SHCreateShellItemArrayFromShellItem SHCreateStdEnumFmtEtc "
   "SHCreateStreamOnFileA SHCreateStreamOnFileW SHDeleteValueA SHDeleteValueW SHEmptyRecycleBinA SHEmptyRecycleBinW SHFillRectClr SHGetImageList SHGetItemFromObject "
   "SHGetNameFromIDList SHGetPerScreenResName SHGetRealIDL SHGetRestriction SHGetSetFolderCustomSettings SHGetSetSettings SHGetTemporaryPropertyForItem SHILCreateFromPath "
   "SHInvokeDefaultCommand SHMapPIDLToSystemImageListIndex SHPropertyBag_ReadStrAlloc SHPropertyBag_WriteBSTR SHRegDeleteEmptyUSKeyA SHRegDeleteEmptyUSKeyW "
   "SHRegDeleteUSValueA SHRegDeleteUSValueW SHRegGetIntW SHSendMessageBroadcastA SHSendMessageBroadcastW SHSetLocalizedName SHSetTemporaryPropertyForItem "
   "SHSetUnreadMailCountW SHShellFolderView_Message SHStartNetConnectionDialogW SHStringFromGUIDW SHUnicodeToAnsi SHUnicodeToUnicode SHValidateUNC SNB_UserMarshal "
   "SNB_UserSize SNB_UserUnmarshal STGMEDIUM_UserMarshal STGMEDIUM_UserSize STGMEDIUM_UserUnmarshal STROBJ_bEnum STROBJ_bEnumPositionsOnly SafeArrayAllocDescriptorEx "
   "SafeArrayCreate SafeArrayCreateVector SafeArrayGetElement SafeArrayGetLBound SafeArrayGetUBound SafeArrayPtrOfIndex SafeArrayPutElement SaferRecordEventLogEntry "
   "SaferiCompareTokenLevels SaferiRecordEventLogEntry ScaleValues ScriptCacheGetHeight ScriptIsComplex ScriptRecordDigitSubstitution ScrollBar_MouseMove ScrollChildren "
   "SeciAllocateAndSetIPAddress SendInput SetAccessForIEAppContainer SetActivePwrScheme SetAdditionalForegroundBoostProcesses SetBoundsRect SetClassWord SetCommConfig "
   "SetComputerNameEx2W SetConsoleCursorMode SetConsoleDisplayMode SetConsoleHardwareState SetConsolePalette SetCurrentConsoleFontEx SetDefaultCommConfigA "
   "SetDefaultCommConfigW SetDialogControlDpiChangeBehavior SetDialogDpiChangeBehavior SetFeatureReportResponse SetFileAttributesTransactedA SetFileAttributesTransactedW "
   "SetFileIoOverlappedRange SetFileSecurityA SetFileSecurityW SetFileValidData SetFullscreenMagnifierOffsetsDWMUpdated SetJobNamedProperty SetLayoutWidth SetLocaleInfoA "
   "SetLocaleInfoW SetMagicColors SetMiterLimit SetNetworkInformation SetPixelFormat SetPointerDeviceInputSpace SetProcessDefaultCpuSetMasks SetProcessDefaultCpuSets "
   "SetProcessDynamicEHContinuationTargets SetProcessDynamicEnforcedCetCompatibleRanges SetProcessMitigationPolicy SetProcessPreferredUILanguages SetProtectedPolicy "
   "SetServiceObjectSecurity SetStdHandleEx SetSuspendState SetSysColors SetSysColorsTemp SetSystemFileCacheSize SetTapeParameters SetTextJustification SetThreadGroupAffinity "
   "SetThreadIdealProcessorEx SetThreadPreferredUILanguages SetThreadSelectedCpuSetMasks SetThreadSelectedCpuSets SetThreadpoolWait SetUrlCacheEntryInfoA "
   "SetUrlCacheEntryInfoW SetUserObjectSecurity SetWindowBand SetWindowRgnEx SetWindowTheme SetWindowWord SetXStateFeaturesMask SetupComm SetupConfigureWmiFromInfSectionA "
   "SetupConfigureWmiFromInfSectionW SetupCreateDiskSpaceListA SetupCreateDiskSpaceListW SetupDecompressOrCopyFileA SetupDecompressOrCopyFileW SetupDiBuildDriverInfoList "
   "SetupDiCallClassInstaller SetupDiDeleteDeviceInterfaceRegKey SetupDiDestroyDriverInfoList SetupDiGetClassImageIndex SetupDiGetClassImageListExA "
   "SetupDiGetClassImageListExW SetupDiGetDeviceInstallParamsA SetupDiGetDeviceInstallParamsW SetupDiGetSelectedDriverA SetupDiGetSelectedDriverW SetupDiLoadClassIcon "
   "SetupDiReportAdditionalSoftwareRequested SetupDiReportDriverNotFoundError SetupDiReportDriverPackageImportationError SetupDiReportGenericDriverInstalled "
   "SetupDiSelectOEMDrv SetupDiSetDeviceInstallParamsA SetupDiSetDeviceInstallParamsW SetupDiSetSelectedDriverA SetupDiSetSelectedDriverW SetupFindNextMatchLineA "
   "SetupFindNextMatchLineW SetupGetFileQueueCount SetupGetIntField SetupInstallLogCloseEventGroup SetupInstallServicesFromInfSectionA SetupInstallServicesFromInfSectionW "
   "SetupOpenAppendInfFileA SetupOpenAppendInfFileW SetupPrepareQueueForRestoreA SetupPrepareQueueForRestoreW SetupPromptReboot SetupQuerySourceListA SetupQuerySourceListW "
   "SetupQueueDeleteA SetupQueueDeleteW SetupRemoveFileLogEntryA SetupRemoveFileLogEntryW SetupSetDirectoryIdA SetupSetDirectoryIdW SetupSetFileQueueAlternatePlatformA "
   "SetupSetFileQueueAlternatePlatformW SetupSetFileQueueFlags SetupSetSourceListA SetupSetSourceListW SetupUninstallNewlyCopiedInfs SetupUninstallOEMInfA "
   "SetupUninstallOEMInfW SetupVerifyInfFileA SetupVerifyInfFileW SfmDxBindSwapChain SfmDxQuerySwapChainBindingStatus SheConvertPathW SheFullPathA SheFullPathW SheGetDirExW "
   "ShellHookProc ShellMigrateWindow Shell_GetCachedImageIndex Shell_GetCachedImageIndexA Shell_GetCachedImageIndexW ShowHideMenuCtl ShowScrollBar ShowX509EncodedCertificate "
   "ShutdownBlockReasonQuery SortGetHandle SspiExcludePackage SspiMarshalAuthIdentity SspiUnmarshalAuthIdentity StartDocPrinterA StartDocPrinterW StartServiceA StartServiceW "
   "StartTraceA StartTraceW StgCreatePropSetStg StrCatBuffA StrCatBuffW StrChrNIW StrChrNW StrCmpNA StrCmpNCA StrCmpNCW StrCmpNIA StrCmpNICA StrCmpNICW StrCmpNIW StrCmpNW "
   "StrCpyNW StrFormatByteSizeA StrNCatA StrNCatW StrNCmpA StrNCmpIA StrNCmpIW StrNCmpW StrRChrA StrRChrIA StrRChrIW StrRChrW StrRStrA StrRStrIA StrRStrIW StrRStrW "
   "StrRetToBSTR StrRetToStrA StrRetToStrW StrStrNIW StrStrNW StrToInt64ExA StrToInt64ExW StrToIntExA StrToIntExW SwitchDesktopWithFade SysReAllocStringLen SystemFunction001 "
   "SystemFunction002 SystemFunction004 SystemFunction005 SystemFunction008 SystemFunction009 SystemFunction010 SystemFunction011 SystemFunction012 SystemFunction013 "
   "SystemFunction014 SystemFunction015 SystemFunction016 SystemFunction017 SystemFunction018 SystemFunction019 SystemFunction020 SystemFunction021 SystemFunction022 "
   "SystemFunction023 SystemFunction024 SystemFunction025 SystemFunction026 SystemFunction027 SystemFunction034 SystemFunction040 SystemFunction041 TermsrvOpenRegEntry "
   "TermsrvRestoreKey TermsrvSetKeySecurity TraceEvent TranslateAccelerator TrySubmitThreadpoolCallback UnregisterIdleTask UpdateWindowTransform UrlCacheCheckEntriesExist "
   "UrlCacheFreeGlobalSpace UrlCacheGetEntryInfo UrlCacheGetGlobalCacheSize UrlCacheSetGlobalLimit UrlCompareA UrlCompareW UrlFixupW UrlHashA UrlHashW "
   "UsePinForEncryptedFilesA UsePinForEncryptedFilesW UserClientDllInitialize UserHandleGrantAccess UtConvertDvtd16toDvtd32 UtConvertDvtd32toDvtd16 VARIANT_UserMarshal "
   "VARIANT_UserSize VARIANT_UserUnmarshal VarAdd VarAnd VarBoolFromCy VarBoolFromDate VarBoolFromDisp VarBoolFromI8 VarBoolFromR8 VarBoolFromUI8 VarBstrCat VarCat VarCyAbs "
   "VarCyFix VarCyFromDate VarCyFromDisp VarCyFromI8 VarCyFromR8 VarCyFromUI8 VarCyInt VarCyNeg VarDateFromCy VarDateFromDisp VarDateFromI8 VarDateFromR8 VarDateFromUI8 "
   "VarDateFromUdate VarDecAdd VarDecCmpR8 VarDecDiv VarDecFromCy VarDecFromDate VarDecFromDisp VarDecFromI8 VarDecFromR8 VarDecFromUI8 VarDecMul VarDecRound VarDecSub VarDiv "
   "VarEqv VarI1FromCy VarI1FromDate VarI1FromDisp VarI1FromI8 VarI1FromR8 VarI1FromUI8 VarI2FromCy VarI2FromDate VarI2FromDisp VarI2FromI8 VarI2FromR8 VarI2FromUI8 "
   "VarI4FromCy VarI4FromDate VarI4FromDisp VarI4FromI8 VarI4FromR8 VarI4FromUI8 VarI8FromCy VarI8FromDate VarI8FromDisp VarI8FromR8 VarI8FromUI8 VarIdiv VarImp VarMod VarMul "
   "VarOr VarPow VarR4CmpR8 VarR4FromCy VarR4FromDate VarR4FromDisp VarR4FromI8 VarR4FromR8 VarR4FromUI8 VarR8FromCy VarR8FromDate VarR8FromDisp VarR8FromI8 VarR8FromUI8 "
   "VarRound VarSub VarUI1FromCy VarUI1FromDate VarUI1FromDisp VarUI1FromI8 VarUI1FromR8 VarUI1FromUI8 VarUI2FromCy VarUI2FromDate VarUI2FromDisp VarUI2FromI8 VarUI2FromR8 "
   "VarUI2FromUI8 VarUI4FromCy VarUI4FromDate VarUI4FromDisp VarUI4FromI8 VarUI4FromR8 VarUI4FromUI8 VarUI8FromCy VarUI8FromDate VarUI8FromDisp VarUI8FromI8 VarUI8FromR8 "
   "VarXor VariantTimeToSystemTime VerLanguageNameA VerLanguageNameW VirtualBufferExceptionHandler WNetAddConnectionA WNetAddConnectionW WNetCancelConnection2A "
   "WNetCancelConnection2W WNetDirectoryNotifyA WNetDirectoryNotifyW WNetFMXEditPerm WNetGetConnection2A WNetGetConnection2W WNetGetConnectionA WNetGetConnectionW "
   "WNetGetDirectoryTypeA WNetGetDirectoryTypeW WNetGetProviderNameA WNetGetProviderNameW WNetGetResourceParentA WNetGetResourceParentW WNetGetUserA WNetGetUserW "
   "WNetSetConnectionA WNetSetConnectionW WNetSetLastErrorA WNetSetLastErrorW WSADuplicateSocketA WSADuplicateSocketW WSAEnumProtocolsA WSAEnumProtocolsW WSAGetQOSByName "
   "WSAGetServiceClassNameByClassIdA WSAGetServiceClassNameByClassIdW WSAHtonl WSAHtons WSALookupServiceBeginA WSALookupServiceBeginW WSANtohl WSANtohs WSAPoll "
   "WSAProviderConfigChange WSASetServiceA WSASetServiceW WSCDeinstallProviderEx WSCWriteProviderOrderEx WTSDisconnectSession WTSFreeMemoryExA WTSFreeMemoryExW "
   "WTSLogoffSession WTSRegisterSessionNotificationEx WTSTerminateProcess WTSVirtualChannelOpen WTSVirtualChannelOpenEx WTSWaitSystemEvent WahEnumerateHandleContexts "
   "WaitCommEvent WerRegisterFile WerRegisterFileWorker WinHttpConnectionGetProxyInfo WinHttpConnectionSetPolicyEntries WinHttpConnectionSetProxyInfo "
   "WinHttpWriteProxySettings WmiMofEnumerateResourcesA WmiMofEnumerateResourcesW WmiOpenBlock WmiQueryAllDataA WmiQueryAllDataW Wow64GetThreadSelectorEntry "
   "WriteEncryptedFileRaw WriteFmtUserTypeStg WritePrivateProfileSectionA WritePrivateProfileSectionW WriteProfileStringA WriteProfileStringW auxGetDevCapsA auxGetDevCapsW "
   "gethostbyaddr joyGetDevCapsA joyGetDevCapsW lstrcpyn mciDriverNotify mciGetErrorStringA mciGetErrorStringW mciLoadCommandResource mciSetYieldProc midiConnect "
   "midiDisconnect midiInAddBuffer midiInGetDevCapsA midiInGetDevCapsW midiInGetErrorTextA midiInGetErrorTextW midiInPrepareHeader midiInUnprepareHeader midiOutGetDevCapsA "
   "midiOutGetDevCapsW midiOutGetErrorTextA midiOutGetErrorTextW midiOutLongMsg midiOutPrepareHeader midiOutUnprepareHeader midiStreamOut midiStreamPosition "
   "midiStreamProperty mixerGetControlDetailsA mixerGetControlDetailsW mixerGetDevCapsA mixerGetDevCapsW mixerGetID mixerGetLineControlsA mixerGetLineControlsW "
   "mixerGetLineInfoA mixerGetLineInfoW mixerSetControlDetails mmDrvInstall mmTaskCreate mmioAdvance mmioAscend mmioCreateChunk mmioGetInfo mmioInstallIOProcA "
   "mmioInstallIOProcW mmioOpenA mmioOpenW mmioRead mmioSeek mmioSetInfo mmioWrite pSetupAddTagToGroupOrderListEntry pSetupAppendPath pSetupCloseTextLogSection "
   "pSetupDiInvalidateHelperModules pSetupGetDriverDate pSetupGetDriverVersion pSetupInfSetDigitalSignatureInfo pSetupInstallCatalog pSetupSetDriverPackageRestorePoint "
   "pSetupShouldDeviceBeExcluded pSetupStringFromGuid pSetupStringTableAddString pSetupStringTableLookUpString pSetupUnmapAndCloseFile pSetupWriteLogError waveInAddBuffer "
   "waveInGetDevCapsA waveInGetDevCapsW waveInGetErrorTextA waveInGetErrorTextW waveInGetPosition waveInPrepareHeader waveInUnprepareHeader "},
  {4,
   " ADVANCEDSETUPDIALOG AccNotifyTouchInteraction AccessibleObjectFromPoint AccessibleObjectFromWindow AddFontMemResourceEx AddPortExA AddPortExW AddPrintProcessorA "
   "AddPrintProcessorW AddPrinterConnection2A AddPrinterConnection2W AddPrinterDriverExA AddPrinterDriverExW AddUsersToEncryptedFileEx AdvancedSetupDialog AlignRects "
   "AllocateAndGetIpAddrTableFromStack AllocateUserPhysicalPagesNuma AnimatePalette AppCacheFinalize AppCompat_RunDLLW AssocCreateForClasses AssocGetPerceivedType "
   "AssocMakeProgid AuditComputeEffectivePolicyBySid AuditComputeEffectivePolicyByToken AuditEnumerateSubCategories AuditQueryPerUserPolicy AvRtCreateThreadOrderingGroup "
   "BCryptEnumAlgorithms BCryptEnumProviders BCryptFinishHash BCryptGenerateKeyPair BCryptHashData BCryptOpenAlgorithmProvider BCryptQueryContextConfiguration "
   "BCryptRemoveContextFunction BCryptSecretAgreement BaseCheckAppcompatCache BaseCheckAppcompatCacheWorker BaseFormatObjectAttributes BaseRegDeleteKeyEx BaseRegSaveKeyEx "
   "BaseUpdateVDMEntry BasepAllocateActivationContextActivationBlock BasepCheckAppCompat BasepGetComputerNameFromNtPath BasepNotifyLoadStringResource BindMoniker "
   "BuildIoRingRegisterBuffers BuildIoRingRegisterFileHandles CCSetScrollInfo CIDLData_CreateFromIDArray CMP_GetBlockedDriverInfo CM_Add_Empty_Log_Conf CM_Add_ID_ExA "
   "CM_Add_ID_ExW CM_Create_DevNodeA CM_Create_DevNodeW CM_Delete_DevNode_Key_Ex CM_Enumerate_Classes_Ex CM_Enumerate_EnumeratorsA CM_Enumerate_EnumeratorsW "
   "CM_Free_Res_Des_Ex CM_Get_Child_Ex CM_Get_Class_Key_NameA CM_Get_Class_Key_NameW CM_Get_Class_NameA CM_Get_Class_NameW CM_Get_Depth_Ex CM_Get_DevNode_Status "
   "CM_Get_Device_IDA CM_Get_Device_IDW CM_Get_Device_ID_ListA CM_Get_Device_ID_ListW CM_Get_Device_ID_List_Size_ExA CM_Get_Device_ID_List_Size_ExW CM_Get_Device_ID_Size_Ex "
   "CM_Get_Device_Interface_List_SizeA CM_Get_Device_Interface_List_SizeW CM_Get_First_Log_Conf_Ex CM_Get_HW_Prof_FlagsA CM_Get_HW_Prof_FlagsW "
   "CM_Get_Hardware_Profile_Info_ExA CM_Get_Hardware_Profile_Info_ExW CM_Get_Log_Conf_Priority_Ex CM_Get_Next_Log_Conf_Ex CM_Get_Parent_Ex CM_Get_Res_Des_Data "
   "CM_Get_Res_Des_Data_Size_Ex CM_Get_Sibling_Ex CM_Intersect_Range_List CM_Locate_DevNode_ExA CM_Locate_DevNode_ExW CM_Merge_Range_List CM_Move_DevNode_Ex CM_Next_Range "
   "CM_Query_Arbitrator_Free_Size CM_Set_DevNode_Problem_Ex CM_Set_HW_Prof_FlagsA CM_Set_HW_Prof_FlagsW CallNextHookEx CertAddCRLContextToStore CertAddCRLLinkToStore "
   "CertAddCTLContextToStore CertAddCTLLinkToStore CertAddCertificateContextToStore CertAddCertificateLinkToStore CertAddStoreToCollection CertControlStore "
   "CertEnumPhysicalStore CertEnumSubjectInSortedCTL CertEnumSystemStore CertGetCRLContextProperty CertGetCRLFromStore CertGetCTLContextProperty "
   "CertGetCertificateContextProperty CertGetEnhancedKeyUsage CertGetIntendedKeyUsage CertGetIssuerCertificateFromStore CertGetStoreProperty CertIsRDNAttrsInCertificateName "
   "CertIsValidCRLForCertificate CertRDNValueToStrA CertRDNValueToStrW CertRegisterSystemStore CertSerializeCRLStoreElement CertSerializeCTLStoreElement "
   "CertSerializeCertificateStoreElement CertSetCRLContextProperty CertSetCTLContextProperty CertSetCertificateContextProperty CertSetStoreProperty CertVerifyCRLRevocation "
   "CertVerifyCertificateChainPolicy ChangeTimerQueueTimer CharPrevExA CheckColorsInGamut CheckTokenMembershipEx ChildWindowFromPointEx CliImmSetHotKey "
   "CoCreateObjectInContext CoDecodeProxy CoGetInterceptor CoGetObject CoInternetGetSecurityUrl CoInternetGetSecurityUrlEx CoInternetIsFeatureEnabledForIUri "
   "CoInternetIsFeatureEnabledForUrl CoInternetIsFeatureZoneElevationEnabled CollectLsaPerformanceData ColorCorrectPalette ColorRGBToHLS ConfigureOPMProtectedOutput "
   "ControlServiceExA ControlServiceExW Control_RunDLL Control_RunDLLA Control_RunDLLAsUserW Control_RunDLLW ConvertAnsiDevModeToUnicodeDevmode "
   "ConvertRemoteInterfaceLuidToAlias ConvertUnicodeDevModeToAnsiDevmode CreateAsyncBindCtx CreateDataCache CreateDirectoryTransactedA CreateDirectoryTransactedW "
   "CreateEnhMetaFileA CreateEnhMetaFileW CreateGroupEx CreateHardLinkTransactedA CreateHardLinkTransactedW CreateIUriBuilder CreateMD5SSOHash CreateMailslotA CreateMailslotW "
   "CreatePolyPolygonRgn CreateProfile CreateScalableFontResourceA CreateScalableFontResourceW CreateScaledCompatibleBitmap CreateStatusWindow CreateStatusWindowA "
   "CreateStatusWindowW CreateStdAccessibleObject CreateStdDispatch CreateStdProgressIndicator CreateSymbolicLinkTransactedA CreateSymbolicLinkTransactedW CreateSystemThreads "
   "CreateTapePartition CreateThreadpoolIo CreateURLMonikerEx CreateURLMonikerEx2 CreateUri CreateWindowStationA CredEnumerateA CredEnumerateW CredFindBestCredentialA "
   "CredFindBestCredentialW CredParseUserNameWithType CredReadA CredReadDomainCredentialsA CredReadDomainCredentialsW CredReadW CredRenameA CredRenameW CredRestoreCredentials "
   "CredUnmarshalTargetInfo CredpConvertCredential CredpConvertTargetInfo CryptDuplicateHash CryptDuplicateKey CryptEnumOIDInfo CryptGenKey CryptGetAsyncParam "
   "CryptGetDefaultOIDDllList CryptHashData CryptImportPublicKeyInfo CryptMsgControl CryptMsgCountersign CryptMsgUpdate CryptRegisterDefaultOIDFunction CryptSetAsyncParam "
   "CryptSetHashParam CryptSetKeyParam CryptSetProvParam CryptSetProviderExA CryptSetProviderExW CtfImmDispatchDefImeMessage DAD_DragEnterEx2 DEVICEMODE DPA_LoadStream "
   "DPA_SaveStream DavGetExtendedError DdCreateFullscreenSprite DdeAddData DdeConnect DdeGetData DdeInitializeA DdeInitializeW DdeNameService DecryptMessage DefMDIChildProcA "
   "DefMDIChildProcW DefSubclassProc DeleteIE3Cache DeleteLinkFile DeleteProfileDirectory2 DeleteUrlCacheGroup DescribePixelFormat DeviceMode DispGetIDsOfNames "
   "DispatchAPICall DlgDirSelectComboBoxExA DlgDirSelectComboBoxExW DlgDirSelectExA DlgDirSelectExW DoDragDrop DragQueryFile DragQueryFileA DragQueryFileW DrawAnimatedRects "
   "DrawCaption DrawEscape DrawFrame DrawFrameControl DrawScrollBar DrawSizeBox DrawStatusText DrawStatusTextA DrawStatusTextW DrawThemeParentBackgroundEx "
   "DsAddressToSiteNamesA DsAddressToSiteNamesW DsEnumerateDomainTrustsA DsEnumerateDomainTrustsW DsGetDcNextA DsGetDcNextW DsGetForestTrustInformationW "
   "DsMergeForestTrustInformationW DsRoleAbortDownlevelServerUpgrade DsRoleDnsNameToFlatName DuplicateConsoleHandle DwmGetWindowAttribute DwmRenderGesture "
   "DwmSetIconicLivePreviewBitmap DwmSetWindowAttribute DwmTetherContact EncryptMessage EndGdiRendering EngCreateDeviceBitmap EngCreateDeviceSurface EngFindResource "
   "EnumCalendarInfoA EnumCalendarInfoExA EnumCalendarInfoExW EnumCalendarInfoW EnumDateFormatsExEx EnumDisplaySettingsExA EnumFontsA EnumFontsW EnumJobNamedProperties "
   "EnumLanguageGroupLocalesA EnumLanguageGroupLocalesW EnumMRUListW EnumMetaFile EnumObjects EnumProcessModules EnumResourceNamesA EnumResourceNamesW EnumSystemLocalesEx "
   "EnumTimeFormatsEx EnumerateLocalComputerNamesA EnumerateLocalComputerNamesW EudcLoadLinkW EvaluateProximityToPolygon EventRegister ExpandEnvironmentStringsForUserA "
   "ExpandEnvironmentStringsForUserW ExportSecurityContext ExtractAssociatedIconExA ExtractAssociatedIconExW FaultInIEFeature FindFirstFileNameW "
   "FindFirstPrinterChangeNotification FindFirstStreamW FindFirstUrlCacheContainerA FindFirstUrlCacheContainerW FindMediaTypeClass FindNextPrinterChangeNotification "
   "FixBrushOrgEx FlatSB_GetScrollRange FlatSB_SetScrollInfo FlatSB_SetScrollPos FlatSB_SetScrollProp FloodFill FlushTraceA FlushTraceW FormatApplicationUserModelId "
   "GdiAddGlsRecord GdiConsoleTextOut GdiConvertBitmapV5 GdiDescribePixelFormat GdiGetDevmodeForPage GdiGetSpoolMessage GdipAddPathClosedCurve2 GdipAddPathClosedCurve2I "
   "GdipAddPathCurve2 GdipAddPathCurve2I GdipBitmapGetPixel GdipBitmapSetPixel GdipCreateAdjustableArrowCap GdipCreateBitmapFromGraphics GdipCreateHatchBrush "
   "GdipCreateMetafileFromWmf GdipCreatePathGradient GdipCreatePathGradientI GdipCreatePen1 GdipCreatePen2 GdipDrawBeziers GdipDrawBeziersI GdipDrawCachedBitmap "
   "GdipDrawClosedCurve GdipDrawClosedCurveI GdipDrawCurve GdipDrawCurveI GdipDrawImage GdipDrawImageI GdipDrawImagePoints GdipDrawImagePointsI GdipDrawLines GdipDrawLinesI "
   "GdipDrawPolygon GdipDrawPolygonI GdipDrawRectangles GdipDrawRectanglesI GdipFillClosedCurve GdipFillClosedCurveI GdipFillPolygon2 GdipFillPolygon2I GdipFillRectangles "
   "GdipFillRectanglesI GdipGetAllPropertyItems GdipGetEncoderParameterList GdipGetFontCollectionFamilyList GdipGetLineBlend GdipGetLinePresetBlend GdipGetPathGradientBlend "
   "GdipGetPathGradientPresetBlend GdipGetPathWorldBounds GdipGetPathWorldBoundsI GdipGetPropertyItem GdipGetRegionData GdipGetRegionScans GdipGetRegionScansI "
   "GdipGetStringFormatTabStops GdipIsEqualRegion GdipIsVisiblePoint GdipIsVisiblePointI GdipPathIterNextMarker GdipPathIterNextSubpathPath GdipSaveImageToFile "
   "GdipSaveImageToStream GdipScaleLineTransform GdipScaleMatrix GdipScalePathGradientTransform GdipScalePenTransform GdipScaleTextureTransform GdipScaleWorldTransform "
   "GdipSetImageAttributesGamma GdipSetImageAttributesOutputChannel GdipSetImageAttributesOutputChannelColorProfile GdipSetImageAttributesThreshold "
   "GdipSetImageAttributesWrapMode GdipSetLineBlend GdipSetLinePresetBlend GdipSetPathGradientBlend GdipSetPathGradientPresetBlend GdipSetPenLineCap197819 "
   "GdipSetStringFormatTabStops GdipShearMatrix GdipTranslateLineTransform GdipTranslateMatrix GdipTranslatePathGradientTransform GdipTranslatePenTransform "
   "GdipTranslateTextureTransform GdipTranslateWorldTransform GdipWidenPath GetAppContainerAce GetApplicationRestartSettings GetApplicationRestartSettingsWorker "
   "GetAsymmetricEncryptionInterface GetAuditedPermissionsFromAclA GetAuditedPermissionsFromAclW GetCalendarDaysInMonth GetCalendarWeekNumber GetCertificate "
   "GetCertificateByHandle GetCharABCWidthsA GetCharABCWidthsFloatW GetCharABCWidthsW GetCharWidthFloatA GetCharWidthFloatW GetCipherInterface GetConsoleAliasA "
   "GetConsoleAliasW GetConsoleFontInfo GetCurrentPackageInfo GetDIBColorTable GetDiskInfoA GetDpiForMonitorInternal GetEraNameCountedString GetFileAttributesTransactedA "
   "GetFileAttributesTransactedW GetFileMUIInfo GetFileVersionInfoA GetFileVersionInfoW GetFirmwareEnvironmentVariableA GetFirmwareEnvironmentVariableW GetFontResourceInfo "
   "GetFontResourceInfoW GetGeoInfoEx GetHashInterface GetJobNamedPropertyValue GetLayeredWindowAttributes GetLongPathNameTransactedA GetLongPathNameTransactedW "
   "GetMagnificationLensCtxInformation GetMappedFileNameA GetMappedFileNameW GetMarkOfTheWeb GetMenuBarInfo GetModuleInformation GetNumaNodeProcessorMask2 "
   "GetOverlappedAccessResults GetOwnerModuleFromTcp6Entry GetOwnerModuleFromTcpEntry GetOwnerModuleFromUdp6Entry GetOwnerModuleFromUdpEntry GetP3PPolicy "
   "GetPackageApplicationIds GetPackagePath GetPaletteEntries GetPath GetPhysicalMonitors GetPointerFrameInfoHistory GetPointerFramePenInfoHistory "
   "GetPointerFrameTouchInfoHistory GetPrintOutputInfo GetPrivateProfileSectionA GetPrivateProfileSectionW GetProcessDefaultCpuSetMasks GetProcessDefaultCpuSets "
   "GetProcessInformation GetProcessMitigationPolicy GetProcessPreferredUILanguages GetRTTAndHopCount GetRawInputDeviceInfoA GetRawInputDeviceInfoW GetScrollRange "
   "GetSecretAgreementInterface GetServiceDisplayNameA GetServiceDisplayNameW GetServiceKeyNameA GetServiceKeyNameW GetSignatureInterface GetStateFolder "
   "GetStringConditionFromBinary GetSystemAppDataKey GetSystemPaletteEntries GetSystemPreferredUILanguages GetTapeParameters GetTextExtentPointI GetThemeDocumentationProperty "
   "GetThemeSysString GetThreadInformation GetThreadPreferredUILanguages GetThreadSelectedCpuSetMasks GetThreadSelectedCpuSets GetTouchInputInfo GetUserPreferredUILanguages "
   "GetVolumePathNamesForVolumeNameA GetVolumePathNamesForVolumeNameW GetWindowSubclass HT_Get8BPPFormatPalette HashData HeapCreateTagsW HeapExtend HkOleRegisterObject "
   "HttpAddRequestHeadersA HttpAddRequestHeadersW HttpEndRequestA HttpEndRequestW HttpGetTunnelSocket HttpWebSocketClose HttpWebSocketSend HttpWebSocketShutdown "
   "IUnknown_QueryService IUnknown_QueryServicePropertyBag I_BrowserQueryOtherDomains I_BrowserSetNetlogonState I_CertFinishSslHandshake I_CertUpdateStore "
   "I_CryptCreateLruEntry I_CryptFindSmartCardCertInStore I_NetDfsDeleteExitPoint I_NetDfsGetFtServers I_NetDfsSetLocalVolumeState I_NetGetDCList I_NetLogonControl "
   "I_NetNameValidate I_NetPathType I_NetServerReqChallenge I_NetServerSetServiceBits I_ScSendTSMessage IdentifyCodeAuthzLevelW ImageList_BeginDrag ImageList_CoCreateInstance "
   "ImageList_ReadEx ImageList_Replace ImageList_SetDragCursorImage ImmConfigureIMEA ImmConfigureIMEW ImmCreateSoftKeyboard ImmEscapeA ImmEscapeW ImmGetCandidateListA "
   "ImmGetCandidateListW ImmGetCompositionStringA ImmGetGuideLineA ImmGetGuideLineW ImmGetHotKey ImmIsUIMessageA ImmIsUIMessageW ImmNotifyIME ImmRegisterWordA "
   "ImmRegisterWordW ImmSetHotKey ImmTranslateMessage ImmUnregisterWordA ImmUnregisterWordW ImportSecurityContextA ImportSecurityContextW InitializeContext InstallHinfSection "
   "InstallHinfSectionA InstallHinfSectionW InternetAlgIdToStringA InternetAlgIdToStringW InternetCanonicalizeUrlA InternetCanonicalizeUrlW InternetConfirmZoneCrossing "
   "InternetConfirmZoneCrossingA InternetConfirmZoneCrossingW InternetCrackUrlA InternetCrackUrlW InternetCreateUrlA InternetCreateUrlW InternetEnumPerSiteCookieDecisionA "
   "InternetEnumPerSiteCookieDecisionW InternetGetConnectedStateEx InternetGetConnectedStateExA InternetGetConnectedStateExW InternetGetCookieA InternetGetCookieW "
   "InternetQueryOptionW InternetReadFileExA InternetReadFileExW InternetSecurityProtocolToStringA InternetSecurityProtocolToStringW InternetSetOptionW "
   "InternetTimeFromSystemTime InternetTimeFromSystemTimeA InternetTimeFromSystemTimeW InternetWriteFile InternetWriteFileExA InternetWriteFileExW IntlPercentEncodeNormalize "
   "IntlStrEqWorkerA IntlStrEqWorkerW IsAccelerator IsCalendarLeapMonth IsValidEnhMetaRecordOffExt K32GetMappedFileNameA K32GetMappedFileNameW K32GetModuleInformation "
   "LBItemFromPt LPSAFEARRAY_Marshal LPSAFEARRAY_Size LPSAFEARRAY_Unmarshal LaunchMSHelp_RunDLLW LoadCurrentPwrScheme LoadIconMetric LoadStringBaseW LookupPrivilegeNameA "
   "LookupPrivilegeNameW LsaAddAccountRights LsaCreateAccount LsaCreateSecret LsaCreateTrustedDomain LsaEnumerateAccountRights LsaEnumerateAccountsWithUserRight "
   "LsaInvokeTrustScanner LsaLookupPrivilegeDisplayName LsaOpenAccount LsaOpenPolicy LsaOpenPolicySce LsaOpenSecret LsaOpenTrustedDomain LsaOpenTrustedDomainByName "
   "LsaQueryCAPs LsaQueryForestTrustInformation2 LsaQueryTrustedDomainInfo LsaQueryTrustedDomainInfoByName LsaSetTrustedDomainInfoByName LsaSetTrustedDomainInformation "
   "MakeSignature MapResourceToPolicy MenuItemFromPoint MergeLegacyPwrScheme MkParseDisplayName MkParseDisplayNameEx ModerncoreCreateICW MonikerRelativePathTo NetAccessAdd "
   "NetAccessGetInfo NetAccessGetUserPerms NetAddServiceAccount NetAlertRaiseEx NetConfigGet NetDfsAddStdRoot NetDfsAddStdRootForced NetDfsGetDcAddress "
   "NetDfsGetFtContainerSecurity NetDfsGetSecurity NetDfsGetStdContainerSecurity NetDfsRemoveFtRoot NetEnumerateServiceAccounts NetFileGetInfo NetGetDisplayInformationIndex "
   "NetGroupAdd NetGroupGetInfo NetLocalGroupAdd NetLocalGroupGetInfo NetMessageNameGetInfo NetQueryServiceAccount NetReplExportDirAdd NetReplExportDirGetInfo "
   "NetReplImportDirAdd NetReplImportDirGetInfo NetReplSetInfo NetRequestOfflineDomainJoin NetRplAdapterAdd NetRplBootAdd NetRplConfigAdd NetRplProfileAdd NetRplProfileClone "
   "NetRplProfileGetInfo NetRplSetInfo NetRplSetSecurity NetRplVendorAdd NetRplWkstaAdd NetRplWkstaGetInfo NetServerSetInfo NetServiceGetInfo NetShareAdd NetShareGetInfo "
   "NetUnjoinDomain NetUseAdd NetUseGetInfo NetUserAdd NetUserChangePassword NetUserGetInfo NetUserModalsSet NetWkstaSetInfo NetWkstaTransportAdd NetWkstaUserSetInfo "
   "NetpAllocConfigName NetpAssertFailed NetpGetConfigBool NetpGetConfigDword NetpGetFileSecurity NetpMergeFtinfo NetpNetBiosCall NetpNetBiosSend NetpParmsQueryUserProperty "
   "NetpParmsQueryUserPropertyWithLength NetpStringToNetBiosName NetpwNameCompare NetpwPathCompare NhGetGuidFromInterfaceName NlsEventDataDescCreate NotifyCompartmentChange "
   "NotifyNetworkConnectivityHintChange NotifyTeredoPortChange NotifyWinEvent ObjectFromLresult OleCreateDefaultHandler OleCreatePictureIndirect OleCreatePictureIndirectExt "
   "OleDraw OleLoad OleMetafilePictFromIconAndLabel OpenAs_RunDLL OpenAs_RunDLLA OpenAs_RunDLLW OpenConsoleW OpenConsoleWStub OpenDesktopA OpenPrinter2A OpenPrinter2W "
   "OpenRegStream OpenThreadDesktop Options_RunDLL Options_RunDLLA Options_RunDLLW PATHOBJ_vEnumStartClipLines PFXExportCertStore PFXExportCertStore2 PackageIdFromFullName "
   "ParseX509EncodedCertificateForListBoxEntry PathCompactPathExA PathCompactPathExW PathCreateFromUrlA PathCreateFromUrlW PathUnExpandEnvStringsForUserW "
   "PathYetAnotherMakeUniqueName PerfCollect PerfCreateInstance PerfDecrementULongCounterValue PerfEnumerateCounterSet PerfIncrementULongCounterValue PerfQueryCounterData "
   "PerfQueryCounterInfo PerfQueryInstance PerfSetCounterRefValue PerfSetULongCounterValue PickIconDlg PifMgr_OpenProperties PlayEnhMetaFileRecord PlayMetaFileRecord PolyDraw "
   "PolyPolyline PowerCreatePossibleSetting PowerDebugDifPowerPolicies PowerDebugDifSystemPowerPolicies PowerReadProfileAlias PowerReadValueIncrement PowerReadValueMax "
   "PowerReadValueMin PowerRegisterForEffectivePowerModeNotifications PowerSetUserAwayPrediction PowerSettingRegisterNotification PowerWriteACProfileIndex "
   "PowerWriteDCProfileIndex PowerWriteValueIncrement PowerWriteValueMax PowerWriteValueMin PrepareDiscForBurnRunDllW PrintersGetCommand_RunDLL PrintersGetCommand_RunDLLA "
   "PrintersGetCommand_RunDLLW PrivacySetZonePreferenceW ProcessGroupPolicyCompletedEx ProcessIdleTasksW ProcessTrace PssCaptureSnapshot PssQuerySnapshot QISearch "
   "QueryAssociations QueryFullProcessImageNameA QueryIoRateControlInformationJobObject QueryServiceConfigA QueryServiceConfigW QueryServiceLockStatusA "
   "QueryServiceLockStatusW QuerySystemGestureStatus QueryTraceA QueryTraceW QueryWin31IniFilesMappedToRegistry QueueUserAPC2 QuirkIsEnabledForPackageWorker "
   "RIMGetDevicePreparsedData RIMUpdateInputObserverRegistration ReOpenFile ReadPrinter RegConnectRegistryExA RegConnectRegistryExW RegGetKeySecurity RegOpenUserClassesRoot "
   "RegQueryValueW RegReplaceKeyA RegReplaceKeyW RegSaveKeyExA RegSaveKeyExW RegisterActiveObject RegisterActiveObjectExt RegisterApplicationRecoveryCallback "
   "RegisterBindStatusCallback RegisterHotKey RegisterIdleTask ReportJobProcessingProgress RestartDialogEx RetrieveUrlCacheEntryFileA RetrieveUrlCacheEntryFileW "
   "RoGetAgileReference RtlCaptureStackBackTrace RtlUnwind RunAsNewUser_RunDLLW RunOnceUrlCache RxNetAccessAdd RxNetAccessGetInfo RxNetAccessGetUserPerms RxNetUserPasswordSet "
   "SHBindToParent SHChangeNotification_Lock SHChangeNotifySuspendResume SHCopyKeyA SHCopyKeyW SHCreateFileExtractIconW SHCreateLocalServerRunDll SHCreateShellItem "
   "SHCreateStreamWrapper SHCreateThread SHEnumKeyExA SHEnumKeyExW SHEnumerateUnreadMailAccountsW SHEvaluateSystemCommandTemplate SHExpandEnvironmentStringsForUserW "
   "SHFind_InitMenuPopup SHFormatDateTimeA SHFormatDateTimeW SHFormatDrive SHGetAttributesFromDataObject SHGetDiskFreeSpaceA SHGetDiskFreeSpaceExA SHGetDiskFreeSpaceExW "
   "SHGetItemFromDataObject SHGetKnownFolderIDList SHGetLocalizedName SHGetPathFromIDListEx SHGetPropertyStoreFromIDList SHGetShellKeyEx SHHelpShortcuts_RunDLL "
   "SHHelpShortcuts_RunDLLA SHHelpShortcuts_RunDLLW SHInvokeCommand SHLoadIndirectString SHObjectProperties SHOpenFolderAndSelectItems SHOpenRegStream2A SHOpenRegStream2W "
   "SHOpenRegStreamA SHOpenRegStreamW SHPathPrepareForWriteA SHPathPrepareForWriteW SHRegGetBoolUSValueA SHRegGetBoolUSValueW SHReplaceFromPropSheetExtArray "
   "SHSetDefaultProperties SHSetFolderPathA SHSetFolderPathW SHSetIniStringW SHSetKnownFolderPath SHSetWindowBits SHUnicodeToAnsiCP SHUpdateImageA SHUpdateImageW "
   "SHWeakQueryInterface STROBJ_bGetAdvanceWidths SafeArrayCreateEx SafeArrayCreateVectorEx SafeBaseRegGetKeySecurity SaferIdentifyLevel SaferSetLevelInformation "
   "SaslSetContextOption ScriptGetGlyphABCWidth ScriptLayout ScrollBar_Menu SealMessage SendARP SendDriverMessage SendNotifyMessageA SendNotifyMessageW SetAclInformation "
   "SetBitmapDimensionEx SetCachedSigningLevel SetCalendarInfoA SetCalendarInfoW SetConsoleKeyShortcuts SetConsoleLocalEUDC SetContextAttributesA SetContextAttributesW "
   "SetCredentialsAttributesA SetCredentialsAttributesW SetDIBColorTable SetFirmwareEnvironmentVariableA SetFirmwareEnvironmentVariableW SetFormA SetFormW "
   "SetInformationCodeAuthzLevelW SetInternalWindowPos SetMagnificationDesktopMagnification SetMagnificationLensCtxInformation SetPortA SetPortW SetPrinterA SetPrinterW "
   "SetProcessInformation SetScrollPos SetServiceBits SetSoftwareUpdateAdvertisementState SetSystemTimer SetThreadInformation SetThreadpoolTimer SetThreadpoolTimerEx "
   "SetThreadpoolWaitEx SetUserFileEncryptionKeyEx SetUserObjectInformationA SetUserObjectInformationW SetViewportExtEx SetWinMetaFileBits SetWindowExtEx SetWindowStationUser "
   "SetWindowSubclass SetWindowThemeAttribute SetWindowsHookExA SetWindowsHookExW SetupCommitFileQueue SetupCommitFileQueueA SetupCommitFileQueueW SetupDefaultQueueCallback "
   "SetupDefaultQueueCallbackA SetupDefaultQueueCallbackW SetupDiBuildClassInfoList SetupDiClassGuidsFromNameA SetupDiClassGuidsFromNameW SetupDiClassNameFromGuidA "
   "SetupDiClassNameFromGuidW SetupDiCreateDeviceInfoListExA SetupDiCreateDeviceInfoListExW SetupDiGetClassDescriptionA SetupDiGetClassDescriptionW "
   "SetupDiGetDeviceInterfaceAlias SetupDiGetDriverInstallParamsA SetupDiGetDriverInstallParamsW SetupDiGetHwProfileFriendlyNameA SetupDiGetHwProfileFriendlyNameW "
   "SetupDiGetHwProfileList SetupDiInstallClassA SetupDiInstallClassW SetupDiOpenDeviceInterfaceA SetupDiOpenDeviceInterfaceRegKey SetupDiOpenDeviceInterfaceW "
   "SetupDiReportPnPDeviceProblem SetupDiSetClassInstallParamsA SetupDiSetClassInstallParamsW SetupDiSetDeviceInterfaceDefault SetupDiSetDriverInstallParamsA "
   "SetupDiSetDriverInstallParamsW SetupDuplicateDiskSpaceListA SetupDuplicateDiskSpaceListW SetupFindFirstLineA SetupFindFirstLineW SetupGetInfPublishedNameA "
   "SetupGetInfPublishedNameW SetupGetInfSections SetupGetLineByIndexA SetupGetLineByIndexW SetupIterateCabinetA SetupIterateCabinetW SetupOpenInfFileA SetupOpenInfFileW "
   "SetupQueryDrivesInDiskSpaceListA SetupQueryDrivesInDiskSpaceListW SetupQueryInfOriginalFileInformationA SetupQueryInfOriginalFileInformationW SetupQueueDeleteSectionA "
   "SetupQueueDeleteSectionW SetupQueueRenameSectionA SetupQueueRenameSectionW SfmDxOpenSwapChain ShellExec_RunDLL ShellExec_RunDLLA ShellExec_RunDLLW ShowTrustAlertDialog "
   "SspiCompareAuthIdentities SspiEncodeAuthIdentityAsStrings SspiEncodeStringsAsAuthIdentity SspiPrepareForCredRead StgConvertPropertyToVariant StgCreateDocfile "
   "StgCreateDocfileOnILockBytes StgOpenAsyncDocfileOnIFillLockBytes StgPropertyLengthAsVariant StgSetTimes StopTraceA StopTraceW StrCatChainW StrFormatByteSize64A "
   "StrFormatByteSizeW StrFormatKBSizeA StrFormatKBSizeW StrFromTimeIntervalA StrFromTimeIntervalW StrIsIntlEqualA StrIsIntlEqualW StrRetToBufA StrRetToBufW SubmitIoRing "
   "SynchronizeWindows31FilesAndWindowsNTRegistry TaskDialogIndirect TermsrvGetPreSetValue URLOpenPullStreamA URLOpenPullStreamW URLOpenStreamA URLOpenStreamW UnpackDDElParam "
   "UnsealMessage UpdateICMRegKeyA UpdateICMRegKeyW UpdatePanningFeedback UpdateTraceA UpdateTraceW UrlApplySchemeA UrlApplySchemeW UrlCacheRetrieveEntryFile "
   "UrlCacheUpdateEntryExtraData UrlCanonicalizeA UrlCanonicalizeW UrlCreateFromPathA UrlCreateFromPathW UrlEscapeA UrlEscapeW UrlMkSetSessionOption UrlUnescapeA UrlUnescapeW "
   "VarBoolFromStr VarBstrCmp VarBstrFromBool VarBstrFromDec VarBstrFromDisp VarBstrFromI1 VarBstrFromI2 VarBstrFromI4 VarBstrFromR4 VarBstrFromUI1 VarBstrFromUI2 "
   "VarBstrFromUI4 VarCmp VarCyCmp VarCyCmpR8 VarCyFromStr VarCyMulI4 VarCyRound VarDateFromStr VarDateFromUdateEx VarDecFromStr VarFormatDateTime VarI1FromStr VarI2FromStr "
   "VarI4FromStr VarI8FromStr VarMonthName VarNumFromParseNum VarR4FromStr VarR8FromStr VarR8Round VarUI1FromStr VarUI2FromStr VarUI4FromStr VarUI8FromStr VarUdateFromDate "
   "VariantChangeType VariantTimeToDosDateTime VerQueryValueA VerQueryValueW VerifySignature WNetAddConnection2A WNetAddConnection2W WNetConnectionDialog2 "
   "WNetDisconnectDialog2 WNetEnumResourceA WNetEnumResourceW WNetGetResourceInformationA WNetGetResourceInformationW WNetGetUniversalNameA WNetGetUniversalNameW "
   "WSAGetServiceClassInfoA WSAGetServiceClassInfoW WSALookupServiceNextA WSALookupServiceNextW WSCEnumProtocols WSCGetProviderPath WTSConnectSessionA WTSConnectSessionW "
   "WTSStartRemoteControlSessionA WTSStartRemoteControlSessionW WTSVirtualChannelQuery WTSVirtualChannelWrite WahQueueUserApc WahWaitForNotification WaitForExplorerRestartW "
   "WaitServiceState WantArrows WdtpInterfacePointer_UserUnmarshal WerpNotifyLoadStringResource WinHttpAddRequestHeaders WinHttpConnect WinHttpCrackUrl WinHttpCreateUrl "
   "WinHttpGetProxyForUrl WinHttpGetProxyForUrlEx WinHttpGetTunnelSocket WinHttpQueryAuthSchemes WinHttpQueryOption WinHttpReadData WinHttpSaveProxyCredentials "
   "WinHttpSetOption WinHttpSetStatusCallback WinHttpWebSocketClose WinHttpWebSocketSend WinHttpWebSocketShutdown WinHttpWriteData WmiDevInstToInstanceNameA "
   "WmiDevInstToInstanceNameW WmiFileHandleToInstanceNameA WmiFileHandleToInstanceNameW WmiQueryAllDataMultipleA WmiQueryAllDataMultipleW WmiQuerySingleInstanceA "
   "WmiQuerySingleInstanceW WmiReceiveNotificationsA WmiReceiveNotificationsW WriteConsoleInputA WriteConsoleInputVDMA WriteConsoleInputVDMW WriteConsoleInputW WriteOleStg "
   "WritePrinter WritePwrScheme WriteTapemark WspiapiGetAddrInfo WspiapiLegacyGetAddrInfo WspiapiNewAddrInfo auxOutMessage dwLBSubclass dwOKSubclass joySetCapture keybd_event "
   "mciSendCommandA mciSendCommandW mciSendStringA mciSendStringW midiInMessage midiOutCacheDrumPatches midiOutCachePatches midiOutMessage mixerMessage mmioDescend "
   "mmioRenameA mmioRenameW mmioSendMessage mmioSetBuffer pSetupConcatenatePaths pSetupCreateTextLogSectionA pSetupCreateTextLogSectionW pSetupDiBuildInfoDataFromStrongName "
   "pSetupGetInfSections pSetupLoadIndirectString pSetupStringTableGetExtraData pSetupStringTableSetExtraData pSetupStringTableStringFromIdEx waveInMessage wvnsprintfA "
   "wvnsprintfW "},
  {5,
   " AccessibleChildren AccessibleObjectFromEvent AddAce AddIPAddress AddJobA AddJobW AddScopedPolicyIDAce AdvancedDocumentPropertiesA AdvancedDocumentPropertiesW "
   "AllocateAndGetInterfaceInfoFromStack AppCacheCreateAndCommitFile AssocGetDetailsOfPropKey AssocQueryKeyA AssocQueryKeyW AvRtCreateThreadOrderingGroupExA "
   "AvRtCreateThreadOrderingGroupExW BCryptAddContextFunction BCryptConfigureContextFunction BCryptDeriveKeyCapi BCryptDuplicateHash BCryptDuplicateKey "
   "BCryptEnumContextFunctions BCryptProcessMultiOperations BCryptQueryProviderRegistration BCryptRemoveContextFunctionProvider BCryptSetProperty BaseRegOpenKey "
   "BaseRegSetValue BeginBufferedPaint BindAsyncMoniker BroadcastSystemMessage BroadcastSystemMessageA BroadcastSystemMessageW BuildExplicitAccessWithNameA "
   "BuildExplicitAccessWithNameW BuildIoRingCancelRequest BuildTrusteeWithObjectsAndSidA BuildTrusteeWithObjectsAndSidW CLIPOBJ_cEnumStart CM_Add_Empty_Log_Conf_Ex "
   "CM_Create_DevNode_ExA CM_Create_DevNode_ExW CM_Enumerate_Enumerators_ExA CM_Enumerate_Enumerators_ExW CM_First_Range CM_Get_Class_Key_Name_ExA CM_Get_Class_Key_Name_ExW "
   "CM_Get_Class_Name_ExA CM_Get_Class_Name_ExW CM_Get_DevNode_Status_Ex CM_Get_Device_ID_ExA CM_Get_Device_ID_ExW CM_Get_Device_ID_List_ExA CM_Get_Device_ID_List_ExW "
   "CM_Get_Device_Interface_AliasA CM_Get_Device_Interface_AliasW CM_Get_Device_Interface_ListA CM_Get_Device_Interface_ListW CM_Get_Device_Interface_List_Size_ExA "
   "CM_Get_Device_Interface_List_Size_ExW CM_Get_HW_Prof_Flags_ExA CM_Get_HW_Prof_Flags_ExW CM_Get_Next_Res_Des CM_Get_Res_Des_Data_Ex CM_Invert_Range_List "
   "CM_Open_Device_Interface_KeyA CM_Open_Device_Interface_KeyW CM_Query_And_Remove_SubTreeA CM_Query_And_Remove_SubTreeW CM_Query_Arbitrator_Free_Data "
   "CM_Query_Arbitrator_Free_Size_Ex CM_Request_Device_EjectA CM_Request_Device_EjectW CM_Set_DevNode_Registry_PropertyA CM_Set_DevNode_Registry_PropertyW "
   "CM_Set_HW_Prof_Flags_ExA CM_Set_HW_Prof_Flags_ExW CPNatfwtCreateProviderInstance CPNatfwtRegisterProviderInstance CalcMenuBar CalculatePopupWindowPosition "
   "CallNtPowerInformation CascadeWindows CertFindCertificateInCRL CertFindSubjectInCTL CertFindSubjectInSortedCTL CertGetValidUsages CertNameToStrA CertNameToStrW "
   "CertOpenStore CertRegisterPhysicalStore ChangeDisplaySettingsExA ChangeDisplaySettingsExW ChangeMenuA ChangeMenuW CheckElevation CheckNameLegalDOS8Dot3A "
   "CheckNameLegalDOS8Dot3W CoGetInterceptorFromTypeInfo CoInstall CoInternetCombineIUri CoInternetCombineUrlEx CoRegisterClassObject CoWaitForMultipleHandles "
   "CoWaitForMultipleObjects ComPs_NdrDllRegisterProxy ComPs_NdrDllUnregisterProxy CompareSecurityIds ComputeAccessTokenFromCodeAuthzLevel ControlTraceA ControlTraceW "
   "ConvertAccessToSecurityDescriptorA ConvertAccessToSecurityDescriptorW ConvertSecurityDescriptorToStringSecurityDescriptorA "
   "ConvertSecurityDescriptorToStringSecurityDescriptorW ConvertStringSDToSDRootDomainA ConvertStringSDToSDRootDomainW CreateBitmapFromDxSurface CreateCodeAuthzLevel "
   "CreateConsoleScreenBuffer CreateFiberEx CreateFile2 CreateMappedBitmap CreateOPMProtectedOutputs CreatePseudoConsole CreateSessionMappedDIBSection "
   "CreateStdAccessibleProxyA CreateStdAccessibleProxyW CreateUriWithFragment CreateUrlCacheEntryA CreateUrlCacheEntryW CredBackupCredentials CredReadByTokenHandle "
   "CredUnprotectA CredUnprotectW CredpEncodeSecret CryptAcquireContextU CryptCreateHash CryptDeriveKey CryptEncodeObject CryptExportPublicKeyInfo CryptGetDefaultProviderA "
   "CryptGetDefaultProviderW CryptGetHashParam CryptGetKeyParam CryptGetMessageCertificates CryptGetProvParam CryptImportPublicKeyInfoEx2 CryptMsgGetParam "
   "CryptObjectLocatorInitialize CryptRegisterOIDFunction CryptSIPGetSealedDigest CryptSIPGetSignedDataMsg CryptSIPPutSignedDataMsg CryptSignMessageWithKey "
   "CryptUpdateProtectedState CryptVerifyCertificateSignature D3DKMTShareObjects DDCCIGetVCPFeature DEVICECAPABILITIES DdeConnectList DdeQueryStringA DdeQueryStringW "
   "DefDriverProc DefFrameProcA DefFrameProcW DeletePrinterDriverExA DeletePrinterDriverExW DeviceCapabilities DeviceCapabilitiesA DeviceCapabilitiesW DevicePowerEnumDevices "
   "DispGetParam DlgDirListA DlgDirListComboBoxA DlgDirListComboBoxW DlgDirListW DragObject DrawMenuBarTemp DsAddressToSiteNamesExA DsAddressToSiteNamesExW "
   "DsDeregisterDnsHostRecordsA DsDeregisterDnsHostRecordsW DuplicateEncryptionInfoFile DuplicateEncryptionInfoFileExt DwmDefWindowProc DwmTetherTextContact EditWndProc "
   "EnableThreadProfiling EngMultiByteToUnicodeN EngMultiByteToWideChar EngPaint EngUnicodeToMultiByteN EngWideCharToMultiByte EnumEnhMetaFile EnumPrinterKeyA EnumPrinterKeyW "
   "EnumProcessModulesEx EnumResourceLanguagesA EnumResourceLanguagesW EnumResourceTypesExA EnumResourceTypesExW Escape EventAccessControl EventProviderEnabled "
   "EventSetInformation EventWrite EventWriteEndScenario EventWriteStartScenario ExtFloodFill ExtractIconEx ExtractIconResInfoA ExtractIconResInfoW FDSA_Initialize "
   "FONTOBJ_cGetGlyphs FillConsoleOutputCharacterW FindActCtxSectionGuid FindActCtxSectionGuidWorker FindActCtxSectionStringA FindActCtxSectionStringW "
   "FindActCtxSectionStringWWorker FindFirstFileNameTransactedW FindFirstStreamTransactedW FlatSB_SetScrollRange FlushPrinter FoldStringA FoldStringW ForceNexusLookupExW "
   "FtpFindFirstFileA FtpFindFirstFileW FtpOpenFileA FtpOpenFileW FtpPutFileA FtpPutFileEx FtpPutFileW GdiFullscreenControl GdiPlayEMF GdiPlayJournal GdiPlayPageEMF "
   "GdipAddPathEllipse GdipAddPathEllipseI GdipAddPathLine GdipAddPathLineI GdipAddPathRectangle GdipAddPathRectangleI GdipBeginContainer GdipBeginContainerI "
   "GdipBitmapLockBits GdipCreateCustomLineCap GdipCreateFont GdipCreatePath2 GdipCreatePath2I GdipDrawClosedCurve2 GdipDrawClosedCurve2I GdipDrawCurve2 GdipDrawCurve2I "
   "GdipEmfToWmfBits GdipFillPolygon GdipFillPolygonI GdipIsVisiblePathPoint GdipIsVisiblePathPointI GdipIsVisibleRegionPoint GdipIsVisibleRegionPointI GdipPathIterEnumerate "
   "GdipPathIterNextPathType GdipPathIterNextSubpath GdipPlayMetafileRecord GdipSetImageAttributesColorKeys GdipSetImageAttributesRemapTable GdipTransformPoints "
   "GdipTransformPointsI GetAltTabInfo GetAltTabInfoA GetAltTabInfoW GetAppContainerNamedObjectPath GetApplicationRecoveryCallback GetApplicationRecoveryCallbackWorker "
   "GetAppliedGPOListA GetAppliedGPOListW GetCharABCWidthsFloatI GetCharABCWidthsI GetCharWidthI GetCorePrinterDriversA GetCorePrinterDriversW GetCursorFrameInfo "
   "GetEventLogInformation GetFileSecurityA GetFileSecurityW GetFirmwareEnvironmentVariableExA GetFirmwareEnvironmentVariableExW GetFontData GetFontFileInfo "
   "GetFullPathNameTransactedA GetFullPathNameTransactedW GetGeoInfoA GetGeoInfoW GetGlyphIndicesA GetGlyphIndicesW GetInformationCodeAuthzLevelW GetInterfaceDnsSettings "
   "GetLabelsFromNamedHost GetMailslotInfo GetManagedApplications GetMouseMovePointsEx GetNamedPipeAttribute GetNetworkInformation GetOwnerModuleFromPidAndInfo GetPackageInfo "
   "GetPackagesByPackageFamily GetPrinterA GetPrinterW GetPrivateObjectSecurity GetPrivateProfileStructA GetPrivateProfileStructW GetProcessSessionFonts GetProfileStringW "
   "GetRawInputData GetRawPointerDeviceData GetStringBitmapA GetStringBitmapW GetStringScripts GetStringTypeExA GetStringTypeExW GetSystemCpuSetInformation "
   "GetTabbedTextExtentA GetTabbedTextExtentW GetTapePosition GetThemeBool GetThemeColor GetThemeEnumValue GetThemeInt GetThemeIntList GetThemePosition GetThemePropertyOrigin "
   "GetThemeRect GetThemeTextMetrics GetUILanguageInfo GetUserObjectInformationA GetUserObjectSecurity GetWinMetaFileBits GetWindowFeedbackSetting GopherOpenFileA "
   "GopherOpenFileW HasPolicyForegroundProcessingCompleted HeapQueryTagW HeapUsage HttpCheckDavCompliance HttpCheckDavComplianceA HttpCheckDavComplianceW HttpQueryInfoW "
   "HttpSendRequestA HttpSendRequestExA HttpSendRequestExW HttpSendRequestW HttpWebSocketQueryCloseStatus HttpWebSocketReceive IShellFolder_GetDisplayNameOf "
   "I_CryptAddSmartCardCertToStore I_CryptRegisterSmartCardStore I_NetLogonControl2 I_NetNameCompare I_NetPathCompare I_PFXImportCertStoreEx I_ScSetServiceBitsA "
   "I_ScSetServiceBitsW IdnToAscii IdnToNameprepUnicode IdnToUnicode ImageList_Copy ImmCallImeConsoleIME ImmProcessKey InitializeEnclave InitializePointerDeviceInjection "
   "InitiateShutdownA InitiateShutdownW InitiateSystemShutdownA InitiateSystemShutdownW InputSpaceRegionFromPoint InstallPrinterDriverFromPackageA "
   "InstallPrinterDriverFromPackageW InternetCombineUrlA InternetCombineUrlW InternetDial InternetDialA InternetDialW InternetErrorDlg InternetGetCookieEx2 "
   "InternetSetCookieEx2 InternetSetCookieExA InternetSetCookieExW InternetSetFilePointer InternetSetOptionExA InternetSetOptionExW IsCalendarLeapDay IsNLSDefinedString "
   "K32EnumProcessModulesEx LoadIconWithScaleDown LoadRegTypeLib LoadStringBaseExW LookupPrivilegeDisplayNameA LookupPrivilegeDisplayNameW LpkUseGDIWidthCache "
   "LsaCreateTrustedDomainEx LsaEnumerateAccounts LsaEnumeratePrivileges LsaEnumerateTrustedDomains LsaEnumerateTrustedDomainsEx LsaLookupNames LsaLookupSids LsaQuerySecret "
   "LsaRemoveAccountRights LsaSetForestTrustInformation MBToWCSExt MapPointsByVisualIdentifier MapViewOfFileFromApp MenuWindowProcA MenuWindowProcW MessageBoxExA "
   "MessageBoxExW NetAccessSetInfo NetAddAlternateComputerName NetAuditWrite NetDfsAdd NetDfsAddFtRoot NetDfsAddRootTarget NetDfsGetClientInfo NetDfsGetInfo "
   "NetDfsRemoveFtRootForced NetDfsSetClientInfo NetDfsSetInfo NetEnumerateComputerNames NetGroupSetInfo NetGroupSetUsers NetLocalGroupAddMembers NetLocalGroupDelMembers "
   "NetLocalGroupSetInfo NetLocalGroupSetMembers NetMessageBufferSend NetRemoveAlternateComputerName NetRenameMachineInDomain NetReplExportDirSetInfo NetRplProfileSetInfo "
   "NetRplWkstaSetInfo NetServiceControl NetServiceInstall NetSessionGetInfo NetSetPrimaryComputerName NetShareSetInfo NetStatisticsGet NetUserSetGroups NetUserSetInfo "
   "NetValidateName NetValidatePasswordPolicy NetpAccessCheckAndAudit NetpAllocFtinfoEntry NetpCopyStringToBuffer NetpIsRemote NetpSmbCheck NetpwNameCanonicalize "
   "NhGetInterfaceDescriptionFromGuid NhGetInterfaceNameFromDeviceGuid NhGetInterfaceNameFromGuid NhpAllocateAndGetInterfaceInfoFromStack NlBindingSetAuthInfo "
   "NlsConvertIntegerToString NlsWriteEtwEvent NormalizeString NotifyCallbackData NotifyStableUnicastIpAddressTable NotifyUILanguageChange OleGetClipboardWithEnterpriseInfo "
   "OleLoadPicture OleLoadPictureFile OleSetMenuDescriptor PFXExportCertStoreEx PackageNameAndPublisherIdFromFamilyName ParseApplicationUserModelId ParseNetworkString "
   "PathMakeUniqueName PathRelativePathToA PathRelativePathToW PerfDecrementULongLongCounterValue PerfEnumerateCounterSetInstances PerfIncrementULongLongCounterValue "
   "PerfSetULongLongCounterValue PifMgr_GetProperties PifMgr_SetProperties PolyPatBlt PowerInformationWithPrivileges PowerReadACDefaultIndex PowerReadACValueIndex "
   "PowerReadDCDefaultIndex PowerReadDCValueIndex PowerReadValueUnitsSpecifier PowerRestoreACDefaultIndex PowerRestoreDCDefaultIndex PowerSettingRegisterNotificationEx "
   "PowerWriteACDefaultIndex PowerWriteACValueIndex PowerWriteDCDefaultIndex PowerWriteDCValueIndex PowerWriteValueUnitsSpecifier PrivacyGetZonePreferenceW Private1 "
   "PrivateCoInstall PrivateExtractIconExA PrivateExtractIconExW PrivilegedServiceAuditAlarmA PrivilegedServiceAuditAlarmW PropVariantChangeType PssDuplicateSnapshot "
   "PssWalkSnapshot QueryPathOfRegTypeLib QueryServiceConfig2A QueryServiceConfig2W QueryServiceObjectSecurity QueryServiceStatusEx QuerySourceCreateFromKey QueryUserCounters "
   "QuirkIsEnabledForPackage3Worker QuirkIsEnabledForPackage4Worker ReadConsoleInputExA ReadConsoleInputExW ReadConsoleOutputA ReadConsoleOutputAttribute "
   "ReadConsoleOutputCharacterA ReadConsoleOutputCharacterW ReadConsoleOutputW ReadFileScatter ReadProcessMemory ReadUrlCacheEntryStream ReadUrlCacheEntryStreamEx "
   "RegLoadAppKeyA RegLoadAppKeyW RegOpenHKCUKeyExU RegOpenKeyExU RegQueryMultipleValuesA RegQueryMultipleValuesW RegSetValueA RegSetValueW RegisterMediaTypeClass "
   "RegisterWaitForSingleObjectEx RemoteRegEnumKeyWrapper RemoteRegQueryMultipleValuesWrapper ReportInertia RetrieveUrlCacheEntryStreamA RetrieveUrlCacheEntryStreamW "
   "ReuseDDElParam RsopFileAccessCheck RsopSetPolicySettingStatus RxNetAccessSetInfo SHBindToFolderIDListParent SHBindToObject SHCoCreateInstance SHCreateItemFromRelativeName "
   "SHCreateItemInKnownFolder SHCreateItemWithParent SHCreatePropertyBagOnProfileSection SHCreatePropertyBagOnRegKey SHCreatePropertyStoreOnXML SHCreateShellItemArray "
   "SHCreateThreadWithHandle SHDoDragDrop SHGetDataFromIDListA SHGetDataFromIDListW SHGetFileDescriptionW SHGetFileInfo SHGetFolderPathEx SHGetIniStringW SHGetKnownFolderItem "
   "SHGetNewLinkInfo SHGetNewLinkInfoA SHGetNewLinkInfoW SHGetPropertyStoreFromParsingName SHGetViewStatePropertyBag SHInvokeCommandOnContextMenu SHInvokePrinterCommandA "
   "SHInvokePrinterCommandW SHParseDisplayName SHPropStgReadMultiple SHQueryInfoKeyA SHQueryInfoKeyW SHRegCreateUSKeyA SHRegCreateUSKeyW SHRegEnumUSKeyA SHRegEnumUSKeyW "
   "SHRegGetPathA SHRegGetPathW SHRegOpenUSKeyA SHRegOpenUSKeyW SHRegSetPathA SHRegSetPathW SHShowManageLibraryUI SHSimulateDrop SaferComputeTokenFromLevel SaferCreateLevel "
   "SaferGetLevelInformation SaferSetPolicyInformation SaslGetContextOption ScriptStringCPtoX ScriptStringXtoCP ScrollWindow SetAdapterIpAddress SetAllocFailCount "
   "SetCoalescableTimer SetDisplayConfig SetFirmwareEnvironmentVariableExA SetFirmwareEnvironmentVariableExW SetGestureConfig SetInformationCodeAuthzPolicyW "
   "SetInterfaceDnsSettings SetJobA SetJobW SetMenuItemBitmaps SetNamedPipeAttribute SetPerTcp6ConnectionStats SetPerTcpConnectionStats SetPrinterDataA SetPrinterDataW "
   "SetPrivateObjectSecurity SetScrollRange SetVirtualResolution SetWindowFeedbackSetting SetWindowsHookExAW SetupDeleteErrorA SetupDeleteErrorW SetupDiDeleteDevRegKey "
   "SetupDiEnumDriverInfoA SetupDiEnumDriverInfoW SetupDiGetClassInstallParamsA SetupDiGetClassInstallParamsW SetupDiGetClassPropertyKeys SetupDiGetDeviceInstanceIdA "
   "SetupDiGetDeviceInstanceIdW SetupDiGetINFClassA SetupDiGetINFClassW SetupDiGetWizardPage SetupDiOpenClassRegKeyExA SetupDiOpenClassRegKeyExW SetupDiOpenDeviceInfoA "
   "SetupDiOpenDeviceInfoW SetupDiSetDeviceRegistryPropertyA SetupDiSetDeviceRegistryPropertyW SetupEnumInfSectionsA SetupEnumInfSectionsW SetupGetBinaryField "
   "SetupGetFileCompressionInfoA SetupGetFileCompressionInfoW SetupGetInfFileListA SetupGetInfFileListW SetupGetInfInformationA SetupGetInfInformationW SetupGetMultiSzFieldA "
   "SetupGetMultiSzFieldW SetupGetStringFieldA SetupGetStringFieldW SetupInitDefaultQueueCallbackEx SetupInstallLogCreateEventGroup SetupQueryInfFileInformationA "
   "SetupQueryInfFileInformationW SetupQuerySpaceRequiredOnDriveA SetupQuerySpaceRequiredOnDriveW SetupQueueRenameA SetupQueueRenameW SetupRemoveFromDiskSpaceListA "
   "SetupRemoveFromDiskSpaceListW SetupWriteTextLogInfLine SpoolerDevQueryPrintW SpoolerPrinterEvent StgMakeUniqueName StgOpenPropStg StrFormatByteSizeEx "
   "TermsrvCreateRegEntry TileWindows ToAscii Toolhelp32ReadProcessMemory TraceEventInstance TraceSetInformation TranslateNameA TranslateNameW URLDownloadA URLDownloadW "
   "URLOpenBlockingStreamA URLOpenBlockingStreamW UnRegisterTypeLib UnRegisterTypeLibForUser UpdateDefaultDesktopThumbnail UrlCacheRetrieveEntryStream UrlCombineA UrlCombineW "
   "UrlGetPartA UrlGetPartW UrlMkGetSessionOption VarBstrFromCy VarBstrFromDate VarBstrFromI8 VarBstrFromR8 VarBstrFromUI8 VarCyAdd VarCyMul VarCyMulI8 VarCySub "
   "VarParseNumFromStr VarR8Pow VarWeekdayName VariantChangeTypeEx VerifyScripts WNetAddConnection3A WNetAddConnection3W WNetGetLastErrorA WNetGetLastErrorW WNetOpenEnumA "
   "WNetOpenEnumW WNetPropertyDialogA WNetPropertyDialogW WPUCompleteOverlappedRequest WPUGetProviderPathEx WSAAccept WSAAddressToStringA WSAAddressToStringW "
   "WSAAsyncGetHostByName WSAAsyncGetProtoByName WSAAsyncGetProtoByNumber WSAGetOverlappedResult WSAStringToAddressA WSCEnumProtocolsEx WSCInstallNameSpace WSCInstallProvider "
   "WSCUpdateProvider WTSEnumerateProcessesA WTSEnumerateProcessesW WTSEnumerateServersA WTSEnumerateServersW WTSEnumerateSessionsA WTSEnumerateSessionsExA "
   "WTSEnumerateSessionsExW WTSEnumerateSessionsW WTSQuerySessionInformationA WTSQuerySessionInformationW WTSQueryUserConfigA WTSQueryUserConfigW WTSSetSessionInformationA "
   "WTSSetSessionInformationW WTSSetUserConfigA WTSSetUserConfigW WTSVirtualChannelRead WahCompleteRequest WdtpInterfacePointer_UserMarshal WdtpInterfacePointer_UserSize "
   "WerpNotifyLoadStringResourceEx WinHttpOpen WinHttpSetTimeouts WinHttpWebSocketQueryCloseStatus WinHttpWebSocketReceive WmiNotificationRegistrationA "
   "WmiNotificationRegistrationW WmiQuerySingleInstanceMultipleA WmiQuerySingleInstanceMultipleW WmiSetSingleInstanceA WmiSetSingleInstanceW WriteConsoleOutputA "
   "WriteConsoleOutputAttribute WriteConsoleOutputCharacterA WriteConsoleOutputCharacterW WriteConsoleOutputW WriteFileEx WriteFileGather WritePrivateProfileStructA "
   "WritePrivateProfileStructW WriteProcessMemory aux32Message joy32Message mci32Message mid32Message midiInOpen midiOutOpen mixerOpen mod32Message mouse_event mxd32Message "
   "pSetupInfGetDigitalSignatureInfo pSetupOpenAndMapFileForRead pSetupSetArrayToMultiSzValue pSetupStringTableAddStringEx pSetupStringTableEnum "
   "pSetupStringTableLookUpStringEx tid32Message timeSetEvent wid32Message wod32Message "},
  {6,
   " AccessibleObjectFromWindowTimeout AddAuditAccessAce AdjustTokenGroups AngleArc AssocCreate AssocQueryStringA AssocQueryStringByKeyA AssocQueryStringByKeyW "
   "AssocQueryStringW BCryptAddContextFunctionProvider BCryptEnumContextFunctionProviders BCryptGetProperty BCryptKeyDerivation BCryptQueryContextFunctionConfiguration "
   "BackupSeek BaseCheckAppcompatCacheEx BaseGenerateAppCompatData BasepAppXExtension BroadcastSystemMessageExA BroadcastSystemMessageExW "
   "BuildImpersonateExplicitAccessWithNameA BuildImpersonateExplicitAccessWithNameW BuildIoRingFlushFile BuildTrusteeWithObjectsAndNameA BuildTrusteeWithObjectsAndNameW "
   "CMP_RegisterNotification CM_Add_Range CM_Add_Res_Des CM_Delete_Driver_PackageW CM_Delete_Range CM_Detect_Resource_Conflict CM_Get_DevNode_Custom_PropertyA "
   "CM_Get_DevNode_Custom_PropertyW CM_Get_DevNode_Registry_PropertyA CM_Get_DevNode_Registry_PropertyW CM_Get_Device_Interface_Alias_ExA CM_Get_Device_Interface_Alias_ExW "
   "CM_Get_Device_Interface_List_ExA CM_Get_Device_Interface_List_ExW CM_Get_Next_Res_Des_Ex CM_Modify_Res_Des CM_Open_Class_KeyA CM_Open_Class_KeyW CM_Open_DevNode_Key "
   "CM_Open_Device_Interface_Key_ExA CM_Open_Device_Interface_Key_ExW CM_Query_And_Remove_SubTree_ExA CM_Query_And_Remove_SubTree_ExW CM_Query_Arbitrator_Free_Data_Ex "
   "CM_Register_Device_InterfaceA CM_Register_Device_InterfaceW CM_Request_Device_Eject_ExA CM_Request_Device_Eject_ExW CM_Set_Class_Registry_PropertyA "
   "CM_Set_Class_Registry_PropertyW CM_Set_DevNode_Registry_Property_ExA CM_Set_DevNode_Registry_Property_ExW CM_Test_Range_Available CPNatfwtIndicateReceivedBuffers "
   "CertAddEncodedCRLToStore CertAddEncodedCTLToStore CertAddEncodedCertificateToStore CertCreateContext CertFindCRLInStore CertFindCTLInStore CertFindCertificateInStore "
   "CertFindChainInStore CertGetNameStringA CertGetNameStringW CertIsWeakHash CertSaveStore CoCreateInstanceFromApp CoGetActivationState CoGetMarshalSizeMax "
   "CoGetStandardMarshal CoMarshalInterface ComPs_NdrDllGetClassObject ConnectToConnectionPoint ConvertSDToStringSDRootDomainA ConvertSDToStringSDRootDomainW "
   "ConvertStringSDToSDDomainA ConvertStringSDToSDDomainW ConvertToAutoInheritPrivateObjectSecurity CreateAppContainerProfile CreateAsyncBindCtxEx CreateDesktopA "
   "CreateDialogIndirectParamAorW CreateFileMappingFromApp CreateIoRing CreatePrintAsyncNotifyChannel CreatePrivateObjectSecurity CreateSemaphoreExA "
   "CreateUriFromMultiByteString CreateUrlCacheEntryExW CredProtectA CredProtectW CryptAcquireCertificatePrivateKey CryptDecrypt CryptDecryptMessage CryptEnumOIDFunction "
   "CryptEnumProviderTypesA CryptEnumProviderTypesW CryptEnumProvidersA CryptEnumProvidersU CryptEnumProvidersW CryptExportKey CryptGetDefaultOIDFunctionAddress "
   "CryptGetOIDFunctionAddress CryptHashToBeSigned CryptImportKey CryptInstallDefaultContext CryptInstallOIDFunctionAddress CryptMsgCalculateEncodedLength "
   "CryptMsgEncodeAndSignCTL CryptMsgGetAndVerifySigner CryptMsgOpenToDecode CryptMsgOpenToEncode CryptSetKeyIdentifierProperty CryptSignHashA CryptSignHashU CryptSignHashW "
   "CryptVerifyMessageSignatureWithKey CryptVerifySignatureA CryptVerifySignatureU CryptVerifySignatureW CsrBroadcastSystemMessageExW DPA_Merge DPA_Search DavAddConnection "
   "DelegateInput DeviceCapabilitiesEx DeviceCapabilitiesExA DeviceCapabilitiesExW DeviceEventWorker DialogBoxIndirectParamAorW DocumentPropertiesA DocumentPropertiesW "
   "DragQueryFileAorW DrawThemeBackground DrawThemeBackgroundEx DriverStoreAddDriverPackageA DriverStoreAddDriverPackageW DsGetDcNameA DsGetDcNameW DsRoleGetDatabaseFacts "
   "DwmGetDxSharedSurface DwmpDxUpdateWindowSharedSurface EnableTrace EngCopyBits EngCreateBitmap EngCreatePalette EnumCalendarInfoExEx EnumDependentServicesA "
   "EnumDependentServicesW EnumFormsA EnumFormsW EnumMonitorsA EnumMonitorsW EnumPortsA EnumPortsW EnumPrinterDataExA EnumPrinterDataExW EnumResourceNamesExA "
   "EnumResourceNamesExW EnumerateTraceGuidsEx EventWriteString ExtEscape FindFirstFileExA FindFirstUrlCacheGroup FindNextUrlCacheEntryExA FindNextUrlCacheEntryExW "
   "FindStringOrdinal FtpCommandA FtpCommandW GdiGetVariationStoreDelta GdiGradientFill GdiPlayDCScript GdipAddPathCurve3 GdipAddPathCurve3I GdipCreateBitmapFromScan0 "
   "GdipCreateLineBrush GdipCreateLineBrushFromRect GdipCreateLineBrushFromRectI GdipCreateLineBrushI GdipDrawEllipse GdipDrawEllipseI GdipDrawImageRect GdipDrawImageRectI "
   "GdipDrawLine GdipDrawLineI GdipDrawRectangle GdipDrawRectangleI GdipEnumerateMetafileDestPoint GdipEnumerateMetafileDestPointI GdipEnumerateMetafileDestRect "
   "GdipEnumerateMetafileDestRectI GdipFillClosedCurve2 GdipFillClosedCurve2I GdipFillEllipse GdipFillEllipseI GdipFillRectangle GdipFillRectangleI GdipGetImageThumbnail "
   "GdipIsOutlineVisiblePathPoint GdipIsOutlineVisiblePathPointI GdipIsVisibleRect GdipIsVisibleRectI GdipPathIterCopyData GdipRecordMetafile GdipRecordMetafileI "
   "GdipSetClipRect GdipSetClipRectI GdipSetImageAttributesColorMatrix GetCachedSigningLevel GetCalendarDateFormat GetCalendarDateFormatEx GetCalendarInfoA GetCalendarInfoW "
   "GetCharacterPlacementA GetCurrencyFormatA GetCurrencyFormatEx GetCurrencyFormatW GetCurrentThemeName GetDateFormatA GetExtendedTcpTable GetExtendedUdpTable "
   "GetFileBandwidthReservation GetFontFileData GetFormA GetFormW GetGPOListA GetGPOListW GetGestureConfig GetInformationCodeAuthzPolicyW GetJobA GetJobW GetNumberFormatA "
   "GetNumberFormatEx GetNumberFormatW GetPrintProcessorDirectoryA GetPrintProcessorDirectoryW GetPrinterDataA GetPrinterDataW GetPrinterDriverA GetPrinterDriverDirectoryA "
   "GetPrinterDriverDirectoryW GetPrinterDriverW GetRecordInfoFromGuids GetThemeBackgroundContentRect GetThemeBackgroundExtent GetThemeBackgroundRegion GetThemeBitmap "
   "GetThemeFilename GetThemeFont GetThemeMetric GetThemeString GetThemeTransitionDuration GetTimeFormatA GetTimeFormatEx GetTimeFormatWWorker GetWriteWatch "
   "GopherFindFirstFileA GopherFindFirstFileW HT_Get8BPPMaskPalette IUnknown_Exec I_CertProcessSslHandshake I_NetDfsCreateExitPoint I_NetGetForestTrustInformation "
   "I_NetLogonSamLogoff I_NetLogonSendToSam I_NetNameCanonicalize I_NetServerAuthenticate I_NetServerSetServiceBitsEx I_NetlogonComputeClientDigest "
   "I_NetlogonComputeServerDigest I_ScSendPnPMessage ImageList_Draw ImageList_Merge ImmEnumRegisterWordA ImmEnumRegisterWordW ImmGetConversionListA ImmGetConversionListW "
   "ImmGetImeMenuItemsA ImmGetImeMenuItemsW ImmSetCompositionStringA ImmSetCompositionStringW InitializeContext2 InitializePointerDeviceInjectionEx InitiateSystemShutdownExA "
   "InitiateSystemShutdownExW InternetGetCookieExA InternetGetCookieExW LineDDA LogonUserA LogonUserW LpkPSMTextOut LsaLookupNames2 LsaLookupSids2 "
   "LsaSetForestTrustInformation2 MBToWCSEx MayQSForward MessageBoxTimeoutA MessageBoxTimeoutW MoveFileTransactedA MoveFileTransactedW NetDfsEnum NetGetJoinableOUs "
   "NetJoinDomain NetRplWkstaClone NetScheduleJobEnum NetpCreateSecurityObject NetpNetBiosReceive NetpwPathCanonicalize ObjectPrivilegeAuditAlarmA ObjectPrivilegeAuditAlarmW "
   "OleConvertOLESTREAMToIStorage2 OleCreateEmbeddingHelper OleLoadPicturePath OleLoadPicturePathExt OpenFileById PaintMenuBar PerfRegEnumKey PerfRegSetValue "
   "PlayGdiScriptOnPrinterIC PowerReadDescription PowerReadFriendlyName PowerReadIconResourceSpecifier PowerReadPossibleDescription PowerReadPossibleFriendlyName "
   "PowerWriteDescription PowerWriteFriendlyName PowerWriteIconResourceSpecifier PowerWritePossibleDescription PowerWritePossibleFriendlyName PrinterMessageBoxA "
   "PrinterMessageBoxW PrivCopyFileExW QueryColorProfile QuirkIsEnabledForPackage2Worker ReadOleStg RegDeleteKeyTransactedA RegDeleteKeyTransactedW RegQueryValueExU "
   "RegSetValueExU RegisterForPrintAsyncNotifications RegisterUrlCacheNotification RemoteRegQueryMultipleValues2Wrapper RemoteRegQueryValueWrapper ReplaceFile ReplaceFileA "
   "ResolveDelayLoadedAPI SHBindToFolderIDListParentEx SHChangeNotifyRegister SHCreateDataObject SHCreateStreamOnFileEx SHCreateWorkerWindowW SHDefExtractIconA "
   "SHDefExtractIconW SHForwardContextMenuMsg SHGetFolderPathAndSubDirA SHGetFolderPathAndSubDirW SHGetUnreadMailCountW SHGetValueA SHGetValueW SHMessageBoxCheckA "
   "SHMessageBoxCheckW SHPropStgWriteMultiple SHQueryValueExA SHQueryValueExW SHRegGetValueFromHKCUHKLM SHRegQueryInfoUSKeyA SHRegQueryInfoUSKeyW SHRegSetUSValueA "
   "SHRegSetUSValueW SHRegWriteUSValueA SHRegWriteUSValueW SHRestrictionLookup SHSetValueA SHSetValueW SKAllocValueW SKGetValueW SKSetValueW SaferGetPolicyInformation "
   "SaferiSearchMatchingHashRules ScaleViewportExtEx ScaleWindowExtEx ScriptGetFontScriptTags ScriptJustify SearchPathA SecpTranslateName SecpTranslateNameEx SeekPrinter "
   "SendMessageCallbackA SendMessageCallbackW SetEncryptedFileMetadata SetEntriesInAccessListA SetEntriesInAccessListW SetEntriesInAuditListA SetEntriesInAuditListW "
   "SetFileBandwidthReservation SetPerTcp6ConnectionEStats SetPerTcpConnectionEStats SetPrinterDataExA SetPrinterDataExW SetPrivateObjectSecurityEx SetTapePosition "
   "SetTimerQueueTimer SetUrlCacheGroupAttributeA SetUrlCacheGroupAttributeW SetupAddInstallSectionToDiskSpaceListA SetupAddInstallSectionToDiskSpaceListW "
   "SetupAdjustDiskSpaceListA SetupAdjustDiskSpaceListW SetupBackupErrorA SetupBackupErrorW SetupDiBuildClassInfoListExA SetupDiBuildClassInfoListExW "
   "SetupDiClassGuidsFromNameExA SetupDiClassGuidsFromNameExW SetupDiClassNameFromGuidExA SetupDiClassNameFromGuidExW SetupDiCreateDeviceInterfaceA "
   "SetupDiCreateDeviceInterfaceRegKeyA SetupDiCreateDeviceInterfaceRegKeyW SetupDiCreateDeviceInterfaceW SetupDiGetActualModelsSectionA SetupDiGetActualModelsSectionW "
   "SetupDiGetActualSectionToInstallA SetupDiGetActualSectionToInstallW SetupDiGetClassDescriptionExA SetupDiGetClassDescriptionExW SetupDiGetClassDevPropertySheetsA "
   "SetupDiGetClassDevPropertySheetsW SetupDiGetDeviceInterfaceDetailA SetupDiGetDeviceInterfaceDetailW SetupDiGetDeviceInterfacePropertyKeys SetupDiGetDevicePropertyKeys "
   "SetupDiGetDriverInfoDetailA SetupDiGetDriverInfoDetailW SetupDiGetHwProfileFriendlyNameExA SetupDiGetHwProfileFriendlyNameExW SetupDiGetHwProfileListExA "
   "SetupDiGetHwProfileListExW SetupDiLoadDeviceIcon SetupDiOpenDevRegKey SetupDiRegisterDeviceInfo SetupDiReportDeviceInstallError SetupDiSetClassPropertyW "
   "SetupDiSetClassRegistryPropertyA SetupDiSetClassRegistryPropertyW SetupGetInfDriverStoreLocationA SetupGetInfDriverStoreLocationW SetupGetSourceFileSizeA "
   "SetupGetSourceFileSizeW SetupGetSourceInfoA SetupGetSourceInfoW SetupGetTargetPathA SetupGetTargetPathW SetupInstallFilesFromInfSectionA SetupInstallFilesFromInfSectionW "
   "SetupQueryInfVersionInformationA SetupQueryInfVersionInformationW SetupQueueCopySectionA SetupQueueCopySectionW SetupQueueDefaultCopyA SetupQueueDefaultCopyW "
   "SetupRemoveInstallSectionFromDiskSpaceListA SetupRemoveInstallSectionFromDiskSpaceListW SetupRenameErrorA SetupRenameErrorW SetupScanFileQueue SetupScanFileQueueA "
   "SetupScanFileQueueW SetupSetDirectoryIdExA SetupSetDirectoryIdExW ShellSetWindowPos Shell_MergeMenus StgCreatePropStg StgOpenStorage StgOpenStorageOnHandle "
   "StgOpenStorageOnILockBytes TermsrvSetValueKey TraceMessageVa TraceQueryInformation TrusteeAccessToObjectA TrusteeAccessToObjectW URLDownloadToCacheFileA "
   "URLDownloadToCacheFileW UpdateResourceA UpdateResourceW UrlCacheCreateContainer UrlCacheReadEntryStream UserLpkPSMTextOut VarFormat VarFormatFromTokens "
   "VerQueryValueIndexA VerQueryValueIndexW VirtualAllocExNuma WCSToMBEx WNetFMXGetPermHelp WNetFormatNetworkNameA WNetFormatNetworkNameW WNetGetPropertyTextA "
   "WNetGetPropertyTextW WOW32ResolveMultiMediaHandle WSAAsyncGetServByName WSAAsyncGetServByPort WSASendMsg WSCGetApplicationCategory WSCGetProviderInfo "
   "WSCInstallNameSpaceEx WSCSetProviderInfo WSCUpdateProviderEx Win32PoolAllocationStats WinHttpGetProxyForUrlEx2 WinHttpProbeConnectivity WinHttpQueryHeaders "
   "WinHttpSetCredentials WmiSetSingleItemA WmiSetSingleItemW WspiapiLookupNode WspiapiQueryDNS gdiPlaySpoolStream midiStreamOpen pSetupDiCrimsonLogDeviceInstall "
   "pSetupDiGetStrongNameForDriverNode pSetupQueryMultiSzValueToArray waveInOpen "},
  {7,
   " AddAccessAllowedObjectAce AddAccessDeniedObjectAce AddAuditAccessAceEx AddResourceAttributeAce BCryptCreateHash BCryptDeriveKey BCryptExportKey "
   "BCryptGenerateSymmetricKey BCryptHash BCryptImportKeyPair BCryptQueryContextFunctionProperty BCryptSetContextFunctionProperty BCryptVerifySignature BackupRead BackupWrite "
   "BaseQueryModuleData BasepCheckWinSaferRestrictions CM_Add_Res_Des_Ex CM_Detect_Resource_Conflict_Ex CM_Get_Class_Registry_PropertyA CM_Get_Class_Registry_PropertyW "
   "CM_Get_DevNode_Custom_Property_ExA CM_Get_DevNode_Custom_Property_ExW CM_Get_DevNode_Registry_Property_ExA CM_Get_DevNode_Registry_Property_ExW CM_Modify_Res_Des_Ex "
   "CM_Open_Class_Key_ExA CM_Open_Class_Key_ExW CM_Open_DevNode_Key_Ex CM_Query_Resource_Conflict_List CM_Register_Device_Interface_ExA CM_Register_Device_Interface_ExW "
   "CallNamedPipeA CallNamedPipeW CertCreateCTLEntryFromCertificateContextProperties CertStrToNameA CertStrToNameW CertVerifyCTLUsage CertVerifyRevocation "
   "CoGetInstanceFromIStorage CoInternetCombineUrl CoInternetParseIUri CoInternetParseUrl CoInternetQueryInfo CoQueryClientBlanket ConvertSDToStringSDDomainW "
   "ConvertSecurityDescriptorToAccessA ConvertSecurityDescriptorToAccessNamedA ConvertSecurityDescriptorToAccessNamedW ConvertSecurityDescriptorToAccessW CopyFileTransactedA "
   "CopyFileTransactedW CopyProfileDirectoryEx2 CreateAppContainerProfileInternal CreateBitmapFromDxSurface2 CreateCursor CreateDPIScaledDIBSection CreateFileMappingNumaA "
   "CreateFileMappingNumaW CreateFileU CreateSortedAddressPairs CreateTimerQueueTimer CryptDecodeObject CryptEncodeObjectEx CryptEncrypt CryptEncryptMessage "
   "CryptEnumKeyIdentifierProperties CryptExportPKCS8 CryptExportPublicKeyInfoFromBCryptKeyHandle CryptGetKeyIdentifierProperty CryptGetOIDFunctionValue CryptHashCertificate "
   "CryptHashCertificate2 CryptHashPublicKeyInfo CryptImportPublicKeyInfoEx CryptMsgCountersignEncoded CryptMsgSignCTL CryptMsgVerifyCountersignatureEncoded CryptProtectData "
   "CryptSetOIDFunctionValue CryptSignMessage CryptUnprotectData CryptVerifyMessageHash CryptVerifyMessageSignature D3DKMTNetDispGetNextChunkInfo DdeCreateDataHandle "
   "DocumentEvent DrawCaptionTempA DrawCaptionTempW DrawThemeIcon DriverCallback DriverStoreFindDriverPackageA DriverStoreFindDriverPackageW DsGetDcOpenA DsGetDcOpenW "
   "ElfReadEventLogA ElfReadEventLogW EngAlphaBlend EngFillPath EnumPrintProcessorDatatypesA EnumPrintProcessorDatatypesW EnumPrintProcessorsA EnumPrintProcessorsW "
   "EnumPrinterDriversA EnumPrinterDriversW EnumPrintersA EnumPrintersW EnumResourceLanguagesExA EnumResourceLanguagesExW EventWriteTransfer FindFirstFileTransactedA "
   "FindFirstFileTransactedW FindNLSString FindPackagesByPackageFamily FtpGetFileA FtpGetFileEx FtpGetFileW GdiPlayScript GdipAddPathArc GdipAddPathArcI GdipAddPathPie "
   "GdipAddPathPieI GdipCloneBitmapArea GdipCloneBitmapAreaI GdipCreateLineBrushFromRectWithAngle GdipCreateLineBrushFromRectWithAngleI GdipCreateMatrix2 GdipCreateTexture2 "
   "GdipCreateTexture2I GdipCreateTextureIA GdipCreateTextureIAI GdipDrawCurve3 GdipDrawCurve3I GdipDrawString GdipEnumerateMetafileDestPoints "
   "GdipEnumerateMetafileDestPointsI GdipIsVisibleRegionRect GdipIsVisibleRegionRectI GdipRecordMetafileFileName GdipRecordMetafileFileNameI GdipRecordMetafileStream "
   "GdipRecordMetafileStreamI GdipSetMatrixElements GetBestRoute2 GetCalendarInfoEx GetClassFileOrMime GetDateFormatAWorker GetDateFormatEx GetDateFormatWWorker "
   "GetFileMUIPath GetFileNameFromBrowse GetGlyphOutline GetGlyphOutlineA GetGlyphOutlineW GetGlyphOutlineWow GetNameInfoW GetNamedPipeHandleStateW GetPrinterDataExA "
   "GetPrinterDataExW GetPrinterDriver2A GetPrinterDriver2W GetPrinterDriverPackagePathA GetPrinterDriverPackagePathW GetTextExtentExPointI GetTextExtentExPointW "
   "GetTextExtentExPointWPri GetThemeMargins GetThemePartSize GetThemeStream GetThreadWaitChain GetTimeFormatAWorker GetUrlCacheEntryBinaryBlob GetUrlCacheEntryInfoExA "
   "GetUrlCacheEntryInfoExW GetUrlCacheGroupAttributeA GetUrlCacheGroupAttributeW GopherCreateLocatorA GopherCreateLocatorW IShellFolder_ParseDisplayName "
   "IUnknown_QueryServiceExec I_CertProtectFunction I_DsUpdateReadOnlyServerDnsRecords I_NetDatabaseRedo I_NetDfsCreateLocalPartition I_NetLogonGetDomainInfo "
   "I_NetPathCanonicalize I_NetServerAuthenticate2 I_NetServerPasswordGet I_NetServerPasswordSet I_NetServerPasswordSet2 ImageList_LoadImage ImageList_LoadImageA "
   "ImageList_LoadImageW InitializeInputDeviceInjection InternalGetIPPhysicalInterfaceForDestination LookupAccountNameA LookupAccountNameW LookupAccountSidA LookupAccountSidW "
   "LookupSecurityDescriptorPartsA LookupSecurityDescriptorPartsW LpkGetCharacterPlacement LsaCallAuthenticationPackage MSChapSrvChangePassword MSChapSrvChangePassword2 "
   "MapViewOfFileExNuma MapVisualRelativePoints MayExecForward MenuHelp NamedEscape NetConfigSet NetDfsManagerGetConfigInfo NetGroupEnum NetLocalGroupEnum NetMessageNameEnum "
   "NetQueryDisplayInformation NetReplExportDirEnum NetReplImportDirEnum NetRplAdapterEnum NetRplBootEnum NetRplVendorEnum NetServerAliasEnum NetServerDiskEnum "
   "NetServerTransportEnum NetServiceEnum NetShareEnum NetShareEnumSticky NetUseEnum NetUserGetGroups NetWkstaTransportEnum NetWkstaUserEnum NetpAccessCheckAndAuditEx "
   "NetpParmsSetUserProperty OleConvertIStorageToOLESTREAMEx OleConvertOLESTREAMToIStorageEx OleCreate OleCreateFromData OleCreateLink OleCreateLinkFromData "
   "OleCreateLinkToFile OleCreateStaticFromData PerfQueryCounterSetRegistrationInfo PerfRegQueryValue PowerEnumerate PowerReadACValue PowerReadACValueIndexEx PowerReadDCValue "
   "PowerReadDCValueIndexEx PowerReadPossibleValue PowerWritePossibleValue ProcessSocketNotifications PropMgrClient_LookupProp QueryActCtxSettingsW QueryActCtxSettingsWWorker "
   "QueryActCtxW QueryActCtxWWorker RIMReadInput ReadEventLogA ReadEventLogW RegLoadMUIStringA RegLoadMUIStringW RegOpenKeyTransactedA RegOpenKeyTransactedW "
   "RemoteRegEnumValueWrapper SHEnumValueA SHEnumValueW SHInvokeCommandOnContextMenuEx SHInvokeCommandWithFlagsAndSite SHMessageBoxCheckExW SHOpenPropSheetW "
   "SHQueueUserWorkItem SHRegGetValueA SHRegGetValueW ScriptGetFontLanguageTags ScrollDC SetNamedSecurityInfoA SetUrlCacheEntryGroup SetUrlCacheEntryGroupA "
   "SetUrlCacheEntryGroupW SetWinEventHook SetWindowCompositionTransition SetupAddSectionToDiskSpaceListA SetupAddSectionToDiskSpaceListW SetupAddToDiskSpaceListA "
   "SetupAddToDiskSpaceListW SetupDiCreateDevRegKeyA SetupDiCreateDevRegKeyW SetupDiCreateDeviceInfoA SetupDiCreateDeviceInfoW SetupDiDrawMiniIcon SetupDiGetClassDevsExA "
   "SetupDiGetClassDevsExW SetupDiGetClassPropertyKeysExW SetupDiGetClassPropertyW SetupDiGetDeviceRegistryPropertyA SetupDiGetDeviceRegistryPropertyW SetupDiInstallClassExA "
   "SetupDiInstallClassExW SetupDiSetDeviceInterfacePropertyW SetupDiSetDevicePropertyW SetupGetFileCompressionInfoExA SetupGetFileCompressionInfoExW SetupGetLineTextA "
   "SetupGetLineTextW SetupGetSourceFileLocationA SetupGetSourceFileLocationW SetupInstallServicesFromInfSectionExA SetupInstallServicesFromInfSectionExW SetupQueryFileLogA "
   "SetupQueryFileLogW SetupRemoveSectionFromDiskSpaceListA SetupRemoveSectionFromDiskSpaceListW SspiPrepareForCredWrite StgConvertVariantToProperty TransactNamedPipe "
   "UTRegister UpdateAppContainerProfile UploadPrinterDriverPackageA UploadPrinterDriverPackageW UrlCacheFindFirstEntry VarFormatCurrency VarFormatNumber VarFormatPercent "
   "VarTokenizeFormatString WNetAddConnection4A WNetAddConnection4W WOW32DriverCallback WOWShellExecute WSAAsyncGetHostByAddr WSAConnect WSARecv WSASend "
   "WSCGetApplicationCategoryEx WSCInstallNameSpaceEx2 WSCInstallProviderEx WSCSetApplicationCategory WinHttpOpenRequest WinHttpReadProxySettings WinHttpSendRequest "
   "WmiExecuteMethodA WmiExecuteMethodW WspiapiGetNameInfo WspiapiLegacyGetNameInfo getnameinfo pSetupGetIndirectStringsFromDriverInfo "},
  {8,
   " AccessCheck AddConditionalAce AddCredentialsA AddCredentialsW AppCacheCheckManifest BCryptCreateMultiHash BCryptResolveProviders BCryptSignHash BaseDllReadWriteIniFile "
   "BaseRegCreateKey BasepSetFileEncryptionCompression BeginBufferedAnimation CM_Install_DevNodeW CM_Write_UserPowerKey CertAddSerializedElementToStore "
   "CertCreateSelfSignCertificate CertGetCertificateChain CertSelectCertificateChains ChangeAccountPasswordA ChangeAccountPasswordW CoGetInstanceFromFile CoQueryProxyBlanket "
   "CommitUrlCacheEntryBinaryBlob CreateDesktopExA CreateDesktopExW CreateEnclave CreatePrivateObjectSecurityEx CreateToolbar CreateUriPriv CreateUrlCacheContainerA "
   "CreateUrlCacheContainerW CryptCreateKeyIdentifierFromCSP CryptDecodeObjectEx CryptExportPublicKeyInfoEx CryptSignAndEncryptMessage CryptVerifyCertificateSignatureEx "
   "CryptVerifyDetachedMessageHash CryptVerifyDetachedMessageSignature CryptVerifyTimeStampSignature DdeClientTransaction DeferWindowPos DispCallFunc DispInvoke DrawThemeEdge "
   "DsGetDcNameWithAccountA DsGetDcNameWithAccountW DwmpDxGetWindowSharedSurface EXTDEVICEMODE EngStrokePath EngTransparentBlt EnumJobsA EnumJobsW EnumServicesStatusA "
   "EnumServicesStatusW ExtDeviceMode FindMimeFromData GdipAddPathString GdipAddPathStringI GdipDrawArc GdipDrawArcI GdipDrawDriverString GdipDrawPie GdipDrawPieI "
   "GdipEnumerateMetafileSrcRectDestPoint GdipEnumerateMetafileSrcRectDestPointI GdipEnumerateMetafileSrcRectDestRect GdipEnumerateMetafileSrcRectDestRectI GdipFillPie "
   "GdipFillPieI GdipMeasureCharacterRanges GdipMeasureDriverString GetDurationFormat GetDurationFormatEx GetNamedSecurityInfoA GetPerTcp6ConnectionStats "
   "GetPerTcpConnectionStats GetVolumeInformationByHandleW GopherGetAttributeA GopherGetAttributeW HlinkSimpleNavigateToMoniker HlinkSimpleNavigateToString HttpOpenRequestA "
   "HttpOpenRequestW I_NetDatabaseDeltas I_NetDatabaseSync I_NetServerAuthenticate3 I_NetServerTrustPasswordsGet InternetConnectA InternetConnectW "
   "InternetConvertUrlFromWireToWideChar NetConnectionEnum NetErrorLogWrite NetGroupGetUsers NetLocalGroupGetMembers NetProvisionComputerAccount NetRplConfigEnum "
   "NetRplProfileEnum NetRplWkstaEnum NetUserEnum NetUserGetLocalGroups NetpEventlogWriteEx OleCreateFromFile OleLoadPictureEx OleLoadPictureExt OleLoadPictureFileEx "
   "OleLoadPictureFileExt PerfRegEnumValue PowerInternalWriteToUserPowerKey PrivateExtractIconsA QueryTraceProcessingHandle RIMAddInputObserver ReadDirectoryChangesW "
   "RegEnumValueU RegisterTraceGuidsA RegisterTraceGuidsW SHExtractIconsW SHPropStgCreate SHRegEnumUSValueA SHRegEnumUSValueW SHRegGetUSValueA SHRegGetUSValueW "
   "SHRegQueryUSValueA SHRegQueryUSValueW ScriptGetFontFeatureTags ScriptItemizeOpenType ScriptStringOut ScrollWindowEx SetupCopyOEMInfA SetupCopyOEMInfW "
   "SetupDiGetActualSectionToInstallExA SetupDiGetActualSectionToInstallExW SetupDiGetClassRegistryPropertyA SetupDiGetClassRegistryPropertyW SetupDiGetCustomDevicePropertyA "
   "SetupDiGetCustomDevicePropertyW SetupDiGetDeviceInterfacePropertyW SetupDiGetDevicePropertyW SetupDiSetClassPropertyExW SetupInstallFileA SetupInstallFileW "
   "StgCreateStorageEx StgOpenStorageEx TabbedTextOutA TabbedTextOutW TaskDialog VerFindFileA VerFindFileW VerInstallFileA VerInstallFileW WNetPasswordChangeNotify "
   "WNetUseConnectionA WNetUseConnectionW WSAConnectByList WSAJoinLeaf WSANSPIoctl WSCInstallProviderAndChains WSCSetApplicationCategoryEx WinHttpAddRequestHeadersEx "
   "WinHttpReadProxySettingsHvsi XcvDataW ZoneCheckUrlExW "},
  {9,
   " AcceptSecurityContext AcquireCredentialsHandleA AcquireCredentialsHandleW AddAuditAccessObjectAce ArcTo AsyncInstallDistributionUnit BCryptImportKey "
   "BaseCheckAppcompatCacheExWorker BuildSecurityDescriptorA BuildSecurityDescriptorW CDefFolderMenu_Create2 CM_Install_DevNode_ExW CertRetrieveLogoOrBiometricInfo "
   "CreatePrivateObjectSecurityWithMultipleInheritance CreateProcessWithTokenW CryptDecryptAndVerifyMessageSignature CryptFormatObject CryptHashMessage CryptImportPKCS8 "
   "CryptSignAndEncodeCertificate CryptSignCertificate DeferWindowPosAndBand DrawShadowText DrawThemeText DrawThemeTextEx DwmpDxUpdateWindowRedirectionBltSurface EngLineTo "
   "EnumPrinterDataA EnumPrinterDataW EnumServiceGroupW GdipAddPathBezier GdipAddPathBezierI GdipDrawImagePointRect GdipDrawImagePointRectI "
   "GdipEnumerateMetafileSrcRectDestPoints GdipEnumerateMetafileSrcRectDestPointsI GdipMeasureString GetAccessPermissionsForObjectA GetAccessPermissionsForObjectW "
   "GetNamedSecurityInfoExA GetNamedSecurityInfoExW GetSecurityInfoExA GetSecurityInfoExW GetThemeTextExtent GrayStringA GrayStringW I_NetChainSetClientAttributes "
   "I_NetChainSetClientAttributes2 I_NetDatabaseSync2 I_NetDfsFixLocalVolume I_NetListCanonicalize I_NetLogonSamLogon I_NetServerGetTrustInfo LoadEnclaveData LpkExtTextOut "
   "LpkGetTextExtentExPoint LsaICLookupSids NetAccessEnum NetFileEnum NetServerEnum NetServerEnumEx NetSessionEnum RIMDeviceIoControl ReadDirectoryChangesExW "
   "RegCreateHKCUKeyExU RegCreateKeyExU ReportEventA ReportEventW RxNetAccessEnum SaslAcceptSecurityContext ScriptApplyLogicalWidth ScriptPlace ScriptSubstituteSingleGlyph "
   "SetNamedSecurityInfoExA SetNamedSecurityInfoExW SetSecurityInfoExA SetSecurityInfoExW SetupDiGetClassPropertyExW SetupInstallFileExA SetupInstallFileExW SetupLogFileA "
   "SetupLogFileW SetupQueueCopyA SetupQueueCopyW UpdateLayeredWindow WNetLogonNotify WSAConnectByNameA WSAConnectByNameW WSARecvFrom WSASendTo WinHttpGetProxyForUrlHvsi "
   "pSetupValidateDriverPackage "},
  {10,
   " BCryptDecrypt BCryptDeriveKeyPBKDF2 BCryptEncrypt BasepQueryModuleChpeSettings BuildIoRingReadFileScatter CM_Add_Driver_PackageW CM_Find_Range CoGetClassObjectFromURL "
   "CreateFileTransactedA CreateFileTransactedW CreateMDIWindowA CreateMDIWindowW CryptMsgVerifyCountersignatureEncodedEx CryptRetrieveTimeStamp DrawStateA DrawStateW "
   "EngGradientFill EngStrokeAndFillPath EngTextOut EnumServicesStatusExA EnumServicesStatusExW EventWriteEx FindFirstUrlCacheEntryExA FindFirstUrlCacheEntryExW "
   "FindNLSStringEx GdipDrawBezier GdipDrawBezierI GdipWarpPath GetAddrInfoExA GetAddrInfoExW GetInheritanceSourceA GetInheritanceSourceW HitTestThemeBackground "
   "I_CertSrvProtectFunction I_NetLogonSamLogonEx I_NetLogonSamLogonWithFlags ImageList_DrawEx LogonUserExA LogonUserExW LpkDrawTextEx LsaICLookupNames "
   "OleConvertOLESTREAMToIStorageEx2 PerformOperationOverUrlCacheA PlgBlt RIMRegisterForInput RealShellExecuteA RealShellExecuteW RemoteRegQueryInfoKeyWrapper RxNetServerEnum "
   "ScriptGetFontAlternateGlyphs SetupPromptForDiskA SetupPromptForDiskW WNetUseConnection4A WNetUseConnection4W WTSSendMessageA WTSSendMessageW do_echo_rep do_echo_req "
   "pSetupHandleFailedVerification "},
  {11,
   " AccessCheckAndAuditAlarmA AccessCheckAndAuditAlarmW AccessCheckByType AccessCheckByTypeResultList AsyncGetClassBits BuildIoRingReadFile BuildIoRingWriteFileGather "
   "ChangeServiceConfigA ChangeServiceConfigW CommitUrlCacheEntryA CommitUrlCacheEntryW CorePrinterDriverInstalledA CorePrinterDriverInstalledW CreateProcessAsUserA "
   "CreateProcessWithLogonW CryptQueryObject DsRoleDemoteDc EnableTraceEx2 EngBitBlt EngPlgBlt EngStretchBlt GdiAlphaBlend GdiTransparentBlt GetPerTcp6ConnectionEStats "
   "GetPerTcpConnectionEStats I_BrowserServerEnum IcmpSendEcho2 LogonUserExExW MakeAbsoluteSD NetAuditRead NetErrorLogRead OleCreatePropertyFrame PerfRegQueryInfoKey "
   "RealShellExecuteExA RealShellExecuteExW RegCreateKeyTransactedA RegCreateKeyTransactedW RegisterConsoleVDM RsopAccessCheckByType SetupCopyErrorA SetupCopyErrorW "
   "SetupInstallFromInfSectionA SetupInstallFromInfSectionW TreeResetNamedSecurityInfoA TreeResetNamedSecurityInfoW TreeSetNamedSecurityInfoA TreeSetNamedSecurityInfoW "},
  {12,
   " BaseCheckElevation BuildIoRingWriteFile CreateLinkFileEx CreateProcessInternalA CreateProcessInternalW CreateUpDownControl DsRoleUpgradeDownlevelServer ElfReportEventA "
   "ElfReportEventW EnableTraceEx GdipDrawImagePointsRect GdipDrawImagePointsRectI I_NetAccountDeltas I_NetAccountSync Icmp6SendEcho2 IcmpSendEcho2Ex "
   "InitializeSecurityContextA InitializeSecurityContextW LpkTabbedTextOut LsaICLookupNamesWithCreds LsaICLookupSidsWithCreds MaskBlt NtVdm64CreateProcessInternalW "
   "ObjectOpenAuditAlarmA ObjectOpenAuditAlarmW OleCreateEx OleCreateFromDataEx OleCreateLinkEx OleCreateLinkFromDataEx OleCreateLinkToFileEx RegQueryInfoKeyU "
   "SaslInitializeSecurityContextA SaslInitializeSecurityContextW SetAddrInfoExA SetAddrInfoExW UserLpkTabbedTextOut "},
  {13,
   " BaseCheckRunApp CreateServiceA CreateServiceW CreateToolbarEx CreateWindowInBand CredpValidateTargetName CryptDecodeMessage EngStretchBltROP OleCreateFromFileEx "
   "ScriptPositionSingleGlyph ScriptStringAnalyse "},
  {14,
   " BasepCheckBadapp CreateWindowInBandEx GdipDrawImageRectRect GdipDrawImageRectRectI LsaLogonUser "},
  {15,
   " BasepGetAppCompatData ElfReportEventAndSourceW "},
  {16,
   " AccessCheckByTypeAndAuditAlarmA AccessCheckByTypeAndAuditAlarmW AccessCheckByTypeResultListAndAuditAlarmA AccessCheckByTypeResultListAndAuditAlarmW ScriptShapeOpenType "},
  {17,
   " AccessCheckByTypeResultListAndAuditAlarmByHandleA AccessCheckByTypeResultListAndAuditAlarmByHandleW DsRoleDcAsDc "},
  {18,
   " BasepQueryAppCompat ScriptPlaceOpenType "},
  {20,
   " BasepConstructSxsCreateProcessMessage "},
  {21,
   " BasepProcessInvalidImage "},
};

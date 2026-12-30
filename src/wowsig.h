/* written by tools/dev/mkwow.py from the MinGW-w64 headers: how 32-bit programs call Windows functions (wow.c). Do not edit. */
static const u8 wow_pool[]={
  0,1,1,7,1,0,2,4,2,1,2,2,0,1,9,3,3,3,3,1,1,2,2,2,0,1,1,2,0,1,2,2,2,0,1,4,2,2,2,2,0,1,4,2,2,1,2,0,0,1,2,0,1,3,7,39,2,6,0,0,
  1,7,43,0,0,3,2,2,1,0,0,3,1,1,7,5,0,0,2,2,1,0,1,1,1,0,0,4,2,1,2,1,0,0,3,2,1,1,0,0,4,1,1,7,5,1,1,1,1,7,72,1,0,1,2,1,0,0,1,0,
  5,2,2,2,1,2,1,1,0,0,0,3,2,1,2,1,1,2,2,2,1,1,3,2,2,2,1,0,1,1,0,0,1,7,0,0,1,4,2,1,1,2,0,1,5,2,1,1,1,2,0,2,2,1,9,0,0,1,6,2,
  1,2,1,2,2,0,1,3,2,1,1,0,1,4,2,1,1,1,0,1,5,2,1,1,1,1,0,1,11,2,1,1,1,1,1,1,1,1,1,6,0,1,11,2,1,1,1,1,2,1,1,1,1,1,0,1,4,2,1,2,
  2,0,1,9,2,1,1,1,1,1,1,1,1,0,1,0,0,2,2,2,2,0,1,2,2,1,0,1,4,2,2,1,1,0,1,2,1,1,0,2,2,2,7,2,0,1,9,2,1,1,1,1,2,1,1,1,0,2,1,2,
  0,0,2,7,3,2,0,0,2,7,4,2,0,2,5,9,1,2,1,2,2,0,1,2,2,7,5,0,1,3,2,2,2,0,2,2,2,3,0,1,1,7,6,0,1,1,7,7,0,1,5,2,2,1,2,6,0,1,6,2,
  2,1,7,8,1,7,9,0,0,0,0,1,5,2,1,2,2,6,0,1,1,6,0,1,9,2,1,7,10,2,1,1,2,1,2,0,1,8,2,1,1,2,1,1,2,1,0,1,4,2,2,2,1,0,6,2,2,2,0,1,
  6,1,1,2,1,2,1,0,1,9,2,1,2,1,2,1,2,2,2,0,1,5,2,1,2,1,1,0,1,2,1,2,0,1,2,2,6,0,1,4,2,1,6,2,0,1,3,2,2,1,0,1,6,2,2,9,2,2,2,1,
  0,2,5,2,1,1,1,1,0,1,3,1,2,2,0,2,2,2,1,0,2,5,1,1,1,1,2,0,2,1,8,11,0,2,1,8,12,0,2,3,2,1,1,0,2,4,2,2,2,2,0,2,6,2,2,1,6,2,1,0,
  2,6,2,2,1,2,2,1,0,2,6,2,2,2,1,1,7,13,0,2,5,2,2,2,9,1,2,0,1,2,2,7,13,0,2,4,1,1,1,1,0,2,4,7,13,1,1,2,0,2,4,7,13,2,1,1,0,2,7,2,
  1,1,7,13,1,1,2,0,2,6,2,7,13,1,1,1,2,0,2,14,1,1,1,1,1,1,1,1,1,1,1,1,1,2,0,2,2,1,1,0,2,7,2,1,1,1,1,2,2,0,2,4,2,1,1,1,0,2,7,2,
  1,1,1,1,1,1,0,2,1,7,14,0,2,4,2,2,2,1,0,2,2,7,13,2,0,2,0,0,2,3,7,13,1,2,0,2,8,2,1,1,1,1,1,1,7,13,0,2,3,1,1,1,0,1,4,6,6,7,13,1,
  0,1,10,2,2,7,13,7,13,1,1,2,2,7,15,7,16,0,1,11,2,2,2,7,13,7,13,1,1,2,2,7,17,7,16,0,1,10,2,2,7,13,7,13,1,1,2,2,7,17,7,16,0,2,7,2,7,13,2,9,
  3,2,1,2,0,2,8,2,7,13,2,9,3,2,1,2,2,0,1,9,2,1,1,7,18,1,2,1,7,18,6,0,2,6,1,1,1,1,1,1,0,2,6,7,13,1,1,2,1,1,0,2,1,1,0,2,6,7,13,2,
  9,3,2,1,2,0,1,4,1,2,2,2,0,2,12,1,2,2,1,1,1,1,1,2,2,2,2,0,2,4,2,1,1,7,13,0,1,5,6,2,2,1,1,0,1,3,2,1,2,0,0,1,7,19,0,1,8,2,1,2,
  1,2,1,2,7,5,0,2,1,8,20,0,1,9,2,1,1,2,1,1,1,2,1,0,1,5,2,2,1,2,1,0,1,6,2,2,1,2,1,2,0,1,7,2,2,2,6,1,1,1,0,1,3,2,1,6,0,1,6,2,
  1,7,13,1,1,6,0,1,2,2,8,2,0,1,3,2,9,4,2,0,1,4,2,1,2,1,0,1,4,2,2,9,5,2,0,1,4,2,2,9,6,2,0,1,5,2,2,9,6,2,1,0,1,2,9,3,1,0,1,3,
  9,4,1,2,0,0,1,1,0,2,5,1,1,8,12,1,2,0,1,8,2,1,1,1,2,2,1,2,0,2,3,2,2,2,0,2,3,2,2,1,0,1,5,2,1,6,6,1,0,2,6,2,1,2,1,2,1,0,1,1,
  7,21,0,1,1,9,7,0,1,7,1,2,1,1,2,1,6,0,1,5,2,2,2,1,1,0,0,1,7,22,0,1,5,1,1,2,7,23,2,0,1,4,2,2,8,22,6,0,1,6,2,2,1,1,7,24,1,0,1,3,
  2,2,7,25,0,1,3,2,2,7,26,0,1,3,2,2,7,27,0,1,3,2,2,7,28,0,1,3,1,2,1,1,2,0,0,0,2,6,6,0,1,7,2,2,1,1,2,2,1,0,1,6,1,1,2,2,2,1,0,1,
  5,2,2,2,2,2,0,1,3,2,7,3,2,0,1,4,2,1,2,6,0,1,2,2,7,14,0,1,2,1,6,0,1,5,2,1,2,1,2,0,1,4,1,1,2,1,0,1,3,1,7,29,2,0,1,4,2,1,1,7,
  30,0,1,4,2,1,1,7,31,0,1,4,7,20,2,1,1,0,1,3,1,2,6,0,1,7,2,2,2,2,2,2,1,0,1,8,2,1,1,6,6,6,6,6,0,0,1,7,32,0,1,1,7,33,0,1,1,7,34,0,
  1,3,2,1,7,35,0,1,4,2,7,5,2,1,0,1,5,2,7,5,2,1,1,0,1,6,2,2,2,2,1,2,0,1,3,2,6,6,0,1,4,2,6,6,2,0,1,5,1,1,1,1,2,0,1,5,2,2,2,2,
  1,0,1,5,2,2,6,6,1,0,1,6,2,7,36,1,2,1,1,0,1,4,2,2,6,2,0,1,3,2,6,2,0,0,1,7,15,0,0,1,7,17,0,1,5,1,1,2,1,2,0,1,4,1,2,1,2,0,1,7,
  2,2,1,1,2,2,2,0,3,0,0,1,8,2,2,1,2,2,2,2,1,0,2,2,1,2,0,0,1,7,37,0,1,6,2,2,1,2,1,1,0,2,3,2,1,2,0,2,3,1,2,2,0,1,5,2,1,2,2,2,
  0,1,8,2,1,2,1,7,38,2,1,1,0,2,4,1,2,2,2,0,1,4,7,39,1,2,6,0,1,3,7,39,1,2,0,1,4,7,39,9,8,2,6,0,0,1,7,39,0,0,1,7,40,0,1,2,7,19,1,0,
  1,3,7,19,1,1,0,1,4,2,1,1,6,0,1,5,2,1,1,2,2,0,1,4,2,1,1,8,30,0,1,4,2,1,1,8,31,0,3,3,2,3,3,0,2,2,2,7,41,0,2,4,2,7,41,7,41,1,0,2,
  5,2,1,2,2,1,0,2,6,2,2,2,1,1,2,0,1,2,2,7,20,0,1,4,2,6,1,2,0,1,3,2,7,42,1,0,1,4,1,2,1,1,0,2,6,2,2,1,1,1,1,0,1,6,2,1,1,1,1,7,
  5,0,2,5,2,1,1,1,2,0,2,6,2,1,1,1,2,2,0,1,3,1,1,2,0,1,1,8,44,0,2,2,3,1,0,1,5,2,2,9,2,2,1,0,1,6,2,1,1,1,1,1,0,1,5,1,15,1,1,1,
  0,1,3,1,1,1,0,1,5,1,9,10,2,1,6,0,1,6,2,7,45,1,2,2,2,0,1,5,2,7,46,2,1,1,0,2,3,1,1,2,0,1,5,7,20,2,1,1,1,0,1,6,2,2,1,2,2,2,0,1,
  4,2,1,2,7,5,0,1,4,1,1,2,2,0,1,4,2,2,7,47,1,0,1,8,2,1,1,1,6,2,1,1,0,1,2,2,7,48,0,1,2,2,3,0,1,6,1,2,2,2,2,2,0,1,3,9,7,2,2,0,
  0,4,1,1,1,15,0,0,3,7,49,2,1,0,1,5,2,2,1,2,2,0,1,5,2,2,1,2,7,5,0,1,5,2,2,1,7,5,9,11,0,1,3,2,2,6,0,1,9,2,2,1,2,1,1,7,13,6,2,0,
  1,8,2,1,2,2,2,2,2,2,0,1,7,2,2,2,1,2,2,2,0,1,5,2,1,1,2,1,0,1,5,2,2,1,1,6,0,1,12,2,2,2,2,2,2,2,2,2,2,2,2,0,1,6,2,2,2,2,2,2,
  0,1,6,2,2,2,1,2,1,0,1,6,2,2,1,1,2,1,0,1,1,8,25,0,1,1,8,26,0,1,1,8,27,0,1,1,8,28,0,1,6,6,2,9,12,2,1,1,0,1,6,2,2,2,1,2,2,0,1,7,
  2,1,1,1,1,1,1,0,0,1,7,50,0,0,3,2,2,2,0,0,2,7,50,2,0,2,2,2,6,0,0,2,1,2,0,2,2,1,7,51,0,0,4,1,1,2,2,0,1,3,2,2,8,13,0,1,4,2,2,2,
  6,0,2,5,2,1,7,52,1,1,0,2,5,2,1,7,53,1,1,0,1,5,2,1,2,1,6,0,1,3,1,1,7,54,0,1,5,2,2,2,1,2,0,1,6,2,2,2,1,2,6,0,2,5,2,1,1,2,2,0,
  2,7,2,1,2,2,1,1,6,0,1,2,9,13,1,0,1,12,2,1,1,1,1,1,1,1,1,2,2,1,0,1,4,1,7,55,2,6,0,1,4,1,7,56,2,6,0,1,4,2,3,2,1,0,1,2,2,8,57,0,
  1,7,2,1,1,2,2,2,2,0,2,4,2,2,1,9,14,0,2,1,9,0,0,1,6,2,2,1,9,15,2,1,0,1,7,2,2,1,9,15,2,7,58,1,0,1,7,2,2,1,1,1,1,1,0,1,3,2,1,7,
  59,0,1,5,2,7,59,2,1,7,60,0,2,6,2,2,2,2,2,1,0,1,1,7,61,0,1,1,7,62,0,1,2,1,7,63,0,1,2,8,64,2,0,1,2,1,7,65,0,1,3,7,40,7,19,1,0,1,4,7,
  40,7,0,1,1,0,1,13,2,1,1,1,1,1,1,1,1,2,2,1,1,0,1,2,6,2,0,1,5,1,1,2,1,1,0,1,6,1,1,2,2,1,2,0,1,6,1,1,2,2,1,1,0,1,7,1,1,2,2,1,
  1,2,0,1,1,7,66,0,1,7,2,1,1,1,1,2,2,0,1,6,2,1,1,1,2,2,0,1,3,2,2,7,20,0,1,1,8,20,0,1,1,7,0,0,1,1,7,19,0,1,5,2,1,1,1,7,5,0,1,7,
  2,1,2,2,2,2,6,0,1,1,7,67,0,0,1,7,67,0,3,3,3,1,1,0,1,3,2,1,3,0,2,4,2,2,1,1,0,2,7,2,2,2,1,1,7,68,1,0,2,5,2,2,2,1,1,0,2,3,2,7,
  69,2,0,2,4,2,2,7,69,2,0,1,9,2,1,2,1,2,1,2,7,5,9,16,0,2,6,1,1,1,2,1,1,0,1,2,1,7,70,0,1,4,1,15,1,1,0,1,8,1,1,2,1,2,1,2,2,0,2,1,
  3,0,1,2,2,7,71,1,14,1,1,1,14,0,1,1,1,1,1,6,0,1,0,1,9,17,1,1,5,3,14,2,7,73,2,1,1,7,3,2,2,2,2,7,73,2,1,1,6,3,2,2,2,7,73,2,1,3,1,3,
  1,1,2,2,1,1,2,2,2,2,1,2,3,2,2,2,1,0,3,2,2,1,1,3,1,2,1,2,3,9,18,1,2,0,2,6,2,1,9,3,2,1,2,1,1,1,2,1,5,1,5,1,1,2,1,1,1,1,2,1,
  3,1,1,3,2,1,1,1,5,2,5,5,1,4,2,4,4,1,2,2,1,2,1,1,1,9,19,1,2,1,2,1,1,1,5,1,5,2,1,1,1,5,2,3,3,1,1,3,6,6,2,1,1,1,7,74,1,1,1,4,
  1,14,2,1,2,1,1,1,14,1,3,1,1,1,1,2,1,14,1,2,4,2,2,2,14,1,0,1,7,73,1,1,3,14,1,1,1,1,3,14,3,1,1,14,3,2,2,1,1,1,2,1,2,1,3,1,14,1,2,1,
  1,1,1,1,6,1,1,4,6,2,2,1,1,2,2,2,1,1,2,3,1,2,1,1,2,3,3,2,1,1,1,4,3,2,2,1,1,0,2,6,6,1,1,2,6,6,1,1,3,1,1,7,73,1,1,4,1,2,2,1,
  1,0,1,14,1,1,3,1,1,1,1,3,3,1,3,1,1,1,6,6,2,2,2,2,7,73,1,2,1,9,21,1,1,3,1,2,1,1,1,2,7,74,9,21,0,0,1,9,22,1,5,2,5,1,1,2,1,9,20,1,
  1,4,2,2,2,10,1,1,4,2,2,2,11,1,1,4,2,1,1,1,1,1,5,2,2,1,1,1,1,1,3,2,2,7,73,1,5,3,2,6,7,73,1,3,3,2,6,1,1,1,2,1,7,73,1,1,4,2,2,2,
  2,1,1,3,2,2,1,1,2,3,2,1,2,1,2,4,2,2,2,7,73,1,14,2,2,2,1,1,3,6,2,2,1,14,3,2,2,14,1,1,4,6,2,2,14,1,1,4,6,2,2,2,1,5,1,2,1,4,1,4,
  1,2,5,2,2,2,2,9,23,1,3,2,1,1,1,1,2,14,2,1,2,3,2,1,14,1,5,3,5,5,5,1,4,3,4,4,4,1,1,3,14,2,10,1,1,2,2,14,0,0,1,7,75,1,5,2,5,2,1,4,
  2,4,2,1,1,3,14,2,11,0,1,4,2,2,8,75,6,1,4,2,4,1,1,3,1,5,1,3,1,4,1,2,4,2,2,2,2,1,2,4,2,6,2,2,1,1,5,6,2,2,2,2,1,1,2,2,10,1,0,4,
  2,2,2,9,23,1,0,5,2,2,2,9,24,2,0,1,6,2,2,1,1,2,2,0,1,5,1,7,71,7,71,7,71,2,1,0,2,14,2,1,1,4,14,2,1,2,1,2,2,1,9,25,1,1,3,2,2,10,1,5,
  2,2,6,1,4,2,2,6,1,2,3,2,2,6,1,1,3,2,6,1,1,1,3,2,2,11,1,1,3,14,2,2,0,1,6,6,1,2,2,2,1,0,1,3,2,7,78,1,1,1,2,2,11,
};
static const struct { const char *name; u16 sig; } wow_sigs[]={      /* sorted */
  {"AcquireSRWLockExclusive",150},{"AcquireSRWLockShared",150},{"AddAccessAllowedAce",155},{"AddAccessAllowedAceEx",162},{"AddAccessDeniedAce",155},
  {"AddAccessDeniedAceEx",162},{"AddMandatoryAce",162},{"AddVectoredContinueHandler",170},{"AddVectoredExceptionHandler",170},{"AdjustTokenPrivileges",176},
  {"AdjustWindowRect",185},{"AdjustWindowRectEx",191},{"AdjustWindowRectExForDpi",198},{"AllocateAndInitializeSid",206},{"AlphaBlend",220},{"AppendMenuA",234},
  {"AppendMenuW",234},{"Arc",241},{"AreDpiAwarenessContextsEqual",28},{"AreFileApisANSI",253},{"AssignProcessToJobObject",28},{"AttachConsole",81},
  {"AvRevertMmThreadCharacteristics",24},{"AvSetMmThreadCharacteristicsA",256},{"AvSetMmThreadCharacteristicsW",256},{"AvSetMmThreadPriority",261},
  {"BCryptGenRandom",266},{"Beep",273},{"BeginPaint",278},{"BitBlt",284},{"BrandingFormatString",296},{"BuildTrusteeWithNameW",300},{"BuildTrusteeWithSidA",306},
  {"BuildTrusteeWithSidW",300},{"CLSIDFromString",28},{"CallWindowProcA",312},{"CallWindowProcW",312},{"CancelIo",24},{"CancelIoEx",321},
  {"CancelMibChangeNotify2",24},{"CancelSynchronousIo",24},{"CancelWaitableTimer",24},{"ChangeWindowMessageFilterEx",155},{"CharLowerA",296},{"CharLowerW",296},
  {"CharNextA",296},{"CharNextW",296},{"CharPrevA",256},{"CharPrevW",256},{"CharUpperA",296},{"CharUpperBuffW",261},{"CharUpperW",296},{"CheckDlgButton",185},
  {"CheckMenuItem",185},{"CheckMenuRadioItem",198},{"CheckRadioButton",191},{"CheckTokenMembership",327},{"ChildWindowFromPoint",333},{"ChooseColorA",338},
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
  {"CreateWindowExA",852},{"CreateWindowExW",852},{"CreateWindowStationW",867},{"CryptAcquireContextA",875},{"CryptAcquireContextW",875},{"CryptGenRandom",883},
  {"CryptReleaseContext",261},{"DebugBreak",367},{"DecodePointer",296},{"DefDlgProcA",5},{"DefDlgProcW",5},{"DefWindowProcA",5},{"DefWindowProcW",5},
  {"DeleteCriticalSection",889},{"DeleteDC",24},{"DeleteFileA",24},{"DeleteFileW",24},{"DeleteMenu",185},{"DeleteObject",24},{"DeleteProcThreadAttributeList",47},
  {"DestroyAcceleratorTable",24},{"DestroyCaret",253},{"DestroyIcon",24},{"DestroyMenu",24},{"DestroyWindow",24},{"DeviceIoControl",894},
  {"DialogBoxIndirectParamA",558},{"DialogBoxIndirectParamW",558},{"DialogBoxParamA",558},{"DialogBoxParamW",558},{"DisableThreadLibraryCalls",24},
  {"DiscardVirtualMemory",28},{"DisconnectNamedPipe",24},{"DispatchMessageA",906},{"DispatchMessageW",906},{"DisplayConfigGetDeviceInfo",24},{"DrawEdge",266},
  {"DrawFocusRect",28},{"DrawIcon",155},{"DrawIconEx",911},{"DrawMenuBar",24},{"DrawTextA",923},{"DrawTextExA",931},{"DrawTextExW",931},{"DrawTextW",923},
  {"DuplicateHandle",940},{"DuplicateIcon",256},{"DuplicateToken",950},{"DuplicateTokenEx",956},{"Ellipse",198},{"EmptyClipboard",253},{"EnableMenuItem",185},
  {"EnableWindow",261},{"EncodePointer",296},{"EndDialog",28},{"EndPaint",966},{"EnterCriticalSection",889},{"EnumChildWindows",972},{"EnumDisplayDevicesA",979},
  {"EnumDisplayDevicesW",979},{"EnumDisplayMonitors",986},{"EnumDynamicTimeZoneInformation",447},{"EnumFontFamiliesA",994},{"EnumFontFamiliesExA",1002},
  {"EnumFontFamiliesExW",1002},{"EnumFontFamiliesW",994},{"EnumProcesses",883},{"EnumSystemLocalesW",1011},{"EnumUILanguagesW",1017},{"EqualPrefixSid",28},
  {"EqualRect",28},{"EqualRgn",28},{"EqualSid",28},{"ExcludeClipRect",198},{"ExitProcess",1024},{"ExitThread",1024},{"ExitWindowsEx",273},
  {"ExpandEnvironmentStringsA",464},{"ExpandEnvironmentStringsW",464},{"ExtCreatePen",1028},{"ExtSelectClipRgn",464},{"ExtTextOutA",1037},{"ExtTextOutW",1037},
  {"ExtractAssociatedIconA",1048},{"ExtractAssociatedIconW",1048},{"ExtractIconA",1054},{"ExtractIconExA",1060},{"ExtractIconExW",1060},{"ExtractIconW",1054},
  {"FileTimeToSystemTime",28},{"FillConsoleOutputAttribute",162},{"FillConsoleOutputCharacterA",162},{"FillRect",327},{"FillRgn",327},{"FindClose",24},
  {"FindFirstFileA",256},{"FindFirstFileExW",1068},{"FindFirstFileW",256},{"FindNextFileA",28},{"FindNextFileW",28},{"FindResourceA",1048},
  {"FindResourceExA",671},{"FindResourceExW",671},{"FindResourceW",1048},{"FindWindowA",256},{"FindWindowExA",523},{"FindWindowExW",523},{"FlashWindow",261},
  {"FlashWindowEx",1077},{"FlsAlloc",1082},{"FlsFree",81},{"FlsGetValue",830},{"FlsSetValue",447},{"FlushConsoleInputBuffer",24},{"FlushFileBuffers",24},
  {"FlushInstructionCache",327},{"FlushViewOfFile",28},{"FormatMessageA",1087},{"FormatMessageW",1087},{"FrameRect",327},{"FrameRgn",1097},{"FreeAddrInfoW",1105},
  {"FreeConsole",253},{"FreeEnvironmentStringsA",24},{"FreeEnvironmentStringsW",24},{"FreeLibrary",24},{"FreeLibraryAndExitThread",76},{"FreeMibTable",47},
  {"FreeSid",296},{"GdiFlush",253},{"GetACP",253},{"GetAce",950},{"GetAclInformation",266},{"GetActiveWindow",684},{"GetAdaptersAddresses",1110},
  {"GetAddrInfoW",1119},{"GetAncestor",494},{"GetAsyncKeyState",81},{"GetAwarenessFromDpiAwarenessContext",24},{"GetBestInterface",447},{"GetBestInterfaceEx",28},
  {"GetBinaryTypeW",28},{"GetBitmapBits",883},{"GetBkColor",24},{"GetBkMode",24},{"GetCPInfo",447},{"GetCapture",684},{"GetCaretBlinkTime",253},
  {"GetCharABCWidthsFloatA",155},{"GetCharWidth32A",155},{"GetCharWidth32W",155},{"GetCharWidthA",155},{"GetCharWidthW",155},{"GetCharacterPlacementW",1127},
  {"GetClassInfoA",1137},{"GetClassInfoExA",1144},{"GetClassInfoExW",1151},{"GetClassInfoW",1158},{"GetClassLongA",261},{"GetClassLongW",261},
  {"GetClientRect",28},{"GetClipBox",28},{"GetClipRgn",28},{"GetClipboardData",830},{"GetClipboardFormatNameA",1165},{"GetClipboardFormatNameW",1165},
  {"GetClipboardOwner",684},{"GetCommState",28},{"GetCommandLineA",684},{"GetCommandLineW",684},{"GetComputerNameA",28},{"GetComputerNameExW",488},
  {"GetComputerNameW",28},{"GetConsoleCP",253},{"GetConsoleCursorInfo",28},{"GetConsoleMode",28},{"GetConsoleOutputCP",253},{"GetConsoleScreenBufferInfo",28},
  {"GetConsoleWindow",684},{"GetCurrentDirectoryA",447},{"GetCurrentDirectoryW",447},{"GetCurrentObject",494},{"GetCurrentProcess",684},
  {"GetCurrentProcessExplicitAppUserModelID",378},{"GetCurrentProcessId",253},{"GetCurrentProcessToken",1171},{"GetCurrentProcessorNumber",253},
  {"GetCurrentThread",684},{"GetCurrentThreadId",253},{"GetCurrentThreadStackLimits",1174},{"GetCursorPos",24},{"GetDC",296},{"GetDIBits",1179},
  {"GetDateFormatW",1189},{"GetDesktopWindow",684},{"GetDeviceCaps",261},{"GetDialogBaseUnits",253},{"GetDiskFreeSpaceA",1198},{"GetDiskFreeSpaceExA",33},
  {"GetDiskFreeSpaceExW",33},{"GetDiskFreeSpaceW",1198},{"GetDisplayConfigBufferSizes",488},{"GetDlgCtrlID",24},{"GetDlgItem",494},{"GetDlgItemInt",979},
  {"GetDlgItemTextA",979},{"GetDlgItemTextW",979},{"GetDoubleClickTime",253},{"GetDpiForMonitor",234},{"GetDpiForSystem",253},{"GetDpiForWindow",24},
  {"GetDriveTypeA",24},{"GetDriveTypeW",24},{"GetDynamicTimeZoneInformation",24},{"GetEffectiveRightsFromAclW",1206},{"GetEnvironmentStrings",684},
  {"GetEnvironmentStringsA",684},{"GetEnvironmentStringsW",684},{"GetEnvironmentVariableA",464},{"GetEnvironmentVariableW",464},{"GetExitCodeProcess",28},
  {"GetExitCodeThread",28},{"GetFileAttributesA",24},{"GetFileAttributesExA",883},{"GetFileAttributesExW",883},{"GetFileAttributesW",24},
  {"GetFileInformationByHandle",28},{"GetFileInformationByHandleEx",979},{"GetFileInformationByName",979},{"GetFileSize",28},{"GetFileSizeEx",28},
  {"GetFileTime",33},{"GetFileType",24},{"GetFinalPathNameByHandleA",266},{"GetFinalPathNameByHandleW",266},{"GetFocus",684},{"GetForegroundWindow",684},
  {"GetFullPathNameA",1213},{"GetFullPathNameW",1213},{"GetHandleInformation",28},{"GetIconInfo",1220},{"GetIfEntry2",24},{"GetIpForwardTable2",1226},
  {"GetIpInterfaceTable",1226},{"GetKernelObjectSecurity",1231},{"GetKeyState",81},{"GetKeyboardLayout",830},{"GetKeyboardLayoutList",1226},
  {"GetKeyboardState",24},{"GetLastError",253},{"GetLayout",24},{"GetLengthSid",24},{"GetLocalTime",47},{"GetLocaleInfoA",1239},{"GetLocaleInfoEx",979},
  {"GetLocaleInfoW",1239},{"GetLogicalDriveStringsA",447},{"GetLogicalDrives",253},{"GetLogicalProcessorInformationEx",1246},{"GetLongPathNameA",464},
  {"GetLongPathNameW",464},{"GetMenu",296},{"GetMenuItemCount",24},{"GetMenuItemID",261},{"GetMenuItemInfoA",1253},{"GetMenuItemInfoW",1261},
  {"GetMenuItemRect",40},{"GetMenuState",185},{"GetMenuStringA",439},{"GetMenuStringW",439},{"GetMessageA",1269},{"GetMessageExtraInfo",684},
  {"GetMessagePos",253},{"GetMessageTime",253},{"GetMessageW",1269},{"GetModuleBaseNameA",406},{"GetModuleBaseNameW",406},{"GetModuleFileNameA",464},
  {"GetModuleFileNameExA",406},{"GetModuleFileNameExW",406},{"GetModuleFileNameW",464},{"GetModuleHandleA",296},{"GetModuleHandleExA",1277},
  {"GetModuleHandleExW",1277},{"GetModuleHandleW",296},{"GetMonitorInfoA",28},{"GetMonitorInfoW",28},{"GetNamedPipeClientProcessId",28},
  {"GetNamedPipeHandleStateA",1283},{"GetNamedPipeInfo",1198},{"GetNamedPipeServerProcessId",28},{"GetNamedSecurityInfoW",1293},{"GetNativeSystemInfo",1304},
  {"GetNextDlgGroupItem",1054},{"GetNextDlgTabItem",1054},{"GetNumberOfConsoleInputEvents",28},{"GetOEMCP",253},{"GetObjectA",883},{"GetObjectType",24},
  {"GetObjectW",883},{"GetOpenFileNameA",1309},{"GetOpenFileNameW",1314},{"GetOutlineTextMetricsA",1319},{"GetOverlappedResult",1326},
  {"GetOverlappedResultEx",1334},{"GetParent",296},{"GetPhysicallyInstalledSystemMemory",24},{"GetPixel",185},{"GetPriorityClass",24},
  {"GetPrivateProfileIntA",40},{"GetPrivateProfileIntW",40},{"GetPrivateProfileStringA",1343},{"GetPrivateProfileStringW",1343},{"GetProcAddress",256},
  {"GetProcessAffinityMask",1352},{"GetProcessHeap",684},{"GetProcessId",24},{"GetProcessIdOfThread",24},{"GetProcessMemoryInfo",464},{"GetProcessTimes",1198},
  {"GetProcessWindowStation",684},{"GetProcessWorkingSetSize",1352},{"GetProcessWorkingSetSizeEx",1358},{"GetProductInfo",1365},{"GetProfileIntA",464},
  {"GetProfileStringA",1373},{"GetPropA",256},{"GetPropW",256},{"GetQueueStatus",81},{"GetQueuedCompletionStatus",1381},{"GetQueuedCompletionStatusEx",1389},
  {"GetROP2",24},{"GetRgnBox",28},{"GetSaveFileNameA",1309},{"GetSaveFileNameW",1314},{"GetScrollInfo",883},{"GetSecurityDescriptorControl",327},
  {"GetSecurityDescriptorDacl",1399},{"GetSecurityDescriptorGroup",1406},{"GetSecurityDescriptorLength",24},{"GetSecurityDescriptorOwner",1406},
  {"GetSecurityDescriptorSacl",1399},{"GetSecurityInfo",1293},{"GetShortPathNameW",464},{"GetSidIdentifierAuthority",296},{"GetSidLengthRequired",81},
  {"GetSidSubAuthority",494},{"GetSidSubAuthorityCount",296},{"GetStartupInfoA",1412},{"GetStartupInfoW",1417},{"GetStdHandle",830},{"GetStockObject",830},
  {"GetStretchBltMode",24},{"GetStringTypeA",1422},{"GetStringTypeW",1430},{"GetSubMenu",494},{"GetSysColor",81},{"GetSysColorBrush",830},
  {"GetSystemDefaultLCID",253},{"GetSystemDefaultLangID",253},{"GetSystemDirectoryA",261},{"GetSystemDirectoryW",261},{"GetSystemFirmwareTable",1239},
  {"GetSystemInfo",1304},{"GetSystemMenu",494},{"GetSystemMetrics",81},{"GetSystemMetricsForDpi",273},{"GetSystemPowerStatus",24},{"GetSystemTime",47},
  {"GetSystemTimeAsFileTime",47},{"GetSystemTimePreciseAsFileTime",47},{"GetSystemTimes",327},{"GetTempFileNameW",40},{"GetTempPathA",447},{"GetTempPathW",447},
  {"GetTextAlign",24},{"GetTextColor",24},{"GetTextExtentExPointA",1437},{"GetTextExtentPoint32A",40},{"GetTextExtentPoint32W",40},{"GetTextExtentPointA",40},
  {"GetTextExtentPointW",40},{"GetTextFaceA",883},{"GetTextFaceW",883},{"GetTextMetricsA",28},{"GetTextMetricsW",28},{"GetThreadDescription",452},
  {"GetThreadDesktop",830},{"GetThreadDpiAwarenessContext",684},{"GetThreadIOPendingFlag",28},{"GetThreadId",24},{"GetThreadLocale",253},{"GetThreadPriority",24},
  {"GetThreadTimes",1198},{"GetThreadUILanguage",253},{"GetTickCount",253},{"GetTickCount64",1447},{"GetTimeFormatW",1189},{"GetTimeZoneInformation",24},
  {"GetTimeZoneInformationForYear",488},{"GetTokenInformation",1231},{"GetUnicastIpAddressTable",1226},{"GetUserDefaultLCID",253},{"GetUserDefaultLangID",253},
  {"GetUserDefaultLocaleName",261},{"GetUserDefaultUILanguage",253},{"GetUserNameA",28},{"GetUserNameExW",488},{"GetUserNameW",28},
  {"GetUserObjectInformationW",1231},{"GetVersion",253},{"GetVersionExA",24},{"GetVersionExW",24},{"GetViewportOrgEx",28},{"GetVolumeInformationA",1450},
  {"GetVolumeInformationW",1450},{"GetVolumePathNameA",464},{"GetVolumePathNameW",464},{"GetWindow",494},{"GetWindowDC",296},{"GetWindowLongA",261},
  {"GetWindowLongW",261},{"GetWindowOrgEx",28},{"GetWindowPlacement",28},{"GetWindowRect",28},{"GetWindowTextA",464},{"GetWindowTextLengthA",24},
  {"GetWindowTextLengthW",24},{"GetWindowTextW",464},{"GetWindowThreadProcessId",28},{"GetWindowsDirectoryA",261},{"GetWindowsDirectoryW",261},
  {"GlobalAlloc",1461},{"GlobalFree",296},{"GlobalLock",296},{"GlobalMemoryStatus",1466},{"GlobalMemoryStatusEx",24},{"GlobalReAlloc",1054},{"GlobalUnlock",24},
  {"GradientFill",1471},{"HeapAlloc",1480},{"HeapCreate",1486},{"HeapFree",883},{"HeapQueryInformation",370},{"HeapReAlloc",5},{"HeapSetInformation",234},
  {"HeapSize",1480},{"HeapValidate",883},{"HideCaret",24},{"HiliteMenuItem",266},{"HttpQueryInfoA",1492},{"IIDFromString",28},{"ILCreateFromPathA",296},
  {"ILCreateFromPathW",296},{"ILFree",47},{"IcmpCloseHandle",24},{"IcmpCreateFile",684},{"IcmpSendEcho",1500},{"ImmGetCompositionStringW",979},
  {"ImmGetContext",296},{"ImmReleaseContext",28},{"ImmSetCompositionFontA",28},{"ImmSetCompositionWindow",28},{"ImpersonateSelf",81},{"InetNtopA",1512},
  {"InetNtopW",1512},{"InetPtonA",488},{"InetPtonW",488},{"InflateRect",185},{"InitCommonControls",367},{"InitCommonControlsEx",24},
  {"InitOnceBeginInitialize",1519},{"InitOnceComplete",1527},{"InitOnceExecuteOnce",1534},{"InitOnceInitialize",1543},{"InitializeAcl",185},
  {"InitializeConditionVariable",1548},{"InitializeCriticalSection",889},{"InitializeCriticalSectionAndSpinCount",1553},{"InitializeCriticalSectionEx",1559},
  {"InitializeProcThreadAttributeList",1566},{"InitializeSListHead",47},{"InitializeSRWLock",150},{"InitializeSecurityDescriptor",261},{"InitializeSid",464},
  {"InsertMenuA",1573},{"InsertMenuItemA",1581},{"InsertMenuItemW",1589},{"InsertMenuW",1573},{"InterlockedCompareExchange",185},
  {"InterlockedCompareExchange64",1597},{"InterlockedDecrement",24},{"InterlockedExchange",261},{"InterlockedExchangeAdd",261},{"InterlockedFlushSList",296},
  {"InterlockedIncrement",24},{"InterlockedPopEntrySList",296},{"InterlockedPushEntrySList",1603},{"InterlockedPushListSListEx",1609},{"InternetCloseHandle",24},
  {"InternetGetConnectedState",261},{"InternetOpenA",1618},{"InternetOpenUrlA",1626},{"InternetOpenUrlW",1626},{"InternetOpenW",1618},
  {"InternetQueryDataAvailable",40},{"InternetQueryOptionA",234},{"InternetReadFile",40},{"InternetSetOptionA",979},{"IntersectClipRect",198},
  {"IntersectRect",327},{"InvalidateRect",464},{"InvalidateRgn",464},{"InvertRect",28},{"IsBadReadPtr",28},{"IsBadWritePtr",28},{"IsCharAlphaA",81},
  {"IsDBCSLeadByteEx",273},{"IsDebuggerPresent",253},{"IsDialogMessageA",1635},{"IsDialogMessageW",1635},{"IsDlgButtonChecked",261},{"IsIconic",24},{"IsMenu",24},
  {"IsProcessInJob",327},{"IsProcessorFeaturePresent",81},{"IsRectEmpty",24},{"IsThreadAFiber",253},{"IsThreadDesktopComposited",253},{"IsValidAcl",24},
  {"IsValidCodePage",81},{"IsValidDpiAwarenessContext",24},{"IsValidLocale",273},{"IsValidSecurityDescriptor",24},{"IsValidSid",24},{"IsWindow",24},
  {"IsWindowEnabled",24},{"IsWindowVisible",24},{"IsWow64Process",28},{"IsWow64Process2",327},{"IsZoomed",24},{"K32EnumProcessModules",1641},
  {"K32EnumProcesses",883},{"K32GetModuleBaseNameA",406},{"K32GetModuleBaseNameW",406},{"K32GetModuleFileNameExA",406},{"K32GetModuleFileNameExW",406},
  {"K32GetProcessMemoryInfo",1648},{"KillTimer",28},{"LCIDToLocaleName",1655},{"LCMapStringA",418},{"LCMapStringEx",427},{"LCMapStringW",418},
  {"LeaveCriticalSection",889},{"LineTo",185},{"LoadAcceleratorsA",256},{"LoadAcceleratorsW",256},{"LoadBitmapA",256},{"LoadBitmapW",256},{"LoadCursorA",256},
  {"LoadCursorW",256},{"LoadIconA",256},{"LoadIconW",256},{"LoadImageA",1662},{"LoadImageW",1662},{"LoadLibraryA",296},{"LoadLibraryExA",1054},
  {"LoadLibraryExW",1054},{"LoadLibraryW",296},{"LoadMenuA",256},{"LoadMenuIndirectA",296},{"LoadMenuIndirectW",296},{"LoadMenuW",256},{"LoadResource",256},
  {"LoadStringA",979},{"LoadStringW",979},{"LocalAlloc",1461},{"LocalFileTimeToFileTime",28},{"LocalFree",296},{"LocalReAlloc",1054},{"LockFile",198},
  {"LockFileEx",1671},{"LockResource",296},{"LookupIconIdFromDirectory",261},{"LookupIconIdFromDirectoryEx",198},{"LookupPrivilegeValueA",327},
  {"LookupPrivilegeValueW",327},{"LsaFreeMemory",24},{"MapDialogRect",28},{"MapViewOfFile",1681},{"MapViewOfFileEx",1689},{"MapVirtualKeyA",273},
  {"MapVirtualKeyExA",1698},{"MapVirtualKeyExW",1698},{"MapVirtualKeyW",273},{"MapWindowPoints",406},{"MessageBeep",81},{"MessageBoxA",406},
  {"MessageBoxIndirectW",1704},{"MessageBoxW",406},{"ModifyMenuA",1573},{"ModifyMenuW",1573},{"MonitorFromPoint",1709},{"MonitorFromRect",494},
  {"MonitorFromWindow",494},{"MoveFileA",28},{"MoveFileExA",464},{"MoveFileExW",464},{"MoveFileW",28},{"MoveFileWithProgressA",1714},
  {"MoveFileWithProgressW",1714},{"MoveToEx",155},{"MoveWindow",1723},{"MsgWaitForMultipleObjects",1732},{"MsgWaitForMultipleObjectsEx",1732},{"MulDiv",1740},
  {"MultiByteToWideChar",418},{"NotifyIpInterfaceChange",1746},{"NotifyRouteChange2",1746},{"NotifyUnicastIpAddressChange",1746},{"NtClose",24},
  {"NtDelayExecution",447},{"NtQueryInformationProcess",1231},{"NtQueryMultipleValueKey",1755},{"NtQueryObject",1231},{"NtQuerySystemInformation",1430},
  {"NtQueryVolumeInformationFile",1765},{"NtWaitForSingleObject",883},{"NtYieldExecution",253},{"OfferVirtualMemory",464},{"OffsetRect",185},{"OffsetRgn",185},
  {"OffsetViewportOrgEx",155},{"OffsetWindowOrgEx",155},{"OleInitialize",24},{"OleUninitialize",367},{"OpenClipboard",24},{"OpenDesktopW",649},
  {"OpenEventA",1774},{"OpenEventW",1774},{"OpenFileMappingA",1774},{"OpenFileMappingW",1774},{"OpenInputDesktop",706},{"OpenMutexW",1774},{"OpenProcess",706},
  {"OpenProcessToken",950},{"OpenSemaphoreW",1774},{"OpenThread",706},{"OpenThreadToken",1566},{"OpenWaitableTimerW",1774},{"OpenWindowStationW",517},
  {"OutputDebugStringA",47},{"OutputDebugStringW",47},{"PaintRgn",28},{"PatBlt",1723},{"PathAddBackslashW",296},{"PathAppendA",28},{"PathAppendW",28},
  {"PathCchAppend",327},{"PathCchCombine",33},{"PathCchCombineEx",1373},{"PathCchRemoveFileSpec",28},{"PathCchSkipRoot",452},{"PathCombineA",1048},
  {"PathCombineW",1048},{"PathFileExistsA",24},{"PathFileExistsW",24},{"PathFindExtensionA",296},{"PathFindExtensionW",296},{"PathFindFileNameA",296},
  {"PathFindFileNameW",296},{"PathIsDirectoryA",24},{"PathIsDirectoryW",24},{"PathIsRelativeA",24},{"PathIsRelativeW",24},{"PathRemoveExtensionW",47},
  {"PathRemoveFileSpecA",24},{"PathRemoveFileSpecW",24},{"PathStripPathA",47},{"PathStripPathW",47},{"PeekConsoleInputA",40},{"PeekConsoleInputW",40},
  {"PeekMessageA",1780},{"PeekMessageW",1780},{"PeekNamedPipe",1789},{"Pie",241},{"PlaySound",464},{"PlaySoundA",464},{"PlaySoundW",464},{"PolyBezier",464},
  {"PolyBezierTo",464},{"PolyPolygon",406},{"Polygon",464},{"Polyline",464},{"PolylineTo",464},{"PostMessageA",234},{"PostMessageW",234},
  {"PostQueuedCompletionStatus",1798},{"PostQuitMessage",1024},{"PostThreadMessageA",1806},{"PostThreadMessageW",1806},{"PrefetchVirtualMemory",1813},
  {"PrivateExtractIconsW",1821},{"Process32First",1832},{"Process32Next",1832},{"ProcessPrng",28},{"PtInRect",1838},{"PtInRegion",185},{"PulseEvent",24},
  {"QueryDepthSList",24},{"QueryDisplayConfig",1843},{"QueryFullProcessImageNameW",234},{"QueryInformationJobObject",1231},{"QueryInterruptTime",47},
  {"QueryInterruptTimePrecise",47},{"QueryPerformanceCounter",24},{"QueryPerformanceFrequency",24},{"QueryUnbiasedInterruptTime",24},
  {"QueryUnbiasedInterruptTimePrecise",47},{"QueueUserAPC",1852},{"RaiseException",1859},{"RaiseFailFastException",1866},{"ReadConsoleA",1873},
  {"ReadConsoleInputA",40},{"ReadConsoleInputW",40},{"ReadConsoleW",1873},{"ReadFile",1881},{"ReadFileEx",1890},{"RealizePalette",24},{"ReclaimVirtualMemory",28},
  {"RectInRegion",28},{"Rectangle",198},{"RedrawWindow",406},{"RegCloseKey",24},{"RegCreateKeyA",1900},{"RegCreateKeyExA",1906},{"RegCreateKeyExW",1906},
  {"RegCreateKeyW",1900},{"RegDeleteKeyA",28},{"RegDeleteKeyExA",266},{"RegDeleteKeyExW",266},{"RegDeleteKeyW",28},{"RegDeleteTreeA",28},{"RegDeleteTreeW",28},
  {"RegDeleteValueA",28},{"RegDeleteValueW",28},{"RegEnumKeyA",979},{"RegEnumKeyExA",1919},{"RegEnumKeyExW",1919},{"RegEnumKeyW",979},{"RegEnumValueA",1919},
  {"RegEnumValueW",1919},{"RegFlushKey",24},{"RegGetValueA",1930},{"RegGetValueW",1930},{"RegNotifyChangeKeyValue",1940},{"RegOpenKeyA",1900},
  {"RegOpenKeyExA",1948},{"RegOpenKeyExW",1948},{"RegOpenKeyW",1900},{"RegOverridePredefKey",28},{"RegQueryInfoKeyA",1956},{"RegQueryInfoKeyW",1956},
  {"RegQueryValueA",33},{"RegQueryValueExA",1971},{"RegQueryValueExW",1971},{"RegSetKeyValueA",1980},{"RegSetKeyValueW",1980},{"RegSetValueExA",1989},
  {"RegSetValueExW",1989},{"RegisterClassA",1998},{"RegisterClassExA",2003},{"RegisterClassExW",2008},{"RegisterClassW",2013},{"RegisterClipboardFormatA",24},
  {"RegisterClipboardFormatW",24},{"RegisterWaitForSingleObject",2018},{"RegisterWindowMessageA",24},{"RegisterWindowMessageW",24},{"ReleaseCapture",253},
  {"ReleaseDC",28},{"ReleaseMutex",24},{"ReleaseSRWLockExclusive",150},{"ReleaseSRWLockShared",150},{"ReleaseSemaphore",883},{"RemoveDirectoryA",24},
  {"RemoveDirectoryW",24},{"RemoveMenu",185},{"RemovePropA",256},{"RemovePropW",256},{"RemoveVectoredContinueHandler",24},{"RemoveVectoredExceptionHandler",24},
  {"ReplaceFileW",2028},{"ResetEvent",24},{"RestoreDC",261},{"ResumeThread",24},{"RevertToSelf",253},{"RoInitialize",81},{"RoUninitialize",367},
  {"RoundRect",2037},{"RtlCompareMemory",1048},{"RtlFreeUnicodeString",2047},{"RtlGetNtVersionNumbers",2052},{"RtlGetVersion",24},{"RtlInitUnicodeString",2058},
  {"RtlIpv4AddressToStringA",256},{"RtlIpv4AddressToStringW",256},{"RtlNtStatusToDosError",81},{"RtlPcToFileHeader",2064},{"RtlUTF8ToUnicodeN",1231},
  {"RtlUnicodeToUTF8N",1231},{"SHAddToRecentDocs",2069},{"SHAppBarMessage",2074},{"SHChangeNotify",2080},{"SHCreateDirectoryExA",2087},
  {"SHCreateDirectoryExW",2087},{"SHCreateItemFromParsingName",2094},{"SHGetFileInfoA",2101},{"SHGetFileInfoW",2110},{"SHGetFolderLocation",2119},
  {"SHGetFolderPathA",1231},{"SHGetFolderPathW",1231},{"SHGetKnownFolderPath",1213},{"SHGetPathFromIDList",28},{"SHGetPathFromIDListA",28},
  {"SHGetPathFromIDListW",28},{"SHGetPropertyStoreForWindow",1900},{"SHGetSpecialFolderLocation",950},{"SHGetSpecialFolderPathA",266},
  {"SHGetSpecialFolderPathW",266},{"SHGetStockIconInfo",2127},{"SaveDC",24},{"ScreenToClient",28},{"ScrollConsoleScreenBufferA",2134},
  {"ScrollConsoleScreenBufferW",2134},{"SearchPathW",2142},{"SelectClipRgn",28},{"SelectObject",256},{"SelectPalette",1054},{"SendDlgItemMessageA",2151},
  {"SendDlgItemMessageW",2151},{"SendMessageA",5},{"SendMessageTimeoutA",2159},{"SendMessageTimeoutW",2159},{"SendMessageW",5},{"SetActiveWindow",296},
  {"SetBitmapBits",883},{"SetBkColor",261},{"SetBkMode",261},{"SetBrushOrgEx",155},{"SetCapture",296},{"SetCaretPos",273},{"SetClassLongA",185},
  {"SetClassLongW",185},{"SetClipboardData",1461},{"SetCommBreak",24},{"SetCommState",28},{"SetCommTimeouts",28},{"SetConsoleCP",81},
  {"SetConsoleCtrlHandler",2169},{"SetConsoleCursorInfo",28},{"SetConsoleCursorPosition",261},{"SetConsoleMode",261},{"SetConsoleOutputCP",81},
  {"SetConsoleScreenBufferSize",261},{"SetConsoleTextAttribute",261},{"SetConsoleTitleA",24},{"SetConsoleWindowInfo",883},{"SetCriticalSectionSpinCount",1553},
  {"SetCurrentDirectoryA",24},{"SetCurrentDirectoryW",24},{"SetCurrentProcessExplicitAppUserModelID",24},{"SetCursor",296},{"SetDIBits",1179},
  {"SetDIBitsToDevice",2175},{"SetDefaultDllDirectories",81},{"SetDlgItemInt",191},{"SetDlgItemTextA",883},{"SetDlgItemTextW",883},{"SetEndOfFile",24},
  {"SetEntriesInAclA",2190},{"SetEntriesInAclW",2198},{"SetEnvironmentVariableA",28},{"SetEnvironmentVariableW",28},{"SetErrorMode",81},{"SetEvent",24},
  {"SetFileAttributesA",261},{"SetFileAttributesW",261},{"SetFileInformationByHandle",979},{"SetFilePointer",979},{"SetFilePointerEx",2206},{"SetFileTime",33},
  {"SetFocus",296},{"SetForegroundWindow",24},{"SetGraphicsMode",261},{"SetHandleInformation",185},{"SetInformationJobObject",979},
  {"SetKernelObjectSecurity",883},{"SetKeyboardState",24},{"SetLastError",1024},{"SetLayout",261},{"SetMapMode",261},{"SetMapperFlags",261},{"SetMenu",28},
  {"SetMenuDefaultItem",185},{"SetMenuInfo",2213},{"SetMenuItemInfoA",1581},{"SetMenuItemInfoW",1589},{"SetNamedPipeHandleState",33},
  {"SetNamedSecurityInfoW",2219},{"SetPaletteEntries",155},{"SetPixel",191},{"SetPixelV",191},{"SetPolyFillMode",261},{"SetPriorityClass",261},
  {"SetProcessDefaultLayout",81},{"SetProcessDpiAwarenessContext",24},{"SetProcessWindowStation",24},{"SetProcessWorkingSetSize",327},
  {"SetProcessWorkingSetSizeEx",406},{"SetPropA",327},{"SetPropW",327},{"SetROP2",261},{"SetRect",198},{"SetRectEmpty",24},{"SetRectRgn",198},
  {"SetScrollInfo",979},{"SetSecurityDescriptorControl",185},{"SetSecurityDescriptorDacl",979},{"SetSecurityDescriptorGroup",464},
  {"SetSecurityDescriptorOwner",464},{"SetSecurityDescriptorSacl",979},{"SetSecurityInfo",2219},{"SetStdHandle",447},{"SetStretchBltMode",261},
  {"SetTextAlign",261},{"SetTextCharacterExtra",261},{"SetTextColor",261},{"SetThreadAffinityMask",256},{"SetThreadDescription",28},{"SetThreadDesktop",24},
  {"SetThreadDpiAwarenessContext",296},{"SetThreadIdealProcessor",261},{"SetThreadLocale",81},{"SetThreadPriority",261},{"SetThreadPriorityBoost",261},
  {"SetThreadStackGuarantee",24},{"SetThreadUILanguage",81},{"SetTimer",2229},{"SetTokenInformation",979},{"SetUnhandledExceptionFilter",2237},
  {"SetViewportOrgEx",155},{"SetWaitableTimer",2242},{"SetWaitableTimerEx",2252},{"SetWindowLongA",185},{"SetWindowLongW",185},{"SetWindowOrgEx",155},
  {"SetWindowPlacement",28},{"SetWindowPos",2264},{"SetWindowRgn",464},{"SetWindowTextA",28},{"SetWindowTextW",28},{"SetupDiDestroyDeviceInfoList",24},
  {"SetupDiEnumDeviceInfo",2274},{"SetupDiEnumDeviceInterfaces",2281},{"SetupDiGetClassDevsA",671},{"SetupDiGetClassDevsW",671},{"ShellAboutA",33},
  {"ShellAboutW",33},{"ShellExecuteA",2291},{"ShellExecuteExA",2300},{"ShellExecuteExW",2305},{"ShellExecuteW",2291},{"Shell_NotifyIconA",2310},
  {"Shell_NotifyIconGetRect",2316},{"Shell_NotifyIconW",2322},{"ShowCaret",24},{"ShowCursor",81},{"ShowWindow",261},{"SignalObjectAndWait",266},
  {"SizeofResource",28},{"Sleep",1024},{"SleepConditionVariableCS",2328},{"SleepConditionVariableSRW",2336},{"SleepEx",273},{"StrCmpIW",28},{"StrStrA",256},
  {"StrStrIA",256},{"StrStrIW",256},{"StrStrW",256},{"StretchBlt",220},{"StretchDIBits",2345},{"StringFromCLSID",452},{"StringFromGUID2",464},
  {"StringFromIID",452},{"SubtractRect",327},{"SuspendThread",24},{"SwitchDesktop",24},{"SwitchToThread",253},{"SysAllocString",296},{"SysAllocStringLen",494},
  {"SysFreeString",47},{"SysReAllocString",2361},{"SysStringByteLen",24},{"SysStringLen",24},{"SystemFunction036",261},{"SystemParametersInfoA",1239},
  {"SystemParametersInfoForDpi",2366},{"SystemParametersInfoW",1239},{"SystemTimeToFileTime",28},{"SystemTimeToTzSpecificLocalTime",327},
  {"SystemTimeToTzSpecificLocalTimeEx",327},{"TerminateJobObject",261},{"TerminateProcess",261},{"TerminateThread",261},{"TextOutA",1940},{"TextOutW",1940},
  {"TlsAlloc",253},{"TlsFree",81},{"TlsGetValue",830},{"TlsSetValue",447},{"ToAsciiEx",2374},{"ToUnicode",2383},{"ToUnicodeEx",2392},{"TrackMouseEvent",2402},
  {"TrackPopupMenu",2407},{"TrackPopupMenuEx",2417},{"TranslateAcceleratorA",2426},{"TranslateAcceleratorW",2426},{"TranslateCharsetInfo",464},
  {"TranslateMessage",2433},{"TransparentBlt",220},{"TryAcquireSRWLockExclusive",2438},{"TryAcquireSRWLockShared",2438},{"TryEnterCriticalSection",2443},
  {"TzSpecificLocalTimeToSystemTime",327},{"TzSpecificLocalTimeToSystemTimeEx",327},{"URLDownloadToFileA",2134},{"URLDownloadToFileW",2134},
  {"UnhandledExceptionFilter",0},{"UnionRect",327},{"UnlockFile",198},{"UnlockFileEx",2448},{"UnmapViewOfFile",24},{"UnrealizeObject",24},{"UnregisterClassA",28},
  {"UnregisterClassW",28},{"UnregisterWait",24},{"UnregisterWaitEx",28},{"UpdateColors",24},{"UpdateProcThreadAttribute",2457},{"UpdateWindow",24},
  {"ValidateRgn",28},{"VariantClear",2467},{"VariantInit",2472},{"VerSetConditionMask",2477},{"VerifyVersionInfoA",2483},{"VerifyVersionInfoW",2483},
  {"VirtualAlloc",2489},{"VirtualAlloc2",2496},{"VirtualAllocEx",2507},{"VirtualFree",464},{"VirtualFreeEx",406},{"VirtualLock",28},{"VirtualProtect",40},
  {"VirtualProtectEx",2134},{"VirtualQuery",2515},{"VirtualQueryEx",2522},{"VirtualUnlock",28},{"WSAAsyncSelect",266},{"WSACleanup",253},{"WSAGetLastError",253},
  {"WSAIoctl",2530},{"WSASetLastError",1024},{"WSASocketA",2544},{"WSASocketW",2544},{"WSAStartup",2553},{"WaitForInputIdle",261},{"WaitForMultipleObjects",2559},
  {"WaitForMultipleObjectsEx",1732},{"WaitForSingleObject",261},{"WaitForSingleObjectEx",185},{"WaitNamedPipeA",261},{"WaitNamedPipeW",261},{"WaitOnAddress",406},
  {"WakeAllConditionVariable",1548},{"WakeByAddressAll",47},{"WakeByAddressSingle",47},{"WakeConditionVariable",1548},{"WideCharToMultiByte",2566},
  {"WinHelpA",40},{"WinHelpW",40},{"WindowFromPoint",2577},{"WriteConsoleA",1873},{"WriteConsoleW",1873},{"WriteFile",1881},{"WritePrivateProfileStringA",33},
  {"WritePrivateProfileStringW",33},{"ZwClose",24},{"ZwDelayExecution",447},{"_TrackMouseEvent",2402},{"__WSAFDIsSet",2581},{"___lc_codepage_func",126},
  {"___mb_cur_max_func",126},{"__acrt_iob_func",2587},{"__daylight",1171},{"__doserrno",1171},{"__dstbias",1171},{"__fpe_flt_rounds",126},{"__iob_func",2591},
  {"__iscsym",2594},{"__iscsymf",2594},{"__p___argc",1171},{"__p___argv",2598},{"__p___wargc",1171},{"__p___wargv",2598},{"__p__commode",1171},
  {"__p__environ",2598},{"__p__fmode",1171},{"__p__pgmptr",2598},{"__p__wenviron",2598},{"__p__wpgmptr",2598},{"__pctype_func",1171},{"__set_app_type",146},
  {"__setusermatherr",2601},{"__stdio_common_vfprintf",2606},{"__stdio_common_vfprintf_p",2606},{"__stdio_common_vfprintf_s",2606},
  {"__stdio_common_vfscanf",2606},{"__stdio_common_vfwprintf",2606},{"__stdio_common_vfwprintf_p",2606},{"__stdio_common_vfwprintf_s",2606},
  {"__stdio_common_vfwscanf",2606},{"__stdio_common_vsnprintf_s",2615},{"__stdio_common_vsnwprintf_s",2615},{"__stdio_common_vsprintf",2626},
  {"__stdio_common_vsprintf_p",2626},{"__stdio_common_vsprintf_s",2626},{"__stdio_common_vsscanf",2626},{"__stdio_common_vswprintf",2626},
  {"__stdio_common_vswprintf_p",2626},{"__stdio_common_vswprintf_s",2626},{"__stdio_common_vswscanf",2626},{"__sys_errlist",2598},{"__sys_nerr",1171},
  {"__timezone",1171},{"__tzname",2598},{"_abs64",2636},{"_access",2640},{"_access_s",2640},{"_aligned_free",111},{"_aligned_malloc",2645},
  {"_aligned_msize",2650},{"_aligned_offset_malloc",2650},{"_aligned_realloc",2650},{"_amsg_exit",146},{"_assert",2656},{"_atoi64",2662},{"_beginthread",2666},
  {"_beginthreadex",2673},{"_c_exit",115},{"_callnewh",2683},{"_calloc_base",2645},{"_cexit",115},{"_chdir",2683},{"_chgsign",2687},{"_chmod",2640},
  {"_chsize",2691},{"_chsize_s",2696},{"_clearfp",126},{"_close",2594},{"_commit",2594},{"_configthreadlocale",2594},{"_configure_narrow_argv",2594},
  {"_configure_wide_argv",2594},{"_control87",2691},{"_controlfp",2691},{"_controlfp_s",2701},{"_copysign",2707},{"_copysignf",2712},{"_create_locale",2717},
  {"_crt_atexit",2722},{"_ctime64",2727},{"_dclass",2731},{"_difftime32",2735},{"_difftime64",2740},{"_dsign",2731},{"_dup",2594},{"_dup2",2691},
  {"_dupenv_s",2745},{"_endthread",115},{"_endthreadex",146},{"_eof",2594},{"_errno",1171},{"_execute_onexit_table",2751},{"_exit",146},{"_expand",2645},
  {"_fcloseall",126},{"_fdclass",2756},{"_fdopen",2760},{"_fdsign",2756},{"_fflush_nolock",2765},{"_fgetc_nolock",2765},{"_fgetwc_nolock",2765},
  {"_filelength",2594},{"_filelengthi64",2769},{"_fileno",2765},{"_finite",2731},{"_finitef",2756},{"_flushall",126},{"_fpreset",115},{"_fputc_nolock",2773},
  {"_fputwc_nolock",2773},{"_fread_nolock",2778},{"_free_base",111},{"_free_locale",2785},{"_fseek_nolock",2790},{"_fseeki64",2796},{"_fseeki64_nolock",2796},
  {"_fsopen",2802},{"_fstat64",2808},{"_fstat64i32",2808},{"_ftell_nolock",2765},{"_ftelli64",2813},{"_ftelli64_nolock",2813},{"_ftime64",111},
  {"_ftime64_s",2683},{"_fullpath",2650},{"_fwrite_nolock",2778},{"_get_current_locale",1171},{"_get_daylight",2683},{"_get_dstbias",2683},{"_get_errno",2683},
  {"_get_initial_narrow_environment",2598},{"_get_initial_wide_environment",2598},{"_get_invalid_parameter_handler",1171},
  {"_get_narrow_winmain_command_line",1171},{"_get_osfhandle",2817},{"_get_pgmptr",2821},{"_get_timezone",2683},{"_get_tzname",2825},
  {"_get_wide_winmain_command_line",1171},{"_get_wpgmptr",2821},{"_getc_nolock",2765},{"_getch",126},{"_getcwd",2832},{"_getdcwd",2837},{"_getdrives",126},
  {"_getmaxstdio",126},{"_getpid",126},{"_gmtime32",2727},{"_gmtime32_s",135},{"_gmtime64",2727},{"_gmtime64_s",135},{"_hypot",2707},{"_hypotf",2712},
  {"_i64toa",2843},{"_i64toa_s",2849},{"_i64tow",2843},{"_i64tow_s",2849},{"_initialize_narrow_environment",126},{"_initialize_onexit_table",2751},
  {"_initialize_wide_environment",126},{"_initterm",2856},{"_initterm_e",2861},{"_invalid_parameter_noinfo",115},{"_invalid_parameter_noinfo_noreturn",115},
  {"_isatty",2594},{"_isctype",2691},{"_isctype_l",2866},{"_isnan",2731},{"_isnanf",2756},{"_iswctype_l",2866},{"_itoa",2837},{"_itoa_s",2873},{"_itow",2837},
  {"_itow_s",2873},{"_kbhit",126},{"_localtime64",2727},{"_localtime64_s",135},{"_lock",146},{"_lock_file",2880},{"_locking",2884},{"_logb",2687},{"_lseek",2884},
  {"_lseeki64",2890},{"_ltoa",2837},{"_ltoa_s",2873},{"_ltow",2837},{"_ltow_s",2873},{"_malloc_base",2727},{"_mbclen",2727},{"_mbschr",2832},{"_mbsdec",2645},
  {"_mbsinc",2727},{"_mbslen",2727},{"_mbstowcs_s_l",2896},{"_memicmp",140},{"_mkdir",2683},{"_mktemp",2727},{"_mktemp_s",135},{"_mktime64",2662},{"_msize",2727},
  {"_msize_base",2727},{"_onexit",2906},{"_open",2701},{"_open_osfhandle",2640},{"_pipe",2701},{"_putc_nolock",2773},{"_putenv",2683},{"_putenv_s",135},
  {"_query_new_handler",1171},{"_read",2911},{"_realloc_base",2645},{"_recalloc",2650},{"_register_onexit_function",2917},
  {"_register_thread_local_exe_atexit_callback",2924},{"_rmdir",2683},{"_scalb",2929},{"_seh_filter_dll",2808},{"_seh_filter_exe",2808},
  {"_set_abort_behavior",2691},{"_set_app_type",146},{"_set_errno",2594},{"_set_fmode",2594},{"_set_invalid_parameter_handler",2934},{"_set_new_mode",2594},
  {"_setmaxstdio",2594},{"_setmode",2691},{"_snprintf",2939},{"_snwprintf",2946},{"_sopen",2953},{"_sopen_s",2960},{"_stat64",135},{"_stat64i32",135},
  {"_statusfp",126},{"_strcoll_l",2968},{"_strdate",2727},{"_strdup",2727},{"_stricmp",135},{"_stricoll",135},{"_strlwr",2727},{"_strlwr_s",135},
  {"_strnicmp",140},{"_strrev",2727},{"_strtime",2727},{"_strtod_l",2975},{"_strtoi64",2982},{"_strtoui64",2982},{"_strupr",2727},{"_strupr_s",135},
  {"_tell",2594},{"_telli64",2769},{"_time32",2683},{"_time64",2662},{"_tolower",2594},{"_toupper",2594},{"_towlower_l",2988},{"_towupper_l",2988},{"_tzset",115},
  {"_ui64toa",2843},{"_ui64toa_s",2849},{"_ui64tow",2843},{"_ui64tow_s",2849},{"_ultoa",2837},{"_ultoa_s",2873},{"_ultow",2837},{"_ungetc_nolock",2773},
  {"_ungetwc_nolock",2773},{"_unlink",2683},{"_unlock",146},{"_unlock_file",2880},{"_vscprintf",135},{"_vscwprintf",135},{"_vsnprintf",2994},{"_vsnwprintf",2994},
  {"_waccess",2640},{"_waccess_s",2640},{"_wasctime",2727},{"_wassert",2656},{"_wchdir",2683},{"_wchmod",2640},{"_wcreate_locale",2717},{"_wcsdup",2727},
  {"_wcserror",2817},{"_wcserror_s",3001},{"_wcsicmp",135},{"_wcsicmp_l",2968},{"_wcsicoll",135},{"_wcslwr",2727},{"_wcslwr_s",135},{"_wcsnicmp",140},
  {"_wcsnset",3007},{"_wcsrev",2727},{"_wcsset",2832},{"_wcstod_l",2975},{"_wcstoi64",2982},{"_wcstombs_l",3013},{"_wcstoui64",2982},{"_wcsupr",2727},
  {"_wcsupr_s",135},{"_wctime64",2727},{"_wdupenv_s",2745},{"_wfdopen",2760},{"_wfopen",3021},{"_wfopen_s",3026},{"_wfreopen",3032},{"_wfreopen_s",3038},
  {"_wfsopen",2802},{"_wfullpath",2650},{"_wgetcwd",2832},{"_wgetdcwd",2837},{"_wgetenv",2727},{"_wgetenv_s",3045},{"_wmkdir",2683},{"_wmktemp_s",135},
  {"_wopen",2701},{"_wputenv",2683},{"_wputenv_s",135},{"_wremove",2683},{"_wrename",135},{"_write",2911},{"_wrmdir",2683},{"_wsetlocale",2717},{"_wsopen",2953},
  {"_wsopen_s",2960},{"_wstat64",135},{"_wstat64i32",135},{"_wtof",3052},{"_wtoi",2683},{"_wtoi64",2662},{"_wtol",2683},{"_wtoll",2662},{"_wunlink",2683},
  {"abort",115},{"abs",2594},{"accept",1048},{"acos",2687},{"acosf",3056},{"acosh",2687},{"acoshf",3056},{"asctime",2727},{"asctime_s",140},{"asin",2687},
  {"asinf",3056},{"asinh",2687},{"asinhf",3056},{"atan",2687},{"atan2",2707},{"atan2f",2712},{"atanf",3056},{"atanh",2687},{"atanhf",3056},{"atexit",2722},
  {"atof",3052},{"atoi",2683},{"atol",2683},{"atoll",2662},{"bind",464},{"bsearch",3060},{"btowc",2594},{"calloc",2645},{"cbrt",2687},{"cbrtf",3056},
  {"ceil",2687},{"ceilf",3056},{"clearerr",2880},{"clearerr_s",2765},{"clock",126},{"closesocket",24},{"connect",464},{"copysign",2707},{"copysignf",2712},
  {"cos",2687},{"cosf",3056},{"cosh",2687},{"coshf",3056},{"div",3069},{"erf",2687},{"erfc",2687},{"erfcf",3056},{"erff",3056},{"exit",146},{"exp",2687},
  {"exp2",2687},{"exp2f",3056},{"expf",3056},{"expm1",2687},{"expm1f",3056},{"fabs",2687},{"fabsf",3056},{"fclose",2765},{"fdim",2707},{"feclearexcept",2594},
  {"fegetenv",2683},{"fegetround",126},{"feholdexcept",2683},{"feof",2765},{"ferror",2765},{"fesetenv",2683},{"fesetround",2594},{"fetestexcept",2594},
  {"fflush",2765},{"fgetc",2765},{"fgetpos",3074},{"fgets",3079},{"fgetwc",2765},{"fgetws",3079},{"floor",2687},{"floorf",3056},{"fma",3085},{"fmaf",3091},
  {"fmax",2707},{"fmaxf",2712},{"fmin",2707},{"fminf",2712},{"fmod",2707},{"fmodf",2712},{"fopen",3021},{"fopen_s",3026},{"fprintf",3097},{"fputc",2773},
  {"fputs",3103},{"fputwc",2773},{"fputws",3103},{"fread",2778},{"free",111},{"freeaddrinfo",3108},{"freopen",3032},{"freopen_s",3038},{"frexp",3113},
  {"frexpf",3118},{"fseek",2790},{"fsetpos",3074},{"ftell",2765},{"fwprintf",3123},{"fwrite",2778},{"getaddrinfo",3129},{"getc",2765},{"getchar",126},
  {"getenv",2727},{"getenv_s",3045},{"gethostbyname",296},{"gethostname",261},{"getpeername",327},{"getsockname",327},{"getsockopt",1573},{"getwc",2765},
  {"gmtime",2727},{"htonl",81},{"htons",81},{"hypot",2707},{"hypotf",2712},{"if_indextoname",1461},{"if_nametoindex",24},{"ilogb",2731},{"imaxabs",2636},
  {"inet_addr",24},{"inet_ntoa",830},{"inet_ntop",1512},{"inet_pton",488},{"ioctlsocket",883},{"isalnum",2594},{"isalpha",2594},{"isblank",2594},{"iscntrl",2594},
  {"isdigit",2594},{"isgraph",2594},{"islower",2594},{"isprint",2594},{"ispunct",2594},{"isspace",2594},{"isupper",2594},{"iswalnum",2594},{"iswalpha",2594},
  {"iswcntrl",2594},{"iswctype",2691},{"iswdigit",2594},{"iswgraph",2594},{"iswlower",2594},{"iswprint",2594},{"iswpunct",2594},{"iswspace",2594},
  {"iswupper",2594},{"iswxdigit",2594},{"isxdigit",2594},{"labs",2594},{"ldexp",2929},{"ldexpf",3137},{"ldiv",3069},{"lgamma",2687},{"lgammaf",3056},
  {"lgammal",2687},{"listen",261},{"llabs",2636},{"llrint",3142},{"llrintf",3146},{"llround",3142},{"llroundf",3146},{"localeconv",1171},{"log",2687},
  {"log10",2687},{"log10f",3056},{"log1p",2687},{"log1pf",3056},{"log2",2687},{"log2f",3056},{"logb",2687},{"logf",3056},{"lrint",2731},{"lrintf",2756},
  {"lround",2731},{"lroundf",2756},{"lstrcatA",256},{"lstrcatW",256},{"lstrcmpA",28},{"lstrcmpW",28},{"lstrcmpiA",28},{"lstrcmpiW",28},{"lstrcpyA",256},
  {"lstrcpyW",256},{"lstrcpynA",1054},{"lstrcpynW",1054},{"lstrlenA",24},{"lstrlenW",24},{"malloc",2727},{"mblen",135},{"mbrlen",2650},{"mbrtowc",3150},
  {"mbsrtowcs",3157},{"mbstowcs",2650},{"mbstowcs_s",3164},{"mbtowc",140},{"memchr",3007},{"memcmp",140},{"memcpy",2650},{"memcpy_s",2994},{"memmove",2650},
  {"memmove_s",2994},{"memset",3007},{"modf",3113},{"modff",3118},{"nearbyint",2687},{"nearbyintf",3056},{"nextafter",2707},{"nextafterf",2712},
  {"nexttoward",2707},{"ntohl",81},{"ntohs",81},{"perror",111},{"pow",2707},{"powf",2712},{"printf",3172},{"putc",2773},{"putchar",2594},{"puts",2683},
  {"putwc",2773},{"qsort",3177},{"qsort_s",3185},{"raise",2594},{"rand",126},{"rand_s",2683},{"realloc",2645},{"recv",266},{"recvfrom",3194},{"remainder",2707},
  {"remainderf",2712},{"remove",2683},{"rename",135},{"rewind",2880},{"rint",2687},{"rintf",3056},{"round",2687},{"roundf",3056},{"scalbln",2929},{"scalbn",2929},
  {"scalbnf",3137},{"select",3203},{"send",266},{"sendto",1989},{"setbuf",3214},{"setlocale",2717},{"setsockopt",1940},{"setvbuf",3219},{"shutdown",261},
  {"signal",3226},{"sin",2687},{"sinf",3056},{"sinh",2687},{"sinhf",3056},{"sndPlaySoundA",261},{"sndPlaySoundW",261},{"snprintf",2939},{"socket",706},
  {"sprintf",3232},{"sprintf_s",2939},{"sqrt",2687},{"sqrtf",3056},{"srand",146},{"sscanf",3232},{"strcat",2645},{"strcat_s",140},{"strchr",2832},{"strcmp",135},
  {"strcoll",135},{"strcpy",2645},{"strcpy_s",140},{"strcspn",2645},{"strdup",2727},{"strerror",2817},{"strerror_s",3001},{"strftime",3150},{"strlen",2727},
  {"strncat",2650},{"strncat_s",2994},{"strncmp",140},{"strncpy",2650},{"strncpy_s",2994},{"strnlen",2645},{"strpbrk",2645},{"strrchr",2832},{"strspn",2645},
  {"strstr",2645},{"strtod",3238},{"strtof",3243},{"strtoimax",2982},{"strtok",2645},{"strtok_s",3248},{"strtol",3254},{"strtold",3238},{"strtoll",2982},
  {"strtoul",3254},{"strtoull",2982},{"strtoumax",2982},{"strxfrm",2650},{"swprintf",2946},{"swprintf_s",2946},{"swscanf",3260},{"system",2683},{"tan",2687},
  {"tanf",3056},{"tanh",2687},{"tanhf",3056},{"terminate",115},{"tgamma",2687},{"tgammaf",3056},{"time",2662},{"timeBeginPeriod",81},{"timeEndPeriod",81},
  {"timeGetDevCaps",261},{"timeGetTime",253},{"tmpfile",2591},{"tmpfile_s",2821},{"tolower",2594},{"toupper",2594},{"towlower",2594},{"towupper",2594},
  {"trunc",2687},{"truncf",3056},{"ungetc",2773},{"ungetwc",2773},{"vfprintf",3266},{"vfwprintf",3266},{"vprintf",135},{"vsnprintf",2994},{"vsprintf",140},
  {"vsscanf",140},{"vswprintf",2994},{"waveOutClose",24},{"waveOutGetDevCapsA",464},{"waveOutGetDevCapsW",464},{"waveOutGetErrorTextA",1165},
  {"waveOutGetErrorTextW",1165},{"waveOutGetID",28},{"waveOutGetNumDevs",253},{"waveOutGetPosition",464},{"waveOutGetVolume",28},{"waveOutMessage",234},
  {"waveOutOpen",3272},{"waveOutPause",24},{"waveOutPrepareHeader",3281},{"waveOutReset",24},{"waveOutRestart",24},{"waveOutSetVolume",261},
  {"waveOutUnprepareHeader",3281},{"waveOutWrite",3281},{"wcrtomb",3007},{"wcscat",2645},{"wcscat_s",140},{"wcschr",2832},{"wcscmp",135},{"wcscoll",135},
  {"wcscpy",2645},{"wcscpy_s",140},{"wcscspn",2645},{"wcsdup",2727},{"wcsftime",3150},{"wcslen",2727},{"wcsncat",2650},{"wcsncat_s",2994},{"wcsncmp",140},
  {"wcsncpy",2650},{"wcsncpy_s",2994},{"wcsnlen",2645},{"wcspbrk",2645},{"wcsrchr",2832},{"wcsrtombs",3157},{"wcsspn",2645},{"wcsstr",2645},{"wcstod",3238},
  {"wcstof",3243},{"wcstok",3248},{"wcstok_s",3248},{"wcstol",3254},{"wcstold",3238},{"wcstoll",2982},{"wcstombs",2650},{"wcstombs_s",3164},{"wcstoul",3254},
  {"wcstoull",2982},{"wcsxfrm",2650},{"wctob",2594},{"wctomb",2640},{"wmemchr",3007},{"wmemcmp",140},{"wmemcpy",2650},{"wmemcpy_s",2994},{"wmemmove",2650},
  {"wmemmove_s",2994},{"wmemset",3007},{"wprintf",3288},{"wsprintfA",3232},{"wsprintfW",3260},{"wvsprintfA",327},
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
  81,    /* 13: int (unsigned long) */
  85,    /* 14: void (struct HWND__ *, unsigned int, unsigned int, unsigned long) */
  92,    /* 15: void (void *, unsigned long, unsigned long) */
  98,    /* 16: void (unsigned long, unsigned long, struct _OVERLAPPED *, unsigned long) */
  106,    /* 17: int (struct _exception *) */
  111,    /* 18: void (void *) */
  115,    /* 19: void (void) */
  118,    /* 20: void (const unsigned short *, const unsigned short *, const unsigned short *, unsigned int, unsigned int) */
  126,    /* 21: int (void) */
  129,    /* 22: void (void *, unsigned long, void *) */
  135,    /* 23: int (const void *, const void *) */
  140,    /* 24: int (void *, const void *, const void *) */
  146,    /* 25: void (int) */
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
  {0,0,0,8},{1,8,8,1},{1,12,16,1},{0,16,24,4},{1,20,32,15},{0,0,0,4},{1,4,8,1},{3,0,0,4},{1,4,8,1},{0,8,16,24},{1,32,40,1},{1,0,0,1},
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
  {80,152,288,5},    /* 49: struct _EXCEPTION_RECORD */
  {8,16,293,2},    /* 50: struct _UNICODE_STRING */
  {36,48,295,4},    /* 51: struct _AppBarData */
  {352,360,299,2},    /* 52: struct _SHFILEINFOA */
  {692,696,301,2},    /* 53: struct _SHFILEINFOW */
  {536,544,303,3},    /* 54: struct _SHSTOCKICONINFO */
  {32,48,306,4},    /* 55: struct _EXPLICIT_ACCESS_A */
  {32,48,310,4},    /* 56: struct _EXPLICIT_ACCESS_W */
  {28,40,314,5},    /* 57: struct tagMENUINFO */
  {24,32,319,4},    /* 58: struct _REASON_CONTEXT */
  {28,32,323,3},    /* 59: struct _SP_DEVINFO_DATA */
  {28,32,326,3},    /* 60: struct _SP_DEVICE_INTERFACE_DATA */
  {60,112,329,15},    /* 61: struct _SHELLEXECUTEINFOA */
  {60,112,344,15},    /* 62: struct _SHELLEXECUTEINFOW */
  {508,528,359,6},    /* 63: struct _NOTIFYICONDATAA */
  {28,40,365,3},    /* 64: struct _NOTIFYICONIDENTIFIER */
  {956,976,368,6},    /* 65: struct _NOTIFYICONDATAW */
  {16,24,374,4},    /* 66: struct tagTRACKMOUSEEVENT */
  {16,24,378,3},    /* 67: struct tagVARIANT */
  {16,16,381,1},    /* 68: struct MEM_EXTENDED_PARAMETER */
  {28,48,382,5},    /* 69: struct _MEMORY_BASIC_INFORMATION */
  {400,408,387,4},    /* 70: struct WSAData */
  {260,520,391,2},    /* 71: struct fd_set */
  {32,40,393,3},    /* 72: struct _exception */
  {8,16,396,2},    /* 73: struct localeinfo_struct */
  {12,24,398,3},    /* 74: struct _onexit_table_t */
  {32,48,401,5},    /* 75: struct addrinfo */
  {16,32,406,4},    /* 76: struct hostent */
  {80,152,410,19},    /* 77: struct lconv */
  {32,48,429,6},    /* 78: struct wavehdr_tag */
  {48,80,435,8},    /* 79: struct tagCREATESTRUCTW */
  {28,40,443,3},    /* 80: struct tagWINDOWPOS */
  {52,56,446,2},    /* 81: struct tagNCCALCSIZE_PARAMS */
  {48,64,448,5},    /* 82: struct tagDRAWITEMSTRUCT */
  {24,32,453,2},    /* 83: struct tagMEASUREITEMSTRUCT */
  {20,32,455,3},    /* 84: struct tagDELETEITEMSTRUCT */
  {32,56,458,7},    /* 85: struct tagCOMPAREITEMSTRUCT */
  {12,24,465,3},    /* 86: struct tagCOPYDATASTRUCT */
  {12,24,468,3},    /* 87: struct tagNMHDR */
  {36,56,471,5},    /* 88: struct tagMDICREATESTRUCTW */
};
enum {WS_RTL_SRWLOCK=0,WS_EXCEPTION_POINTERS=1,WS_tagPAINTSTRUCT=2,WS_TRUSTEE_W=3,WS_TRUSTEE_A=4,WS_OVERLAPPED=5,WS_tagCHOOSECOLORA=6,WS_tagCHOOSEFONTA=7,WS_COSERVERINFO=8,WS_tagMULTI_QI=9,WS_tagSOLE_AUTHENTICATION_SERVICE=10,WS_tagBITMAP=11,WS_tagLOGBRUSH=12,WS_SECURITY_ATTRIBUTES=13,WS_ICONINFO=14,WS_STARTUPINFOA=15,WS_PROCESS_INFORMATION=16,WS_STARTUPINFOW=17,WS_SID_AND_ATTRIBUTES=18,WS_RTL_CRITICAL_SECTION=19,WS_tagMSG=20,WS_FLASHWINFO=21,WS_addrinfoW=22,WS_IP_ADAPTER_ADDRESSES_LH=23,WS_tagGCP_RESULTSW=24,WS_tagWNDCLASSA=25,WS_tagWNDCLASSEXA=26,WS_tagWNDCLASSEXW=27,WS_tagWNDCLASSW=28,WS_SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX=29,WS_tagMENUITEMINFOA=30,WS_tagMENUITEMINFOW=31,WS_SYSTEM_INFO=32,WS_tagOFNA=33,WS_tagOFNW=34,WS_OUTLINETEXTMETRICA=35,WS_OVERLAPPED_ENTRY=36,WS_MEMORYSTATUS=37,WS_ip_option_information=38,WS_RTL_RUN_ONCE=39,WS_RTL_CONDITION_VARIABLE=40,WS_SINGLE_LIST_ENTRY=41,WS_PROCESS_MEMORY_COUNTERS=42,WS_tagHELPINFO=43,WS_tagMSGBOXPARAMSW=44,WS_KEY_VALUE_ENTRY=45,WS_IO_STATUS_BLOCK=46,WS_WIN32_MEMORY_RANGE_ENTRY=47,WS_tagPROCESSENTRY32=48,WS_EXCEPTION_RECORD=49,WS_UNICODE_STRING=50,WS_AppBarData=51,WS_SHFILEINFOA=52,WS_SHFILEINFOW=53,WS_SHSTOCKICONINFO=54,WS_EXPLICIT_ACCESS_A=55,WS_EXPLICIT_ACCESS_W=56,WS_tagMENUINFO=57,WS_REASON_CONTEXT=58,WS_SP_DEVINFO_DATA=59,WS_SP_DEVICE_INTERFACE_DATA=60,WS_SHELLEXECUTEINFOA=61,WS_SHELLEXECUTEINFOW=62,WS_NOTIFYICONDATAA=63,WS_NOTIFYICONIDENTIFIER=64,WS_NOTIFYICONDATAW=65,WS_tagTRACKMOUSEEVENT=66,WS_tagVARIANT=67,WS_MEM_EXTENDED_PARAMETER=68,WS_MEMORY_BASIC_INFORMATION=69,WS_WSAData=70,WS_fd_set=71,WS_exception=72,WS_localeinfo_struct=73,WS_onexit_table_t=74,WS_addrinfo=75,WS_hostent=76,WS_lconv=77,WS_wavehdr_tag=78,WS_tagCREATESTRUCTW=79,WS_tagWINDOWPOS=80,WS_tagNCCALCSIZE_PARAMS=81,WS_tagDRAWITEMSTRUCT=82,WS_tagMEASUREITEMSTRUCT=83,WS_tagDELETEITEMSTRUCT=84,WS_tagCOMPAREITEMSTRUCT=85,WS_tagCOPYDATASTRUCT=86,WS_tagNMHDR=87,WS_tagMDICREATESTRUCTW=88};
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
   "IsSystemResumeAutomatic IsThemeActive IsTimeZoneRedirectionEnabled IsUserAdmin IsUserAnAdmin IsWow64Message LoadAppInitDlls LoadLocalFonts LoadRemoteFonts "
   "LoadUrlCacheContent LockWorkStation LpkGetEditControl LpkPresent LsaConfigureAutoLogonCredentials MITGetCursorUpdateHandle MLFreeLibrary ModerncoreGdiInit MyFree "
   "NetpDbgPrint NetpLocalTimeZoneOffset NetpReleasePrivilege NetpUpgradePreNT5JoinInfo NlsGetCacheUpdateCount OACleanup OaBuildVersion OaEnablePerUserTLibRegistration "
   "OleBuildVersion OleFlushClipboard OpenProfileUserMapping OpenState PerfClose PowerApplyPowerRequestOverride PowerCleanupOverrides PowerCustomizePlatformPowerSettings "
   "PowerDeterminePlatformRole PowerInternalRestoreDefaultPowerSchemes PowerReapplyActiveScheme PowerReplaceDefaultPowerSchemes PowerRestoreDefaultPowerSchemes "
   "ProcessIdleTasks QueryBSDRWindow QueryFontAssocStatus RegDisablePredefinedCache RegDisablePredefinedCacheEx RegisterDManipHook ReleaseDwmHitTestWaiters "
   "ResetUrlmonLanguageData RsopLoggingEnabled SHFlushSFCache SHGetCurColorRes SHLoadNonloadedIconOverlayIdentifiers SHReleaseThreadRef SHUpdateRecycleBinIcon "
   "ScriptApplyDigitSubstitution ScriptBreak ScriptCPtoX ScriptGetCMap ScriptGetFontProperties ScriptGetLogicalWidths ScriptGetProperties ScriptItemize ScriptShape "
   "ScriptTextOut ScriptXtoCP SeciFreeCallContext SetFileApisToANSI SetFileApisToOEM SetLastConsoleEventActive SetProcessDPIAware SetupCancelTemporarySourceList SetupCloseLog "
   "SetupDiApplyPowerScheme SetupGetNonInteractiveMode SetupGetThreadLogToken SetupOpenFileQueue SetupOpenMasterInf SetupWriteTextLog SetupWriteTextLogError "
   "SfmDxReportPendingBindingsToDwm SheGetCurDrive ShellMessageBoxA ShellMessageBoxW SignalRedirectionStartComplete SoundSentry SpoolerInit Sysprep_Generalize_Power "
   "TermsrvAppInstallMode UnregisterApplicationRecoveryCallback UnregisterApplicationRestart UnregisterConsoleIME UnregisterMessagePumpHook UnregisterSessionPort "
   "UnregisterUserApiHook UnregisterWebPlatformPermanentSecurityManager UpdateDCOMSettings UrlCacheReloadSettings UrlCacheServer UrlZonesDetach UrlmonCleanupCurrentThread "
   "VRipOutput VTagOutput WEP WSACancelBlockingCall WSACreateEvent WSAIsBlocking WSAUnhookBlockingHook WTSGetActiveConsoleSessionId WahDisableNonIFSHandleSupport "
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
   "I_CryptUninstallOssGlobal I_CryptUnregisterSmartCardStore I_NetDfsIsThisADomainName ImageList_Destroy ImageList_DestroyShared ImageList_DragLeave ImageList_DragShowNolock "
   "ImageList_DrawIndirect ImageList_Duplicate ImageList_GetBkColor ImageList_GetFlags ImageList_GetImageCount ImageList_Read ImmActivateLayout ImmCreateIMCC "
   "ImmDestroyContext ImmDestroyIMCC ImmDestroySoftKeyboard ImmDisableIME ImmDisableIme ImmDisableTextFrameService ImmFreeLayout ImmGenerateMessage ImmGetAppCompatFlags "
   "ImmGetDefaultIMEWnd ImmGetIMCCLockCount ImmGetIMCCSize ImmGetIMCLockCount ImmGetOpenStatus ImmGetVirtualKey ImmIMPQueryIMEA ImmIMPQueryIMEW ImmIsIME ImmLoadIME "
   "ImmLockClientImc ImmLockIMC ImmLockIMCC ImmLockImeDpi ImmPutImeMenuItemsIntoMappedFile ImmUnlockClientImc ImmUnlockIMC ImmUnlockIMCC ImmUnlockImeDpi "
   "ImmWINNLSGetEnableStatus ImmWINNLSGetIMEHotkey ImpersonateAnonymousToken ImpersonateLoggedOnUser ImpersonateNamedPipeClient ImpersonateSecurityContext ImportCookieFileA "
   "ImportCookieFileW InSendMessageEx InitAtomTable InitMUILanguage InitializeCompartmentEntry InitializeFlatSB InitializeIpForwardEntry InitializeIpInterfaceEntry "
   "InitializeLpkHooks InitializeProcessForWsWatch InitializeUnicastIpAddressEntry InitializeWin32EntryTable InstallApplication InstallELAMCertificateInfo "
   "InternalCreateIpForwardEntry InternalCreateIpNetEntry InternalDeleteIpForwardEntry InternalDeleteIpNetEntry InternalDeleteObject InternalIcmpCreateFileEx "
   "InternalSetIfEntry InternalSetIpForwardEntry InternalSetIpNetEntry InternalSetIpStats InternalSetTcpEntry InternalSetTeredoPort InternetAttemptConnect "
   "InternetAutodialHangup InternetFreeProxyInfoList InternetInitializeAutoProxyDll InternetUnlockRequestFile IpReleaseAddress IpRenewAddress IsAdminOverrideActive "
   "IsAsyncMoniker IsBadCodePtr IsCharAlphaNumericA IsCharAlphaNumericW IsCharAlphaW IsCharLowerA IsCharLowerW IsCharSpaceA IsCharSpaceW IsCharUpperA IsCharUpperW "
   "IsClipboardFormatAvailable IsDBCSLeadByte IsDWORDProperty IsEnclaveTypeSupported IsGUIThread IsHungAppWindow IsImmersiveProcess IsInDesktopWindowBand IsLFNDrive "
   "IsLFNDriveA IsLFNDriveW IsLoggingEnabledA IsLoggingEnabledW IsNativeVhdBoot IsNetDrive IsOS IsServerSideWindow IsStringProperty IsThemeDialogTextureEnabled "
   "IsThreadMessageQueueAttached IsThreadTSFEventAware IsThreadpoolTimerSet IsTokenRestricted IsTokenUntrusted IsTopLevelWindow IsUserCetAvailableInEnvironment IsValidIid "
   "IsValidInterface IsValidLocaleName IsWinEventHookInstalled IsWindowArranged IsWindowInDestroy IsWindowRedirectedForPrint IsWindowUnicode K32EmptyWorkingSet "
   "K32InitializeProcessForWsWatch LeaveCriticalPolicySection LoadCursorFromFileA LoadCursorFromFileW LocalCompact LocalFlags LocalHandle LocalLock LocalSize LocalUnlock "
   "LockServiceDatabase LockSetForegroundWindow LockWindowStation LockWindowUpdate LpkInitialize LsaClearAuditLog LsaClose LsaConnectUntrusted LsaDelete "
   "LsaDeregisterLogonProcess LsaDisableUserArso LsaEnableUserArso LsaFreeReturnBuffer LsaGetDeviceRegistrationInfo LsaIsUserArsoAllowed LsaNtStatusToWinError "
   "LsaProfileDeleted LsaValidateProcUniqueLuid MB_GetString MD4Final MD4Init MD5Final MD5Init MITSetLastInputRecipient MITSynthesizeTouchInput MakeDragList "
   "MakeThreadTSFEventAware MessageBoxIndirectA ModerncoreDeleteDC MyMalloc NeedCurrentDirectoryForExePathA NeedCurrentDirectoryForExePathW NetApiBufferFree "
   "NetRegisterDomainNameChangeNotification NetRplClose NetUnregisterDomainNameChangeNotification NetValidatePasswordPolicyFree Netbios NetpAllocStrFromWStr "
   "NetpAllocWStrFromStr NetpAllocWStrFromWStr NetpApiStatusToNtStatus NetpCleanFtinfoContext NetpCloseConfigData NetpCopyFtinfoContext NetpDeleteSecurityObject "
   "NetpEventlogClose NetpGetComputerName NetpGetDomainName NetpInitFtinfoContext NetpIsUncComputerNameValid NetpNetBiosReset NetpNetBiosStatusToApiStatus "
   "NetpNtStatusToApiStatus NetpParmsUserPropertyFree NetpStoreIntialDcRecord NetpTStrArrayEntryCount NotifyBootConfigStatus OOBEComplete OemKeyScan "
   "OleCreatePropertyFrameIndirect OleCreatePropertyFrameIndirectExt OleDestroyMenuDescriptor OleGetClipboard OleIsCurrentClipboard OleIsRunning OleQueryCreateFromData "
   "OleQueryLinkFromData OleRun OleSetClipboard OpenIcon OpenLsaPerformanceData OpenTraceA OpenTraceW OperationEnd OperationStart PATHOBJ_vEnumStart PFXIsPFXBlob "
   "PageSetupDlgA PageSetupDlgW PaintDesktop PathAddBackslashA PathFindNextComponentA PathFindNextComponentW PathGetArgsA PathGetArgsW PathGetCharTypeA PathGetCharTypeW "
   "PathGetDriveNumberA PathGetDriveNumberW PathGetShortPath PathIsDirectoryEmptyA PathIsDirectoryEmptyW PathIsExe PathIsFileSpecA PathIsFileSpecW PathIsLFNFileSpecA "
   "PathIsLFNFileSpecW PathIsNetworkPathA PathIsNetworkPathW PathIsRootA PathIsRootW PathIsUNCA PathIsUNCServerA PathIsUNCServerShareA PathIsUNCServerShareW PathIsUNCServerW "
   "PathIsUNCW PathIsURLA PathIsURLW PathMakePrettyA PathMakePrettyW PathMakeSystemFolderA PathMakeSystemFolderW PathParseIconLocationA PathParseIconLocationW PathQualify "
   "PathQuoteSpacesA PathQuoteSpacesW PathRemoveArgsA PathRemoveArgsW PathRemoveBackslashA PathRemoveBackslashW PathRemoveBlanksA PathRemoveBlanksW PathRemoveExtensionA "
   "PathSkipRootA PathSkipRootW PathStripToRootA PathStripToRootW PathToRegion PathUndecorateA PathUndecorateW PathUnmakeSystemFolderA PathUnmakeSystemFolderW "
   "PathUnquoteSpacesA PathUnquoteSpacesW PerfCloseQueryHandle PerfOpen PerfRegCloseKey PerfStopProvider PnpRepairWindowsProtectedDriver "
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
   "RestrictHTTP2 RevertSecurityContext RevokeDragDrop RtlCaptureContext SHAlloc SHBrowseForFolder SHBrowseForFolderA SHBrowseForFolderW SHChangeNotification_Unlock "
   "SHChangeNotifyDeregister SHChangeNotifyRegisterThread SHCreateProcessAsUserW SHCreateQueryCancelAutoPlayMoniker SHCreateShellPalette SHDestroyPropSheetExtArray "
   "SHFileOperation SHFileOperationA SHFileOperationW SHFree SHFreeDataBlockList SHFreeNameMappings SHGetDesktopFolder SHGetInstanceExplorer SHGetMalloc SHGetThreadRef "
   "SHHandleUpdateImage SHIsLowMemoryMachine SHLoadInProc SHPinDllOfCLSID SHQueryUserNotificationState SHRegCloseUSKey SHRegDuplicateHKey SHRegisterClassW "
   "SHRemoveDefaultDialogFont SHRemoveLocalizedName SHResolveLibrary SHRestricted SHSetInstanceExplorer SHSetThreadRef SHSimpleIDListFromPath SHStripMneumonicA "
   "SHStripMneumonicW SHUnlockShared STROBJ_dwGetCodePage STROBJ_vEnumStart SafeArrayAllocData SafeArrayDestroy SafeArrayDestroyData SafeArrayDestroyDescriptor "
   "SafeArrayGetDim SafeArrayGetElemsize SafeArrayLock SafeArrayUnaccessData SafeArrayUnlock SaferCloseLevel ScriptFreeCache ScriptStringFree ScriptStringValidate "
   "ScriptString_pLogAttr ScriptString_pSize ScriptString_pcOutChars SecpFreeMemory SetCaretBlinkTime SetClientTimeZoneInformation SetClipboardViewer "
   "SetComPlusPackageInstallStatus SetComputerNameA SetComputerNameW SetConsoleActiveScreenBuffer SetConsoleCommandHistoryMode SetConsoleHistoryInfo SetConsoleIcon "
   "SetConsoleInputExeNameA SetConsoleInputExeNameW SetConsoleMenuClose SetConsoleOS2OemFormat SetConsoleTitleW SetCurrentThreadCompartmentId SetCurrentThreadCompartmentScope "
   "SetDebugErrorLevel SetDefaultPrinterA SetDefaultPrinterW SetDeskWallpaper SetDesktopColorTransform SetDisplayAutoRotationPreferences SetDllDirectoryA SetDllDirectoryW "
   "SetDnsSettings SetDoubleClickTime SetDynamicTimeZoneInformation SetEnvironmentStringsA SetEnvironmentStringsW SetFontEnumeration SetHandleCount SetIfEntry "
   "SetImmersiveBackgroundWindow SetIpForwardEntry SetIpForwardEntry2 SetIpInterfaceEntry SetIpNetEntry SetIpNetEntry2 SetIpStatistics SetIpTTL SetLocalTime "
   "SetLogonNotifyWindow SetMagnificationDesktopColorEffect SetMagnificationDesktopMagnifierOffsetsDWMUpdated SetMagnificationDesktopSamplingMode SetMessageExtraInfo "
   "SetMessageQueue SetMetaRgn SetProcessDEPPolicy SetProcessDpiAwarenessInternal SetProcessRestrictionExemption SetProcessUserModeExceptionPolicy SetProgmanWindow "
   "SetSearchPathMode SetShellChangeNotifyWindow SetShellWindow SetSystemTime SetTaskmanWindow SetTcpEntry SetTermsrvAppInstallMode SetThemeAppProperties "
   "SetThreadDpiHostingBehavior SetThreadExecutionState SetTimeZoneInformation SetUnicastIpAddressEntry SetUserFileEncryptionKey SetUserGeoID SetUserGeoName "
   "SetVarConversionLocaleSetting SetupCloseFileQueue SetupCloseInfFile SetupDestroyDiskSpaceList SetupDiCancelDriverInfoSearch SetupDiDestroyClassImageList "
   "SetupDiGetClassImageList SetupGetFieldCount SetupInitDefaultQueueCallback SetupOpenLog SetupQueueCopyIndirectA SetupQueueCopyIndirectW SetupSetNonInteractiveMode "
   "SetupSetPlatformPathOverrideA SetupSetPlatformPathOverrideW SetupTermDefaultQueueCallback SetupTerminateFileLog SheChangeDirA SheChangeDirExA SheChangeDirExW "
   "SheChangeDirW SheGetPathOffsetW SheRemoveQuotesA SheRemoveQuotesW SheSetCurDrive ShellExecuteEx ShouldDisplayPunycodeForUri ShouldShowIntranetWarningSecband "
   "ShowClientAuthCerts ShowStartGlass ShowSystemCursor ShutdownBlockReasonDestroy SignalFileOpen SizeBoxHwnd SkipPointerFrameMessages SoftModalMessageBox SortCloseHandle "
   "SplDriverUnloadComplete SspiDecryptAuthIdentity SspiEncryptAuthIdentity SspiFreeAuthIdentity SspiIsAuthIdentityEncrypted SspiLocalFree SspiValidateAuthIdentity "
   "SspiZeroAuthIdentity StartFormPage StartPage StartPagePrinter StartServiceCtrlDispatcherA StartServiceCtrlDispatcherW StartThreadpoolIo StgIsStorageFile "
   "StgIsStorageILockBytes StrDupA StrDupW StrToIntA StrToIntW StrokeAndFillPath StrokePath SubmitThreadpoolWork SvchostPushServiceGlobals SwapBuffers SwapMouseButton "
   "SwitchToFiber SystemFunction035 TermsrvDeleteKey TermsrvSyncUserIniFileExt TlsGetValue2 TrimVirtualBuffer UTUnRegister UnRegisterForPrintAsyncNotifications UnhookWinEvent "
   "UnhookWindowsHookEx UninitializeFlatSB UnloadKeyboardLayout UnloadNetworkFonts UnlockServiceDatabase UnlockWindowStation UnregisterBadMemoryNotification "
   "UnregisterDeviceNotification UnregisterGPNotification UnregisterPowerSettingNotification UnregisterSuspendResumeNotification UnregisterTouchWindow "
   "UnregisterWaitUntilOOBECompleted UpdateCalendarDayOfWeek UpdatePerUserSystemParameters UpdateUrlCacheContentPath UrlCacheCloseEntryHandle UrlCacheFreeEntryInfo "
   "UrlGetLocationA UrlGetLocationW UrlIsNoHistoryA UrlIsNoHistoryW UrlIsOpaqueA UrlIsOpaqueW User32InitializeImmEntryTable UserBSTR_free_inst UserBSTR_free_local "
   "UserEXCEPINFO_free_inst UserEXCEPINFO_free_local UserHWND_free_inst UserHWND_free_local UserMSG_free_inst UserMSG_free_local UserRealizePalette UserVARIANT_free_inst "
   "UserVARIANT_free_local VDMOperationStarted VerifyCatalogFile VerifyConsoleIoHandle VkKeyScanA VkKeyScanW WINNLSGetEnableStatus WINNLSGetIMEHotkey WNetClearConnections "
   "WNetCloseEnum WNetConnectionDialog1A WNetConnectionDialog1W WNetDisconnectDialog1A WNetDisconnectDialog1W WNetFMXGetPermCaps WNetGetFormatNameProc WNetGetSearchDialog "
   "WNetSupportGlobalEnum WOWAppExit WSACancelAsyncRequest WSACloseEvent WSAInstallServiceClassA WSAInstallServiceClassW WSALookupServiceEnd WSARemoveServiceClass "
   "WSAResetEvent WSASetBlockingHook WSASetEvent WSAUnadvertiseProvider WSApSetPostRoutine WSCUnInstallNameSpace WTSCloseServer WTSFreeMemory WTSOpenServerA WTSOpenServerW "
   "WTSStopRemoteControlSession WTSUnRegisterSessionNotification WTSVirtualChannelClose WTSVirtualChannelPurgeInput WTSVirtualChannelPurgeOutput WahCloseApcHelper "
   "WahCloseHandleHelper WahCloseNotificationHandleHelper WahCreateHandleContextTable WahDestroyHandleContextTable WahNotifyAllProcesses WahOpenApcHelper WahOpenHandleHelper "
   "WahOpenNotificationHandleHelper WdtpInterfacePointer_UserFree WerRegisterAppLocalDump WerSetFlags WerSetFlagsWorker WerUnregisterAdditionalProcess "
   "WerUnregisterCustomMetadata WerUnregisterExcludedMemoryBlock WerUnregisterFile WerUnregisterFileWorker WerUnregisterMemoryBlock WerUnregisterMemoryBlockWorker "
   "WerpInitiateRemoteRecovery WerpNotifyUseStringResource WidenPath Win32DeleteFile WinHttpCloseHandle WinHttpConnectionFreeNameList WinHttpConnectionFreeProxyInfo "
   "WinHttpConnectionFreeProxyList WinHttpConnectionGetNameList WinHttpFreeProxyResult WinHttpFreeProxyResultEx WinHttpFreeProxySettings WinHttpGetDefaultProxyConfiguration "
   "WinHttpGetIEProxyConfigForCurrentUser WinHttpSetDefaultProxyConfiguration WinHttpSetProxySettingsPerUser WindowFromDC WmiCloseBlock WmiFreeBuffer "
   "Wow64DisableWow64FsRedirection Wow64EnableWow64FsRedirection Wow64RevertWow64FsRedirection Wow64SuspendThread WriteCabinetState WriteGlobalPwrPolicy WriteHitLogging "
   "WspiapiFreeAddrInfo WspiapiLegacyFreeAddrInfo WspiapiLoad WspiapiStrdup ZombifyActCtx ZombifyActCtxWorker ZonesReInit getprotobyname getprotobynumber joyConfigChanged "
   "joyReleaseCapture lstrlen mciDriverYield mciExecute mciFreeCommandResource mciGetCreatorTask mciGetDeviceIDA mciGetDeviceIDW mciGetDriverData midiInClose midiInReset "
   "midiInStart midiInStop midiOutClose midiOutReset midiStreamClose midiStreamPause midiStreamRestart midiStreamStop mixerClose mmTaskBlock mmTaskSignal "
   "pSetupCenterWindowRelativeToParent pSetupDoesUserHavePrivilege pSetupDuplicateString pSetupFree pSetupGetCurrentDriverSigningPolicy pSetupGetFileTitle pSetupGetQueueFlags "
   "pSetupGetRealSystemTime pSetupIsBiDiLocalizedSystemEx pSetupIsGuidNull pSetupMakeSurePathExists pSetupMalloc pSetupOutOfMemory pSetupSetGlobalFlags "
   "pSetupStringTableDestroy pSetupStringTableDuplicate pSetupVerifyCatalogFile pSetupVerifyQueuedCatalogs pldcGet timeKillEvent waveInClose waveInReset waveInStart "
   "waveInStop waveOutBreakLoop winmmSetDebugLevel "},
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
   "GetInterfaceHardwareTimestampCapabilities GetInterfaceInfo GetIoRingInfo GetIpNetTable2 GetIpPathTable GetIpStatisticsEx GetLogicalDriveStringsW "
   "GetLogicalProcessorInformation GetMachineTypeAttributes GetManagedApplicationCategories GetMenuInfo GetMenuPosFromID GetMetaRgn GetMiterLimit GetMulticastIpAddressTable "
   "GetNamedPipeClientSessionId GetNamedPipeServerSessionId GetNearestColor GetNearestPaletteIndex GetNetworkConnectivityHintForInterface GetNetworkParams "
   "GetNextFgPolicyRefreshInfo GetNumaAvailableMemoryNode GetNumaAvailableMemoryNodeEx GetNumaNodeNumberFromHandle GetNumaNodeProcessorMask GetNumaNodeProcessorMaskEx "
   "GetNumaProcessorNode GetNumaProcessorNodeEx GetNumaProximityNode GetNumaProximityNodeEx GetNumberOfEventLogRecords GetNumberOfPhysicalMonitors GetOPMRandomNumber "
   "GetOldestEventLogRecord GetOleaccVersionInfo GetPerformanceInfo GetPointerCursorId GetPointerDevice GetPointerDeviceInputSpace GetPointerDeviceOrientation "
   "GetPointerDevices GetPointerInfo GetPointerPenInfo GetPointerTouchInfo GetPointerType GetPortFromUrlScheme GetPreviousFgPolicyRefreshInfo GetPriorityClipboardFormat "
   "GetProcessDpiAwarenessInternal GetProcessHandleCount GetProcessHeaps GetProcessIoCounters GetProcessPriorityBoost GetProcessShutdownParameters "
   "GetProcessUIContextInformation GetProfilesDirectoryA GetProfilesDirectoryW GetPropertyFromName GetPwrDiskSpindownRange GetRasterizerCaps GetRecordInfoFromTypeInfo "
   "GetRelAbs GetRunningObjectTable GetScrollPos GetSecurityDescriptorRMControl GetSiteNameFromSid GetSoftwareUpdateInfo GetSuggestedOPMProtectedOutputArraySize "
   "GetSystemDefaultLocaleName GetSystemRegistryQuota GetSystemWindowsDirectoryA GetSystemWindowsDirectoryW GetSystemWow64DirectoryA GetSystemWow64DirectoryW "
   "GetTcpStatisticsEx GetTcpStatisticsEx2 GetTempPath2A GetTempPath2W GetThemeSysBool GetThemeSysColor GetThemeSysColorBrush GetThemeSysSize GetThreadContext "
   "GetThreadGroupAffinity GetThreadIdealProcessorEx GetThreadPriorityBoost GetTitleBarInfo GetTraceEnableFlags GetTraceEnableLevel GetUdpStatisticsEx GetUdpStatisticsEx2 "
   "GetUniDirectionalAdapterInfo GetUrlCacheHeaderData GetUserDefaultGeoName GetVDMCurrentDirectories GetViewportExtEx GetWindowBand GetWindowCompositionAttribute "
   "GetWindowCompositionInfo GetWindowDisplayAffinity GetWindowExtEx GetWindowInfo GetWindowMinimizeRect GetWindowProcessHandle GetWindowRgn GetWindowRgnBox GetWindowWord "
   "GetWorldTransform GetXStateFeaturesMask GetZoneFromAlternateDataStreamEx GlobalAddAtomExA GlobalAddAtomExW GopherGetLocatorTypeA GopherGetLocatorTypeW HACCEL_UserFree "
   "HBITMAP_UserFree HBRUSH_UserFree HDC_UserFree HENHMETAFILE_UserFree HGLOBAL_UserFree HICON_UserFree HMENU_UserFree HMETAFILEPICT_UserFree HMETAFILE_UserFree "
   "HMONITOR_UserFree HPALETTE_UserFree HRGN_UserFree HWND_UserFree HandleDelegatedInput Heap32ListFirst Heap32ListNext HeapCompact HeapWalk HlinkNavigateMoniker "
   "HlinkNavigateString HttpDuplicateDependencyHandle HttpIsHostHstsEnabled HttpWebSocketCompleteUpgrade IEDllLoader ILCombine ILFindChild ILIsEqual ILLoadFromStreamEx "
   "ILSaveToStream IMPGetIMEA IMPGetIMEW IMPSetIMEA IMPSetIMEW IStream_ReadPidl IStream_ReadStr IStream_Size IStream_WritePidl IStream_WriteStr IUnknown_EnableModeless "
   "IUnknown_GetWindow IUnknown_Set IUnknown_SetOwner IUnknown_SetSite IUnknown_TranslateAcceleratorIO I_BrowserDebugTrace I_BrowserQueryStatistics "
   "I_CertChainEngineIsDisallowedCertificate I_CertSyncStore I_CryptCreateLruCache I_CryptEnableLruOfEntries I_CryptFindLruEntry I_CryptFreeTls I_CryptInsertLruEntry "
   "I_CryptReadTrustedPublisherDWORDValueFromRegistry I_CryptSetTls I_CryptTouchLruEntry I_NetDfsGetVersion I_NetDfsManagerReportSiteInfo Icmp6ParseReplies IcmpParseReplies "
   "ImageList_AddIcon ImageList_DragMove ImageList_GetDragImage ImageList_Remove ImageList_SetBkColor ImageList_SetFlags ImageList_SetImageCount ImageList_Write "
   "ImmAssociateContext ImmGetCandidateListCountA ImmGetCandidateListCountW ImmGetCompositionFontA ImmGetCompositionFontW ImmGetCompositionWindow ImmGetProperty "
   "ImmGetStatusWindowPos ImmIMPGetIMEA ImmIMPGetIMEW ImmIMPSetIMEA ImmIMPSetIMEW ImmInstallIMEA ImmInstallIMEW ImmLoadLayout ImmReSizeIMCC ImmRegisterClient "
   "ImmSendIMEMessageExA ImmSendIMEMessageExW ImmSetActiveContextConsoleIME ImmSetCandidateWindow ImmSetCompositionFontW ImmSetOpenStatus ImmSetStatusWindowPos "
   "ImmShowSoftKeyboard ImmSimulateHotKey ImmWINNLSEnableIME ImpersonateDdeClientWindow IncrementUrlCacheHeaderData InheritWindowMonitor InitializeGenericHidInjection "
   "InitializeTouchInjection InjectKeyboardInput InjectMouseInput InjectTouchInput InternalCleanupPersistentStore InternalCreateAnycastIpAddressEntry "
   "InternalCreateIpForwardEntry2 InternalCreateIpNetEntry2 InternalCreateOrRefIpForwardEntry2 InternalCreateUnicastIpAddressEntry InternalDeleteAnycastIpAddressEntry "
   "InternalDeleteDC InternalDeleteIpForwardEntry2 InternalDeleteIpNetEntry2 InternalDeleteUnicastIpAddressEntry InternalFindInterfaceByAddress "
   "InternalGetAnycastIpAddressEntry InternalGetIfEntry2 InternalGetIfTable2 InternalGetIpForwardEntry2 InternalGetIpInterfaceEntry InternalGetIpNetEntry2 "
   "InternalGetMulticastIpAddressEntry InternalGetTunnelPhysicalAdapter InternalGetUnicastIpAddressEntry InternalGetWindowIcon InternalSetIpForwardEntry2 "
   "InternalSetIpInterfaceEntry InternalSetIpNetEntry2 InternalSetUnicastIpAddressEntry InternetAutodial InternetAutodialCallback InternetFindNextFileA InternetFindNextFileW "
   "InternetFreeCookies InternetGetPerSiteCookieDecisionA InternetGetPerSiteCookieDecisionW InternetHangUp InternetLockRequestFile InternetQueryFortezzaStatus "
   "InternetSetPerSiteCookieDecisionA InternetSetPerSiteCookieDecisionW InternetSetStatusCallback InternetSetStatusCallbackA InternetSetStatusCallbackW "
   "InternetShowSecurityInfoByURL InternetShowSecurityInfoByURLA InternetShowSecurityInfoByURLW InvalidateConsoleDIBits InvertRgn IsBadHugeReadPtr IsBadHugeWritePtr "
   "IsBadStringPtrA IsBadStringPtrW IsChild IsDialogMessage IsDomainLegalCookieDomainA IsDomainLegalCookieDomainW IsEqualGUID IsIoRingOpSupported IsProcessCritical "
   "IsTouchWindow IsValidCalDateTime IsValidDevmodeA IsValidDevmodeW IsValidEnhMetaRecord IsValidLanguageGroup IsValidPtrIn IsValidPtrOut IsWellKnownSid "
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
   "PowerSettingAccessCheck PowerUpdateLimitsMitigation PrinterProperties PrivateSetDbgTag PrivateSetRipFlags Process32FirstW Process32NextW ProcessIdToSessionId "
   "ProgIDFromCLSID PropStgNameToFmtId PropVariantCopy PssFreeSnapshot PssWalkMarkerCreate PssWalkMarkerGetPosition PssWalkMarkerSeek PssWalkMarkerSetPosition "
   "PssWalkMarkerTell PurgeComm QueryIdleProcessorCycleTime QueryMemoryResourceNotification QueryProcessAffinityUpdateMode QueryProcessCycleTime QueryProtectedPolicy "
   "QueryRecoveryAgentsOnEncryptedFile QuerySecurityAccessMask QuerySecurityContextToken QuerySecurityPackageInfoA QuerySecurityPackageInfoW QueryServiceStatus "
   "QueryThreadCycleTime QueryThreadProfiling QueryThreadpoolStackInformation QueryUsersOnEncryptedFile QuirkGetData2Worker QuirkGetDataWorker QuirkIsEnabled3Worker "
   "RIMFreeInputBuffer RIMGetDevicePropertiesLockfree RIMOnTimerNotification RIMQueryDevicePath ReadCabinetState ReadClassStg ReadClassStm ReadProcessorPwrScheme "
   "ReadPwrScheme ReadStringStream RealDriveType RectVisible RefreshPolicyEx RegDeleteValueU RegOpenCurrentUser RegQueryReflectionKey RegUnLoadKeyA RegUnLoadKeyW "
   "RegenerateUserEnvironment RegisterApplicationRestart RegisterBSDRWindow RegisterConsoleIME RegisterDragDrop RegisterErrorReportingDialog RegisterEventSourceA "
   "RegisterEventSourceW RegisterForTooltipDismissNotification RegisterFrostWindow RegisterGPNotification RegisterGhostWindow RegisterLogonProcess "
   "RegisterPointerDeviceNotifications RegisterPointerInputTarget RegisterServiceCtrlHandlerA RegisterServiceCtrlHandlerW RegisterSuspendResumeNotification "
   "RegisterSystemThread RegisterTouchHitTestingWindow RegisterTouchWindow RegisterWaitChainCOMCallback ReleaseMutexWhenCallbackReturns RemoveDirectoryTransactedA "
   "RemoveDirectoryTransactedW RemoveFontResourceTracking RemoveLocalAlternateComputerNameA RemoveLocalAlternateComputerNameW RemoveUsersFromEncryptedFile ResetDCA ResetDCW "
   "ResetPrinterA ResetPrinterW ResetWriteWatch ResizePalette ResizePseudoConsole ResolveIpNetEntry2 RestoreConnectionA0 RestoreMediaSense ResumeSuspendedDownload "
   "RevokeActiveObject RevokeActiveObjectExt RevokeBindStatusCallback RevokeFormatEnumerator RtlSecureZeroMemory RtlZeroMemory RxNetAccessDel SHAddDataBlock "
   "SHAddDefaultPropertiesByExt SHAutoComplete SHCLSIDFromString SHCreateAssociationRegistration SHCreateDefaultExtractIcon SHCreateDefaultPropertiesOp SHCreateDirectory "
   "SHCreateMemStream SHCreateShellFolderView SHCreateShellFolderViewEx SHCreateThreadRef SHDeleteEmptyKeyA SHDeleteEmptyKeyW SHDeleteKeyA SHDeleteKeyW SHDeleteOrphanKeyA "
   "SHDeleteOrphanKeyW SHEnableServiceObject SHExpandEnvironmentStringsAlloc SHFindDataBlock SHFindFiles SHFreeShared SHGetDriveMedia SHGetIDListFromObject "
   "SHGetIconOverlayIndexA SHGetIconOverlayIndexW SHGetInverseCMAP SHGetMenuFromID SHGetSettings SHIsChildOrSelf SHIsExpandableFolder SHIsFileAvailableOffline "
   "SHLimitInputEdit SHLoadFromPropertyBag SHLoadMenuPopup SHLockShared SHMenuIndexFromID SHMultiFileProperties SHOpenWithDialog SHQueryRecycleBinA SHQueryRecycleBinW "
   "SHReadDataBlockList SHRegisterValidateTemplate SHRemoveDataBlock SHRunIndirectRegClientCommand SHSetDefaultDialogFont SHSkipJunction SHStrDupA SHStrDupW "
   "SHTestTokenMembership SHWeakReleaseInterface SHWriteDataBlockList SNB_UserFree STGMEDIUM_UserFree SafeArrayAccessData SafeArrayAllocDescriptor SafeArrayCopy "
   "SafeArrayCopyData SafeArrayGetIID SafeArrayGetRecordInfo SafeArrayGetVartype SafeArrayRedim SafeArraySetIID SafeArraySetRecordInfo SaferiChangeRegistryScope "
   "SaferiIsDllAllowed SaferiIsExecutableFileType SaferiPopulateDefaultsInRegistry SaferiRegisterExtensionDll SaslEnumerateProfilesA SaslEnumerateProfilesW "
   "SaslGetProfilePackageA SaslGetProfilePackageW SaslIdentifyPackageA SaslIdentifyPackageW ScaleRgn ScheduleJob ScriptStringGetLogicalWidths ScriptStringGetOrder "
   "SeciAllocateAndSetCallFlags SelectBrushLocal SelectClipPath SelectFontLocal SendIMEMessageExA SendIMEMessageExW SetAbortProc SetArcDirection SetBitmapAttributes "
   "SetBrushAttributes SetColorAdjustment SetColorSpace SetCommMask SetComputerNameExA SetComputerNameExW SetConsoleCursor SetConsoleFont SetConsoleMaximumWindowSize "
   "SetConsoleNlsMode SetConsoleNumberOfCommandsA SetConsoleNumberOfCommandsW SetConsoleReserveKeys SetConsoleScreenBufferInfoEx SetConvertStg SetCoreWindow SetCursorContents "
   "SetCursorPos SetDCBrushColor SetDCPenColor SetDeviceGammaRamp SetDocumentBitStg SetEnhMetaFileBits SetErrorInfo SetEventWhenCallbackReturns "
   "SetFileCompletionNotificationModes SetFileShortNameA SetFileShortNameW SetHandleContext SetICMMode SetICMProfileA SetICMProfileW SetIoRateControlInformationJobObject "
   "SetIoRingCompletionEvent SetIpStatisticsEx SetJobCompartmentId SetLastErrorEx SetLocalPrimaryComputerNameA SetLocalPrimaryComputerNameW SetMailslotInfo "
   "SetMenuContextHelpId SetMessageWaitingIndicator SetMetaFileBitsEx SetMirrorRendering SetOPMSigningKeyAndSequenceNumbers SetParent SetPhysicalCursorPos "
   "SetProcessAffinityMask SetProcessAffinityUpdateMode SetProcessLaunchForegroundPolicy SetProcessPriorityBoost SetProcessShutdownParameters SetRelAbs SetSecurityAccessMask "
   "SetSecurityDescriptorRMControl SetServiceStatus SetSessionCompartmentId SetShellWindowEx SetSystemCursor SetSystemMenu SetSystemPaletteUse SetSystemPowerState "
   "SetSystemTimeAdjustment SetThreadContext SetThreadErrorMode SetThreadInputBlocked SetThreadToken SetThreadpoolStackInformation SetThreadpoolThreadMaximum "
   "SetThreadpoolThreadMinimum SetTraceCallback SetUrlCacheConfigInfoA SetUrlCacheConfigInfoW SetUrlCacheHeaderData SetVDMCurrentDirectories SetVolumeLabelA SetVolumeLabelW "
   "SetVolumeMountPointA SetVolumeMountPointW SetVolumeMountPointWStub SetWindowCompositionAttribute SetWindowContextHelpId SetWindowDisplayAffinity SetWindowsHookA "
   "SetWindowsHookW SetWorldTransform SetupAddToSourceListA SetupAddToSourceListW SetupDiAskForOEMDisk SetupDiChangeState SetupDiCreateDeviceInfoList SetupDiDeleteDeviceInfo "
   "SetupDiDeleteDeviceInterfaceData SetupDiGetClassBitmapIndex SetupDiGetDeviceInfoListClass SetupDiGetDeviceInfoListDetailA SetupDiGetDeviceInfoListDetailW "
   "SetupDiGetSelectedDevice SetupDiInstallDevice SetupDiInstallDeviceInterfaces SetupDiInstallDriverFiles SetupDiMoveDuplicateDevice SetupDiOpenClassRegKey "
   "SetupDiRegisterCoDeviceInstallers SetupDiRemoveDevice SetupDiRemoveDeviceInterface SetupDiRestartDevices SetupDiSelectBestCompatDrv SetupDiSelectDevice "
   "SetupDiSetSelectedDevice SetupDiUnremoveDevice SetupEnumPublishedInfA SetupEnumPublishedInfW SetupFindNextLine SetupFreeSourceListA SetupFreeSourceListW "
   "SetupGetBackupInformationA SetupGetBackupInformationW SetupGetFileQueueFlags SetupGetLineCountA SetupGetLineCountW SetupInitializeFileLogA SetupInitializeFileLogW "
   "SetupLogErrorA SetupLogErrorW SetupRemoveFromSourceListA SetupRemoveFromSourceListW SetupSetThreadLogToken SfmDxGetSwapChainStats SfmDxReleaseSwapChain "
   "SfmDxSetSwapChainBindingStatus SfmDxSetSwapChainStats SheGetDirA SheGetDirW SheShortenPathA SheShortenPathW Shell_GetImageLists Shell_NotifyIcon ShowCertificate "
   "ShowConsoleCursor ShowOwnedPopups ShowSecurityInfo ShowWindowAsync ShutdownBlockReasonCreate SspiCopyAuthIdentity SspiGetTargetHostName StartDocA StartDocDlgA "
   "StartDocDlgW StartDocW StgGetIFillLockBytesOnFile StgGetIFillLockBytesOnILockBytes StrCSpnA StrCSpnIA StrCSpnIW StrCSpnW StrCatW StrChrA StrChrIA StrChrIW StrChrW "
   "StrCmpCA StrCmpCW StrCmpICA StrCmpICW StrCmpLogicalW StrCmpW StrCpyW StrPBrkA StrPBrkW StrSpnA StrSpnW StrTrimA StrTrimW Str_SetPtrW SwitchToThisWindow "
   "SysAllocStringByteLen SystemFunction003 SystemFunction006 SystemFunction007 SystemFunction028 SystemFunction029 SystemFunction030 SystemFunction031 SystemFunction032 "
   "SystemFunction033 SystemTimeToVariantTime TermsrvConvertSysRootToUserDir TermsrvDeleteValue TermsrvGetWindowsDirectoryA TermsrvGetWindowsDirectoryW TermsrvOpenUserClasses "
   "ThemeInitApiHook Thread32First Thread32Next TileChildWindows TranslateMDISysAccel TranslateMessageEx TransmitCommChar UndelegateInput UnenableRouter UnhookWindowsHook "
   "UnicodeToMultiByte UninstallApplication UnloadUserProfile UnlockUrlCacheEntryFile UnlockUrlCacheEntryFileA UnlockUrlCacheEntryFileW UnlockUrlCacheEntryStream "
   "UnmapViewOfFileEx UnregisterHotKey UnregisterPointerInputTarget UnregisterPointerInputTargetEx UnregisterTraceGuids UpdateLayeredWindowIndirect UpdateProcessTracing "
   "UpdateWindowInputSinkHints UrlCacheContainerSetEntryMaximumAge UrlCacheFindNextEntry UrlCacheGetContentPaths UrlCacheGetGlobalLimit UrlIsA UrlIsW UserBSTR_from_local "
   "UserBSTR_to_local UserEXCEPINFO_from_local UserEXCEPINFO_to_local UserHWND_from_local UserHWND_to_local UserMSG_from_local UserMSG_to_local UserRegisterWowHandlers "
   "UserVARIANT_from_local UserVARIANT_to_local UtGetDvtd16Info UtGetDvtd32Info VARIANT_UserFree VDMConsoleOperation ValidatePowerPolicies ValidateRect VarAbs VarBoolFromDec "
   "VarBoolFromI1 VarBoolFromI2 VarBoolFromI4 VarBoolFromR4 VarBoolFromUI1 VarBoolFromUI2 VarBoolFromUI4 VarCyFromBool VarCyFromDec VarCyFromI1 VarCyFromI2 VarCyFromI4 "
   "VarCyFromR4 VarCyFromUI1 VarCyFromUI2 VarCyFromUI4 VarDateFromBool VarDateFromDec VarDateFromI1 VarDateFromI2 VarDateFromI4 VarDateFromR4 VarDateFromUI1 VarDateFromUI2 "
   "VarDateFromUI4 VarDecAbs VarDecCmp VarDecFix VarDecFromBool VarDecFromI1 VarDecFromI2 VarDecFromI4 VarDecFromR4 VarDecFromUI1 VarDecFromUI2 VarDecFromUI4 VarDecInt "
   "VarDecNeg VarFix VarI1FromBool VarI1FromDec VarI1FromI2 VarI1FromI4 VarI1FromR4 VarI1FromUI1 VarI1FromUI2 VarI1FromUI4 VarI2FromBool VarI2FromDec VarI2FromI1 VarI2FromI4 "
   "VarI2FromR4 VarI2FromUI1 VarI2FromUI2 VarI2FromUI4 VarI4FromBool VarI4FromDec VarI4FromI1 VarI4FromI2 VarI4FromR4 VarI4FromUI1 VarI4FromUI2 VarI4FromUI4 VarI8FromBool "
   "VarI8FromDec VarI8FromI1 VarI8FromI2 VarI8FromR4 VarI8FromUI1 VarI8FromUI2 VarI8FromUI4 VarInt VarNeg VarNot VarR4FromBool VarR4FromDec VarR4FromI1 VarR4FromI2 "
   "VarR4FromI4 VarR4FromUI1 VarR4FromUI2 VarR4FromUI4 VarR8FromBool VarR8FromDec VarR8FromI1 VarR8FromI2 VarR8FromI4 VarR8FromR4 VarR8FromUI1 VarR8FromUI2 VarR8FromUI4 "
   "VarUI1FromBool VarUI1FromDec VarUI1FromI1 VarUI1FromI2 VarUI1FromI4 VarUI1FromR4 VarUI1FromUI2 VarUI1FromUI4 VarUI2FromBool VarUI2FromDec VarUI2FromI1 VarUI2FromI2 "
   "VarUI2FromI4 VarUI2FromR4 VarUI2FromUI1 VarUI2FromUI4 VarUI4FromBool VarUI4FromDec VarUI4FromI1 VarUI4FromI2 VarUI4FromI4 VarUI4FromR4 VarUI4FromUI1 VarUI4FromUI2 "
   "VarUI8FromBool VarUI8FromDec VarUI8FromI1 VarUI8FromI2 VarUI8FromR4 VarUI8FromUI1 VarUI8FromUI2 VarUI8FromUI4 VariantCopy VariantCopyInd VectorFromBstr VkKeyScanExA "
   "VkKeyScanExW WINNLSEnableIME WNetCancelConnectionA WNetCancelConnectionW WNetConnectionDialog WNetDisconnectDialog WNetGetNetworkInformationA WNetGetNetworkInformationW "
   "WNetRestoreConnection WSAAdvertiseProvider WSAEnumNameSpaceProvidersA WSAEnumNameSpaceProvidersExA WSAEnumNameSpaceProvidersExW WSAEnumNameSpaceProvidersW "
   "WSAProviderCompleteAsyncCall WSARecvDisconnect WSASendDisconnect WSCDeinstallProvider WSCEnableNSProvider WSCUnInstallNameSpaceEx2 WSCWriteNameSpaceOrder "
   "WSCWriteProviderOrder WTSQueryUserToken WTSRegisterSessionNotification WTSShutdownSystem WTSUnRegisterSessionNotificationEx WahCloseSocketHandle WahCloseThread "
   "WahCreateNotificationHandle WahCreateSocketHandle WahInsertHandleContext WahOpenCurrentThread WahReferenceContextByHandle WahRemoveHandleContext WahWriteLSPEvent "
   "WaitForDebugEvent WaitForDebugEventEx WaitForPrinterChange WaitForThreadpoolIoCallbacks WaitForThreadpoolTimerCallbacks WaitForThreadpoolWaitCallbacks "
   "WaitForThreadpoolWorkCallbacks WerGetFlags WerGetFlagsWorker WerRegisterAdditionalProcess WerRegisterCustomMetadata WerRegisterExcludedMemoryBlock WerRegisterMemoryBlock "
   "WerRegisterMemoryBlockWorker WerRegisterRuntimeExceptionModule WerRegisterRuntimeExceptionModuleWorker WerUnregisterRuntimeExceptionModule "
   "WerUnregisterRuntimeExceptionModuleWorker WerpGetDebugger WerpStringLookup WinExec WinHttpAutoProxySvcMain WinHttpConnectionDeletePolicyEntries "
   "WinHttpConnectionDeleteProxyInfo WinHttpConnectionGetProxyList WinHttpConnectionUpdateIfIndexTable WinHttpCreateProxyResolver WinHttpDetectAutoProxyConfigUrl "
   "WinHttpGetProxyResult WinHttpGetProxyResultEx WinHttpGetProxySettingsVersion WinHttpPacJsWorkerMain WinHttpQueryDataAvailable WinHttpReceiveResponse WinHttpResetAutoProxy "
   "WinHttpTimeFromSystemTime WinHttpTimeToSystemTime WinHttpWebSocketCompleteUpgrade WindowFromAccessibleObject WindowFromPhysicalPoint WmiEnumerateGuids "
   "WmiQueryGuidInformation Wow64GetThreadContext Wow64SetThreadContext WriteClassStg WriteClassStm WriteProcessorPwrScheme WriteProfileSectionA WriteProfileSectionW "
   "WriteStringStream WspiapiClone WspiapiParseV4Address auxGetVolume auxSetVolume getservbyname getservbyport joyGetPos joyGetPosEx joyGetThreshold joySetThreshold lstrcat "
   "lstrcmp lstrcmpi lstrcpy mciGetDeviceIDFromElementIDA mciGetDeviceIDFromElementIDW mciGetYieldProc mciSetDriverData midiInGetID midiOutGetID midiOutGetVolume "
   "midiOutSetVolume midiOutShortMsg mmioClose mmioFlush mmioStringToFOURCCA mmioStringToFOURCCW pGetDriverPackageHash pSetupAddMiniIconToList pSetupCaptureAndConvertAnsiArg "
   "pSetupDoLastKnownGoodBackup pSetupEnablePrivilege pSetupGetField pSetupGuidFromString pSetupInfIsInbox pSetupModifyGlobalFlags pSetupMultiByteToUnicode pSetupRealloc "
   "pSetupRegistryDelnode pSetupRetrieveServiceConfig pSetupSetQueueFlags pSetupStringTableInitializeEx pSetupStringTableStringFromId pSetupUnicodeToMultiByte "
   "timeGetSystemTime waveInGetID waveOutGetPitch waveOutGetPlaybackRate waveOutSetPitch waveOutSetPlaybackRate "},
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
   "EnumDateFormatsExW EnumDateFormatsW EnumDesktopWindows EnumDesktopsA EnumDesktopsW EnumDeviceDrivers EnumDisplaySettingsA EnumDisplaySettingsW EnumICMProfilesA "
   "EnumICMProfilesW EnumPropsExA EnumPropsExW EnumResourceTypesA EnumResourceTypesW EnumSystemFirmwareTables EnumSystemGeoID EnumSystemGeoNames EnumSystemLanguageGroupsA "
   "EnumSystemLanguageGroupsW EnumThreadWindows EnumTimeFormatsA EnumTimeFormatsW EnumUILanguagesA EnumerateTraceGuids EqualDomainSid EraseTape EvaluateProximityToRect "
   "EventAccessQuery EventEnabled ExtCreateRegion ExtensionPropSheetPageProc FDSA_InsertItem FONTOBJ_vGetInfo FileTimeToDosDateTime FindExecutableA FindExecutableW "
   "FindFirstChangeNotificationA FindFirstChangeNotificationW FindFirstUrlCacheEntryA FindFirstUrlCacheEntryW FindFirstVolumeMountPointA FindFirstVolumeMountPointW "
   "FindNextFileNameW FindNextUrlCacheContainerA FindNextUrlCacheContainerW FindNextUrlCacheEntryA FindNextUrlCacheEntryW FindNextUrlCacheGroup FindNextVolumeA "
   "FindNextVolumeMountPointA FindNextVolumeMountPointW FindNextVolumeW FlatSB_EnableScrollBar FlatSB_GetScrollInfo FlatSB_GetScrollProp FlatSB_ShowScrollBar "
   "FreeInheritedFromArray FreeUrlCacheSpaceA FreeUrlCacheSpaceW FreeUserPhysicalPages FtpGetCurrentDirectoryA FtpGetCurrentDirectoryW FtpRenameFileA FtpRenameFileW "
   "Gdi32DllInitialize GdiAddFontResourceW GdiComment GdiDrawStream GdiGetCharDimensions GdiGetPageHandle GdiGetSpoolFileHandle GdiPlayPrivatePageEMF GdiPrinterThunk "
   "GdiQueryFonts GdipAddPathBeziers GdipAddPathBeziersI GdipAddPathClosedCurve GdipAddPathClosedCurveI GdipAddPathCurve GdipAddPathCurveI GdipAddPathLine2 GdipAddPathLine2I "
   "GdipAddPathPath GdipAddPathPolygon GdipAddPathPolygonI GdipAddPathRectangles GdipAddPathRectanglesI GdipBitmapSetResolution GdipCombineRegionPath GdipCombineRegionRect "
   "GdipCombineRegionRectI GdipCombineRegionRegion GdipComment GdipCreateBitmapFromGdiDib GdipCreateBitmapFromHBITMAP GdipCreateBitmapFromResource GdipCreateCachedBitmap "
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
   "I_NetlogonGetTrustRid I_QueryTagInformation I_ScGetCurrentGroupStateW I_ScPnPGetServiceName I_ScQueryServiceConfig I_ScValidatePnPService ImageList_Add "
   "ImageList_AddMasked ImageList_DragEnter ImageList_GetIcon ImageList_GetIconSize ImageList_GetImageInfo ImageList_GetImageRect ImageList_ReplaceIcon ImageList_Resize "
   "ImageList_SetFilter ImageList_SetIconSize ImageList_SetOverlayImage ImageList_WriteEx ImmAssociateContextEx ImmEnumInputContext ImmGetCandidateWindow "
   "ImmGetConversionStatus ImmGetDescriptionA ImmGetDescriptionW ImmGetIMEFileNameA ImmGetIMEFileNameW ImmGetImeInfoEx ImmGetRegisterWordStyleA ImmGetRegisterWordStyleW "
   "ImmRequestMessageA ImmRequestMessageW ImmSetActiveContext ImmSetConversionStatus ImmSystemHandler InitializeSynchronizationBarrier InjectDeviceInput InjectGenericHidInput "
   "InjectPointerInput InjectSyntheticPointerInput InstallCatalog InterlockedAnd64 InterlockedOr64 InterlockedXor64 InternalExtractIconListA InternalExtractIconListW "
   "InternalGetAnycastIpAddressTable InternalGetBoundTcp6EndpointTable InternalGetBoundTcpEndpointTable InternalGetForwardIpTable2 InternalGetIfTable InternalGetIpAddrTable "
   "InternalGetIpForwardTable InternalGetIpInterfaceTable InternalGetIpNetTable InternalGetIpNetTable2 InternalGetMulticastIpAddressTable InternalGetRtcSlotInformation "
   "InternalGetTcp6Table2 InternalGetTcp6TableWithOwnerModule InternalGetTcp6TableWithOwnerPid InternalGetTcpTable InternalGetTcpTable2 InternalGetTcpTableEx "
   "InternalGetTcpTableWithOwnerModule InternalGetTcpTableWithOwnerPid InternalGetUdp6TableWithOwnerModule InternalGetUdp6TableWithOwnerPid InternalGetUdpTable "
   "InternalGetUdpTableEx InternalGetUdpTableWithOwnerModule InternalGetUdpTableWithOwnerPid InternalGetUnicastIpAddressTable InternalGetWindowText InternetCheckConnectionA "
   "InternetCheckConnectionW InternetFortezzaCommand InternetGetCertByURL InternetGetCertByURLA InternetGetLastResponseInfoA InternetGetLastResponseInfoW "
   "InternetGetProxyForUrl InternetGetSecurityInfoByURL InternetGetSecurityInfoByURLA InternetGetSecurityInfoByURLW InternetGoOnline InternetGoOnlineA InternetGoOnlineW "
   "InternetSetCookieA InternetSetCookieW InternetSetDialState InternetSetDialStateA InternetSetDialStateW InternetTimeToSystemTime InternetTimeToSystemTimeA "
   "InternetTimeToSystemTimeW IsAppContainerProfilePresentInternal IsCalendarLeapYear IsHostInProxyBypassList IsNormalizedString IsTextUnicode "
   "IsThemeBackgroundPartiallyTransparent IsThemePartDefined IsUrlCacheEntryExpiredA IsUrlCacheEntryExpiredW IsValidNLSVersion IsValidRelativeSecurityDescriptor IsValidURL "
   "K32EnumDeviceDrivers K32GetDeviceDriverBaseNameA K32GetDeviceDriverBaseNameW K32GetDeviceDriverFileNameA K32GetDeviceDriverFileNameW K32GetProcessImageFileNameA "
   "K32GetProcessImageFileNameW K32GetWsChanges K32GetWsChangesEx K32QueryWorkingSet K32QueryWorkingSetEx LHashValOfNameSys LHashValOfNameSysA LPSAFEARRAY_UserMarshal "
   "LPSAFEARRAY_UserSize LPSAFEARRAY_UserUnmarshal LPtoDP LoadAlterBitmap LoadKeyboardLayoutEx LoadTypeLibEx LocalFileTimeToLocalSystemTime LocalSystemTimeToLocalFileTime "
   "LocateXStateFeature LookupPersistentTcpPortReservation LookupPersistentUdpPortReservation LpkpEditControlSize LresultFromObject LsaGetAppliedCAPIDs LsaGetRemoteUserName "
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
   "SHAnsiToAnsi SHAnsiToUnicode SHAssocEnumHandlers SHAssocEnumHandlersForProtocolByApplication SHClearViewStatePropertyBag SHCloneSpecialIDList SHCreateDefaultContextMenu "
   "SHCreateItemFromIDList SHCreatePropSheetExtArray SHCreateShellItemArrayFromDataObject SHCreateShellItemArrayFromIDLists SHCreateShellItemArrayFromShellItem "
   "SHCreateStdEnumFmtEtc SHCreateStreamOnFileA SHCreateStreamOnFileW SHDeleteValueA SHDeleteValueW SHEmptyRecycleBinA SHEmptyRecycleBinW SHFillRectClr SHGetImageList "
   "SHGetItemFromObject SHGetNameFromIDList SHGetPerScreenResName SHGetRealIDL SHGetRestriction SHGetSetFolderCustomSettings SHGetSetSettings SHGetTemporaryPropertyForItem "
   "SHILCreateFromPath SHInvokeDefaultCommand SHMapPIDLToSystemImageListIndex SHPropertyBag_ReadStrAlloc SHPropertyBag_WriteBSTR SHRegDeleteEmptyUSKeyA SHRegDeleteEmptyUSKeyW "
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
   "WNetSetConnectionA WNetSetConnectionW WNetSetLastErrorA WNetSetLastErrorW WSADuplicateSocketA WSADuplicateSocketW WSAEnumNetworkEvents WSAEnumProtocolsA WSAEnumProtocolsW "
   "WSAEventSelect WSAGetQOSByName WSAGetServiceClassNameByClassIdA WSAGetServiceClassNameByClassIdW WSAHtonl WSAHtons WSALookupServiceBeginA WSALookupServiceBeginW WSANtohl "
   "WSANtohs WSAPoll WSAProviderConfigChange WSASetServiceA WSASetServiceW WSCDeinstallProviderEx WSCWriteProviderOrderEx WTSDisconnectSession WTSFreeMemoryExA "
   "WTSFreeMemoryExW WTSLogoffSession WTSRegisterSessionNotificationEx WTSTerminateProcess WTSVirtualChannelOpen WTSVirtualChannelOpenEx WTSWaitSystemEvent "
   "WahEnumerateHandleContexts WaitCommEvent WerRegisterFile WerRegisterFileWorker WinHttpConnectionGetProxyInfo WinHttpConnectionSetPolicyEntries "
   "WinHttpConnectionSetProxyInfo WinHttpWriteProxySettings WmiMofEnumerateResourcesA WmiMofEnumerateResourcesW WmiOpenBlock WmiQueryAllDataA WmiQueryAllDataW "
   "Wow64GetThreadSelectorEntry WriteEncryptedFileRaw WriteFmtUserTypeStg WritePrivateProfileSectionA WritePrivateProfileSectionW WriteProfileStringA WriteProfileStringW "
   "auxGetDevCapsA auxGetDevCapsW gethostbyaddr joyGetDevCapsA joyGetDevCapsW lstrcpyn mciDriverNotify mciGetErrorStringA mciGetErrorStringW mciLoadCommandResource "
   "mciSetYieldProc midiConnect midiDisconnect midiInAddBuffer midiInGetDevCapsA midiInGetDevCapsW midiInGetErrorTextA midiInGetErrorTextW midiInPrepareHeader "
   "midiInUnprepareHeader midiOutGetDevCapsA midiOutGetDevCapsW midiOutGetErrorTextA midiOutGetErrorTextW midiOutLongMsg midiOutPrepareHeader midiOutUnprepareHeader "
   "midiStreamOut midiStreamPosition midiStreamProperty mixerGetControlDetailsA mixerGetControlDetailsW mixerGetDevCapsA mixerGetDevCapsW mixerGetID mixerGetLineControlsA "
   "mixerGetLineControlsW mixerGetLineInfoA mixerGetLineInfoW mixerSetControlDetails mmDrvInstall mmTaskCreate mmioAdvance mmioAscend mmioCreateChunk mmioGetInfo "
   "mmioInstallIOProcA mmioInstallIOProcW mmioOpenA mmioOpenW mmioRead mmioSeek mmioSetInfo mmioWrite pSetupAddTagToGroupOrderListEntry pSetupAppendPath "
   "pSetupCloseTextLogSection pSetupDiInvalidateHelperModules pSetupGetDriverDate pSetupGetDriverVersion pSetupInfSetDigitalSignatureInfo pSetupInstallCatalog "
   "pSetupSetDriverPackageRestorePoint pSetupShouldDeviceBeExcluded pSetupStringFromGuid pSetupStringTableAddString pSetupStringTableLookUpString pSetupUnmapAndCloseFile "
   "pSetupWriteLogError waveInAddBuffer waveInGetDevCapsA waveInGetDevCapsW waveInGetErrorTextA waveInGetErrorTextW waveInGetPosition waveInPrepareHeader "
   "waveInUnprepareHeader wvsprintfW "},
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
   "EnumCalendarInfoA EnumCalendarInfoExA EnumCalendarInfoExW EnumCalendarInfoW EnumDateFormatsExEx EnumDisplaySettingsExA EnumDisplaySettingsExW EnumFontsA EnumFontsW "
   "EnumJobNamedProperties EnumLanguageGroupLocalesA EnumLanguageGroupLocalesW EnumMRUListW EnumMetaFile EnumObjects EnumProcessModules EnumResourceNamesA EnumResourceNamesW "
   "EnumSystemLocalesEx EnumTimeFormatsEx EnumerateLocalComputerNamesA EnumerateLocalComputerNamesW EudcLoadLinkW EvaluateProximityToPolygon EventRegister "
   "ExpandEnvironmentStringsForUserA ExpandEnvironmentStringsForUserW ExportSecurityContext ExtractAssociatedIconExA ExtractAssociatedIconExW FaultInIEFeature "
   "FindFirstFileNameW FindFirstPrinterChangeNotification FindFirstStreamW FindFirstUrlCacheContainerA FindFirstUrlCacheContainerW FindMediaTypeClass "
   "FindNextPrinterChangeNotification FixBrushOrgEx FlatSB_GetScrollRange FlatSB_SetScrollInfo FlatSB_SetScrollPos FlatSB_SetScrollProp FloodFill FlushTraceA FlushTraceW "
   "FormatApplicationUserModelId GdiAddGlsRecord GdiConsoleTextOut GdiConvertBitmapV5 GdiDescribePixelFormat GdiGetDevmodeForPage GdiGetSpoolMessage GdipAddPathClosedCurve2 "
   "GdipAddPathClosedCurve2I GdipAddPathCurve2 GdipAddPathCurve2I GdipBitmapGetPixel GdipBitmapSetPixel GdipCreateAdjustableArrowCap GdipCreateBitmapFromGraphics "
   "GdipCreateHatchBrush GdipCreateMetafileFromWmf GdipCreatePathGradient GdipCreatePathGradientI GdipCreatePen1 GdipCreatePen2 GdipDrawBeziers GdipDrawBeziersI "
   "GdipDrawCachedBitmap GdipDrawClosedCurve GdipDrawClosedCurveI GdipDrawCurve GdipDrawCurveI GdipDrawImage GdipDrawImageI GdipDrawImagePoints GdipDrawImagePointsI "
   "GdipDrawLines GdipDrawLinesI GdipDrawPolygon GdipDrawPolygonI GdipDrawRectangles GdipDrawRectanglesI GdipFillClosedCurve GdipFillClosedCurveI GdipFillPolygon2 "
   "GdipFillPolygon2I GdipFillRectangles GdipFillRectanglesI GdipGetAllPropertyItems GdipGetEncoderParameterList GdipGetFontCollectionFamilyList GdipGetLineBlend "
   "GdipGetLinePresetBlend GdipGetPathGradientBlend GdipGetPathGradientPresetBlend GdipGetPathWorldBounds GdipGetPathWorldBoundsI GdipGetPropertyItem GdipGetRegionData "
   "GdipGetRegionScans GdipGetRegionScansI GdipGetStringFormatTabStops GdipIsEqualRegion GdipIsVisiblePoint GdipIsVisiblePointI GdipPathIterNextMarker "
   "GdipPathIterNextSubpathPath GdipSaveImageToFile GdipSaveImageToStream GdipScaleLineTransform GdipScaleMatrix GdipScalePathGradientTransform GdipScalePenTransform "
   "GdipScaleTextureTransform GdipScaleWorldTransform GdipSetImageAttributesGamma GdipSetImageAttributesOutputChannel GdipSetImageAttributesOutputChannelColorProfile "
   "GdipSetImageAttributesThreshold GdipSetImageAttributesWrapMode GdipSetLineBlend GdipSetLinePresetBlend GdipSetPathGradientBlend GdipSetPathGradientPresetBlend "
   "GdipSetPenLineCap197819 GdipSetStringFormatTabStops GdipShearMatrix GdipTranslateLineTransform GdipTranslateMatrix GdipTranslatePathGradientTransform "
   "GdipTranslatePenTransform GdipTranslateTextureTransform GdipTranslateWorldTransform GdipWidenPath GetAppContainerAce GetApplicationRestartSettings "
   "GetApplicationRestartSettingsWorker GetAsymmetricEncryptionInterface GetAuditedPermissionsFromAclA GetAuditedPermissionsFromAclW GetCalendarDaysInMonth "
   "GetCalendarWeekNumber GetCertificate GetCertificateByHandle GetCharABCWidthsA GetCharABCWidthsFloatW GetCharABCWidthsW GetCharWidthFloatA GetCharWidthFloatW "
   "GetCipherInterface GetConsoleAliasA GetConsoleAliasW GetConsoleFontInfo GetCurrentPackageInfo GetDIBColorTable GetDiskInfoA GetDpiForMonitorInternal "
   "GetEraNameCountedString GetFileAttributesTransactedA GetFileAttributesTransactedW GetFileMUIInfo GetFileVersionInfoA GetFileVersionInfoW GetFirmwareEnvironmentVariableA "
   "GetFirmwareEnvironmentVariableW GetFontResourceInfo GetFontResourceInfoW GetGeoInfoEx GetHashInterface GetJobNamedPropertyValue GetLayeredWindowAttributes "
   "GetLongPathNameTransactedA GetLongPathNameTransactedW GetMagnificationLensCtxInformation GetMappedFileNameA GetMappedFileNameW GetMarkOfTheWeb GetMenuBarInfo "
   "GetModuleInformation GetNumaNodeProcessorMask2 GetOverlappedAccessResults GetOwnerModuleFromTcp6Entry GetOwnerModuleFromTcpEntry GetOwnerModuleFromUdp6Entry "
   "GetOwnerModuleFromUdpEntry GetP3PPolicy GetPackageApplicationIds GetPackagePath GetPaletteEntries GetPath GetPhysicalMonitors GetPointerFrameInfoHistory "
   "GetPointerFramePenInfoHistory GetPointerFrameTouchInfoHistory GetPrintOutputInfo GetPrivateProfileSectionA GetPrivateProfileSectionW GetProcessDefaultCpuSetMasks "
   "GetProcessDefaultCpuSets GetProcessInformation GetProcessMitigationPolicy GetProcessPreferredUILanguages GetRTTAndHopCount GetRawInputDeviceInfoA GetRawInputDeviceInfoW "
   "GetScrollRange GetSecretAgreementInterface GetServiceDisplayNameA GetServiceDisplayNameW GetServiceKeyNameA GetServiceKeyNameW GetSignatureInterface GetStateFolder "
   "GetStringConditionFromBinary GetSystemAppDataKey GetSystemPaletteEntries GetSystemPreferredUILanguages GetTapeParameters GetTempFileNameA GetTextExtentPointI "
   "GetThemeDocumentationProperty GetThemeSysString GetThreadInformation GetThreadPreferredUILanguages GetThreadSelectedCpuSetMasks GetThreadSelectedCpuSets GetTouchInputInfo "
   "GetUserPreferredUILanguages GetVolumePathNamesForVolumeNameA GetVolumePathNamesForVolumeNameW GetWindowSubclass HT_Get8BPPFormatPalette HashData HeapCreateTagsW "
   "HeapExtend HkOleRegisterObject HttpAddRequestHeadersA HttpAddRequestHeadersW HttpEndRequestA HttpEndRequestW HttpGetTunnelSocket HttpWebSocketClose HttpWebSocketSend "
   "HttpWebSocketShutdown IUnknown_QueryService IUnknown_QueryServicePropertyBag I_BrowserQueryOtherDomains I_BrowserSetNetlogonState I_CertFinishSslHandshake "
   "I_CertUpdateStore I_CryptCreateLruEntry I_CryptFindSmartCardCertInStore I_NetDfsDeleteExitPoint I_NetDfsGetFtServers I_NetDfsSetLocalVolumeState I_NetGetDCList "
   "I_NetLogonControl I_NetNameValidate I_NetPathType I_NetServerReqChallenge I_NetServerSetServiceBits I_ScSendTSMessage IdentifyCodeAuthzLevelW ImageList_BeginDrag "
   "ImageList_CoCreateInstance ImageList_ReadEx ImageList_Replace ImageList_SetDragCursorImage ImmConfigureIMEA ImmConfigureIMEW ImmCreateSoftKeyboard ImmEscapeA ImmEscapeW "
   "ImmGetCandidateListA ImmGetCandidateListW ImmGetCompositionStringA ImmGetGuideLineA ImmGetGuideLineW ImmGetHotKey ImmIsUIMessageA ImmIsUIMessageW ImmNotifyIME "
   "ImmRegisterWordA ImmRegisterWordW ImmSetHotKey ImmTranslateMessage ImmUnregisterWordA ImmUnregisterWordW ImportSecurityContextA ImportSecurityContextW InitializeContext "
   "InstallHinfSection InstallHinfSectionA InstallHinfSectionW InternetAlgIdToStringA InternetAlgIdToStringW InternetCanonicalizeUrlA InternetCanonicalizeUrlW "
   "InternetConfirmZoneCrossing InternetConfirmZoneCrossingA InternetConfirmZoneCrossingW InternetCrackUrlA InternetCrackUrlW InternetCreateUrlA InternetCreateUrlW "
   "InternetEnumPerSiteCookieDecisionA InternetEnumPerSiteCookieDecisionW InternetGetConnectedStateEx InternetGetConnectedStateExA InternetGetConnectedStateExW "
   "InternetGetCookieA InternetGetCookieW InternetQueryOptionW InternetReadFileExA InternetReadFileExW InternetSecurityProtocolToStringA InternetSecurityProtocolToStringW "
   "InternetSetOptionW InternetTimeFromSystemTime InternetTimeFromSystemTimeA InternetTimeFromSystemTimeW InternetWriteFile InternetWriteFileExA InternetWriteFileExW "
   "IntlPercentEncodeNormalize IntlStrEqWorkerA IntlStrEqWorkerW IsAccelerator IsCalendarLeapMonth IsValidEnhMetaRecordOffExt K32GetMappedFileNameA K32GetMappedFileNameW "
   "K32GetModuleInformation LBItemFromPt LPSAFEARRAY_Marshal LPSAFEARRAY_Size LPSAFEARRAY_Unmarshal LaunchMSHelp_RunDLLW LoadCurrentPwrScheme LoadIconMetric LoadStringBaseW "
   "LookupPrivilegeNameA LookupPrivilegeNameW LsaAddAccountRights LsaCreateAccount LsaCreateSecret LsaCreateTrustedDomain LsaEnumerateAccountRights "
   "LsaEnumerateAccountsWithUserRight LsaInvokeTrustScanner LsaLookupPrivilegeDisplayName LsaOpenAccount LsaOpenPolicy LsaOpenPolicySce LsaOpenSecret LsaOpenTrustedDomain "
   "LsaOpenTrustedDomainByName LsaQueryCAPs LsaQueryForestTrustInformation2 LsaQueryTrustedDomainInfo LsaQueryTrustedDomainInfoByName LsaSetTrustedDomainInfoByName "
   "LsaSetTrustedDomainInformation MakeSignature MapResourceToPolicy MenuItemFromPoint MergeLegacyPwrScheme MkParseDisplayName MkParseDisplayNameEx ModerncoreCreateICW "
   "MonikerRelativePathTo NetAccessAdd NetAccessGetInfo NetAccessGetUserPerms NetAddServiceAccount NetAlertRaiseEx NetConfigGet NetDfsAddStdRoot NetDfsAddStdRootForced "
   "NetDfsGetDcAddress NetDfsGetFtContainerSecurity NetDfsGetSecurity NetDfsGetStdContainerSecurity NetDfsRemoveFtRoot NetEnumerateServiceAccounts NetFileGetInfo "
   "NetGetDisplayInformationIndex NetGroupAdd NetGroupGetInfo NetLocalGroupAdd NetLocalGroupGetInfo NetMessageNameGetInfo NetQueryServiceAccount NetReplExportDirAdd "
   "NetReplExportDirGetInfo NetReplImportDirAdd NetReplImportDirGetInfo NetReplSetInfo NetRequestOfflineDomainJoin NetRplAdapterAdd NetRplBootAdd NetRplConfigAdd "
   "NetRplProfileAdd NetRplProfileClone NetRplProfileGetInfo NetRplSetInfo NetRplSetSecurity NetRplVendorAdd NetRplWkstaAdd NetRplWkstaGetInfo NetServerSetInfo "
   "NetServiceGetInfo NetShareAdd NetShareGetInfo NetUnjoinDomain NetUseAdd NetUseGetInfo NetUserAdd NetUserChangePassword NetUserGetInfo NetUserModalsSet NetWkstaSetInfo "
   "NetWkstaTransportAdd NetWkstaUserSetInfo NetpAllocConfigName NetpAssertFailed NetpGetConfigBool NetpGetConfigDword NetpGetFileSecurity NetpMergeFtinfo NetpNetBiosCall "
   "NetpNetBiosSend NetpParmsQueryUserProperty NetpParmsQueryUserPropertyWithLength NetpStringToNetBiosName NetpwNameCompare NetpwPathCompare NhGetGuidFromInterfaceName "
   "NlsEventDataDescCreate NotifyCompartmentChange NotifyNetworkConnectivityHintChange NotifyTeredoPortChange NotifyWinEvent ObjectFromLresult OleCreateDefaultHandler "
   "OleCreatePictureIndirect OleCreatePictureIndirectExt OleDraw OleLoad OleMetafilePictFromIconAndLabel OpenAs_RunDLL OpenAs_RunDLLA OpenAs_RunDLLW OpenConsoleW "
   "OpenConsoleWStub OpenDesktopA OpenPrinter2A OpenPrinter2W OpenRegStream OpenThreadDesktop Options_RunDLL Options_RunDLLA Options_RunDLLW PATHOBJ_vEnumStartClipLines "
   "PFXExportCertStore PFXExportCertStore2 PackageIdFromFullName ParseX509EncodedCertificateForListBoxEntry PathCompactPathExA PathCompactPathExW PathCreateFromUrlA "
   "PathCreateFromUrlW PathUnExpandEnvStringsForUserW PathYetAnotherMakeUniqueName PerfCollect PerfCreateInstance PerfDecrementULongCounterValue PerfEnumerateCounterSet "
   "PerfIncrementULongCounterValue PerfQueryCounterData PerfQueryCounterInfo PerfQueryInstance PerfSetCounterRefValue PerfSetULongCounterValue PickIconDlg "
   "PifMgr_OpenProperties PlayEnhMetaFileRecord PlayMetaFileRecord PolyDraw PolyPolyline PowerCreatePossibleSetting PowerDebugDifPowerPolicies "
   "PowerDebugDifSystemPowerPolicies PowerReadProfileAlias PowerReadValueIncrement PowerReadValueMax PowerReadValueMin PowerRegisterForEffectivePowerModeNotifications "
   "PowerSetUserAwayPrediction PowerSettingRegisterNotification PowerWriteACProfileIndex PowerWriteDCProfileIndex PowerWriteValueIncrement PowerWriteValueMax "
   "PowerWriteValueMin PrepareDiscForBurnRunDllW PrintersGetCommand_RunDLL PrintersGetCommand_RunDLLA PrintersGetCommand_RunDLLW PrivacySetZonePreferenceW "
   "ProcessGroupPolicyCompletedEx ProcessIdleTasksW ProcessTrace PssCaptureSnapshot PssQuerySnapshot QISearch QueryAssociations QueryFullProcessImageNameA "
   "QueryIoRateControlInformationJobObject QueryServiceConfigA QueryServiceConfigW QueryServiceLockStatusA QueryServiceLockStatusW QuerySystemGestureStatus QueryTraceA "
   "QueryTraceW QueryWin31IniFilesMappedToRegistry QueueUserAPC2 QuirkIsEnabledForPackageWorker RIMGetDevicePreparsedData RIMUpdateInputObserverRegistration ReOpenFile "
   "ReadPrinter RegConnectRegistryExA RegConnectRegistryExW RegGetKeySecurity RegOpenUserClassesRoot RegQueryValueW RegReplaceKeyA RegReplaceKeyW RegSaveKeyExA RegSaveKeyExW "
   "RegisterActiveObject RegisterActiveObjectExt RegisterApplicationRecoveryCallback RegisterBindStatusCallback RegisterHotKey RegisterIdleTask ReportJobProcessingProgress "
   "RestartDialogEx RetrieveUrlCacheEntryFileA RetrieveUrlCacheEntryFileW RoGetAgileReference RtlCaptureStackBackTrace RtlUnwind RunAsNewUser_RunDLLW RunOnceUrlCache "
   "RxNetAccessAdd RxNetAccessGetInfo RxNetAccessGetUserPerms RxNetUserPasswordSet SHBindToParent SHChangeNotification_Lock SHChangeNotifySuspendResume SHCopyKeyA SHCopyKeyW "
   "SHCreateFileExtractIconW SHCreateLocalServerRunDll SHCreateShellItem SHCreateStreamWrapper SHCreateThread SHEnumKeyExA SHEnumKeyExW SHEnumerateUnreadMailAccountsW "
   "SHEvaluateSystemCommandTemplate SHExpandEnvironmentStringsForUserW SHFind_InitMenuPopup SHFormatDateTimeA SHFormatDateTimeW SHFormatDrive SHGetAttributesFromDataObject "
   "SHGetDiskFreeSpaceA SHGetDiskFreeSpaceExA SHGetDiskFreeSpaceExW SHGetItemFromDataObject SHGetKnownFolderIDList SHGetLocalizedName SHGetPathFromIDListEx "
   "SHGetPropertyStoreFromIDList SHGetShellKeyEx SHHelpShortcuts_RunDLL SHHelpShortcuts_RunDLLA SHHelpShortcuts_RunDLLW SHInvokeCommand SHLoadIndirectString "
   "SHObjectProperties SHOpenFolderAndSelectItems SHOpenRegStream2A SHOpenRegStream2W SHOpenRegStreamA SHOpenRegStreamW SHPathPrepareForWriteA SHPathPrepareForWriteW "
   "SHRegGetBoolUSValueA SHRegGetBoolUSValueW SHReplaceFromPropSheetExtArray SHSetDefaultProperties SHSetFolderPathA SHSetFolderPathW SHSetIniStringW SHSetKnownFolderPath "
   "SHSetWindowBits SHUnicodeToAnsiCP SHUpdateImageA SHUpdateImageW SHWeakQueryInterface STROBJ_bGetAdvanceWidths SafeArrayCreateEx SafeArrayCreateVectorEx "
   "SafeBaseRegGetKeySecurity SaferIdentifyLevel SaferSetLevelInformation SaslSetContextOption ScriptGetGlyphABCWidth ScriptLayout ScrollBar_Menu SealMessage SendARP "
   "SendDriverMessage SendNotifyMessageA SendNotifyMessageW SetAclInformation SetBitmapDimensionEx SetCachedSigningLevel SetCalendarInfoA SetCalendarInfoW "
   "SetConsoleKeyShortcuts SetConsoleLocalEUDC SetContextAttributesA SetContextAttributesW SetCredentialsAttributesA SetCredentialsAttributesW SetDIBColorTable "
   "SetFirmwareEnvironmentVariableA SetFirmwareEnvironmentVariableW SetFormA SetFormW SetInformationCodeAuthzLevelW SetInternalWindowPos SetLayeredWindowAttributes "
   "SetMagnificationDesktopMagnification SetMagnificationLensCtxInformation SetPortA SetPortW SetPrinterA SetPrinterW SetProcessInformation SetScrollPos SetServiceBits "
   "SetSoftwareUpdateAdvertisementState SetSystemTimer SetThreadInformation SetThreadpoolTimer SetThreadpoolTimerEx SetThreadpoolWaitEx SetUserFileEncryptionKeyEx "
   "SetUserObjectInformationA SetUserObjectInformationW SetViewportExtEx SetWinMetaFileBits SetWindowExtEx SetWindowStationUser SetWindowSubclass SetWindowThemeAttribute "
   "SetWindowsHookExA SetWindowsHookExW SetupCommitFileQueue SetupCommitFileQueueA SetupCommitFileQueueW SetupDefaultQueueCallback SetupDefaultQueueCallbackA "
   "SetupDefaultQueueCallbackW SetupDiBuildClassInfoList SetupDiClassGuidsFromNameA SetupDiClassGuidsFromNameW SetupDiClassNameFromGuidA SetupDiClassNameFromGuidW "
   "SetupDiCreateDeviceInfoListExA SetupDiCreateDeviceInfoListExW SetupDiGetClassDescriptionA SetupDiGetClassDescriptionW SetupDiGetDeviceInterfaceAlias "
   "SetupDiGetDriverInstallParamsA SetupDiGetDriverInstallParamsW SetupDiGetHwProfileFriendlyNameA SetupDiGetHwProfileFriendlyNameW SetupDiGetHwProfileList "
   "SetupDiInstallClassA SetupDiInstallClassW SetupDiOpenDeviceInterfaceA SetupDiOpenDeviceInterfaceRegKey SetupDiOpenDeviceInterfaceW SetupDiReportPnPDeviceProblem "
   "SetupDiSetClassInstallParamsA SetupDiSetClassInstallParamsW SetupDiSetDeviceInterfaceDefault SetupDiSetDriverInstallParamsA SetupDiSetDriverInstallParamsW "
   "SetupDuplicateDiskSpaceListA SetupDuplicateDiskSpaceListW SetupFindFirstLineA SetupFindFirstLineW SetupGetInfPublishedNameA SetupGetInfPublishedNameW SetupGetInfSections "
   "SetupGetLineByIndexA SetupGetLineByIndexW SetupIterateCabinetA SetupIterateCabinetW SetupOpenInfFileA SetupOpenInfFileW SetupQueryDrivesInDiskSpaceListA "
   "SetupQueryDrivesInDiskSpaceListW SetupQueryInfOriginalFileInformationA SetupQueryInfOriginalFileInformationW SetupQueueDeleteSectionA SetupQueueDeleteSectionW "
   "SetupQueueRenameSectionA SetupQueueRenameSectionW SfmDxOpenSwapChain ShellExec_RunDLL ShellExec_RunDLLA ShellExec_RunDLLW ShowTrustAlertDialog SspiCompareAuthIdentities "
   "SspiEncodeAuthIdentityAsStrings SspiEncodeStringsAsAuthIdentity SspiPrepareForCredRead StgConvertPropertyToVariant StgCreateDocfile StgCreateDocfileOnILockBytes "
   "StgOpenAsyncDocfileOnIFillLockBytes StgPropertyLengthAsVariant StgSetTimes StopTraceA StopTraceW StrCatChainW StrFormatByteSize64A StrFormatByteSizeW StrFormatKBSizeA "
   "StrFormatKBSizeW StrFromTimeIntervalA StrFromTimeIntervalW StrIsIntlEqualA StrIsIntlEqualW StrRetToBufA StrRetToBufW SubmitIoRing "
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
   "CredUnprotectA CredUnprotectW CredpEncodeSecret CryptAcquireContextU CryptBinaryToStringA CryptBinaryToStringW CryptCreateHash CryptDeriveKey CryptEncodeObject "
   "CryptExportPublicKeyInfo CryptGetDefaultProviderA CryptGetDefaultProviderW CryptGetHashParam CryptGetKeyParam CryptGetMessageCertificates CryptGetProvParam "
   "CryptImportPublicKeyInfoEx2 CryptMsgGetParam CryptObjectLocatorInitialize CryptRegisterOIDFunction CryptSIPGetSealedDigest CryptSIPGetSignedDataMsg "
   "CryptSIPPutSignedDataMsg CryptSignMessageWithKey CryptUpdateProtectedState CryptVerifyCertificateSignature D3DKMTShareObjects DDCCIGetVCPFeature DEVICECAPABILITIES "
   "DdeConnectList DdeQueryStringA DdeQueryStringW DefDriverProc DefFrameProcA DefFrameProcW DeletePrinterDriverExA DeletePrinterDriverExW DeviceCapabilities "
   "DeviceCapabilitiesA DeviceCapabilitiesW DevicePowerEnumDevices DispGetParam DlgDirListA DlgDirListComboBoxA DlgDirListComboBoxW DlgDirListW DragObject DrawMenuBarTemp "
   "DsAddressToSiteNamesExA DsAddressToSiteNamesExW DsDeregisterDnsHostRecordsA DsDeregisterDnsHostRecordsW DuplicateEncryptionInfoFile DuplicateEncryptionInfoFileExt "
   "DwmDefWindowProc DwmTetherTextContact EditWndProc EnableThreadProfiling EngMultiByteToUnicodeN EngMultiByteToWideChar EngPaint EngUnicodeToMultiByteN "
   "EngWideCharToMultiByte EnumEnhMetaFile EnumPrinterKeyA EnumPrinterKeyW EnumProcessModulesEx EnumResourceLanguagesA EnumResourceLanguagesW EnumResourceTypesExA "
   "EnumResourceTypesExW Escape EventAccessControl EventProviderEnabled EventSetInformation EventWrite EventWriteEndScenario EventWriteStartScenario ExtFloodFill "
   "ExtractIconEx ExtractIconResInfoA ExtractIconResInfoW FDSA_Initialize FONTOBJ_cGetGlyphs FillConsoleOutputCharacterW FindActCtxSectionGuid FindActCtxSectionGuidWorker "
   "FindActCtxSectionStringA FindActCtxSectionStringW FindActCtxSectionStringWWorker FindFirstFileNameTransactedW FindFirstStreamTransactedW FlatSB_SetScrollRange "
   "FlushPrinter FoldStringA FoldStringW ForceNexusLookupExW FtpFindFirstFileA FtpFindFirstFileW FtpOpenFileA FtpOpenFileW FtpPutFileA FtpPutFileEx FtpPutFileW "
   "GdiFullscreenControl GdiPlayEMF GdiPlayJournal GdiPlayPageEMF GdipAddPathEllipse GdipAddPathEllipseI GdipAddPathLine GdipAddPathLineI GdipAddPathRectangle "
   "GdipAddPathRectangleI GdipBeginContainer GdipBeginContainerI GdipBitmapLockBits GdipCreateCustomLineCap GdipCreateFont GdipCreatePath2 GdipCreatePath2I "
   "GdipDrawClosedCurve2 GdipDrawClosedCurve2I GdipDrawCurve2 GdipDrawCurve2I GdipEmfToWmfBits GdipFillPolygon GdipFillPolygonI GdipIsVisiblePathPoint GdipIsVisiblePathPointI "
   "GdipIsVisibleRegionPoint GdipIsVisibleRegionPointI GdipPathIterEnumerate GdipPathIterNextPathType GdipPathIterNextSubpath GdipPlayMetafileRecord "
   "GdipSetImageAttributesColorKeys GdipSetImageAttributesRemapTable GdipTransformPoints GdipTransformPointsI GetAltTabInfo GetAltTabInfoA GetAltTabInfoW "
   "GetAppContainerNamedObjectPath GetApplicationRecoveryCallback GetApplicationRecoveryCallbackWorker GetAppliedGPOListA GetAppliedGPOListW GetCharABCWidthsFloatI "
   "GetCharABCWidthsI GetCharWidthI GetCorePrinterDriversA GetCorePrinterDriversW GetCursorFrameInfo GetEventLogInformation GetFileSecurityA GetFileSecurityW "
   "GetFirmwareEnvironmentVariableExA GetFirmwareEnvironmentVariableExW GetFontData GetFontFileInfo GetFullPathNameTransactedA GetFullPathNameTransactedW GetGeoInfoA "
   "GetGeoInfoW GetGlyphIndicesA GetGlyphIndicesW GetInformationCodeAuthzLevelW GetInterfaceDnsSettings GetLabelsFromNamedHost GetMailslotInfo GetManagedApplications "
   "GetMouseMovePointsEx GetNamedPipeAttribute GetNetworkInformation GetOwnerModuleFromPidAndInfo GetPackageInfo GetPackagesByPackageFamily GetPrinterA GetPrinterW "
   "GetPrivateObjectSecurity GetPrivateProfileStructA GetPrivateProfileStructW GetProcessSessionFonts GetProfileStringW GetRawInputData GetRawPointerDeviceData "
   "GetStringBitmapA GetStringBitmapW GetStringScripts GetStringTypeExA GetStringTypeExW GetSystemCpuSetInformation GetTabbedTextExtentA GetTabbedTextExtentW GetTapePosition "
   "GetThemeBool GetThemeColor GetThemeEnumValue GetThemeInt GetThemeIntList GetThemePosition GetThemePropertyOrigin GetThemeRect GetThemeTextMetrics GetUILanguageInfo "
   "GetUserObjectInformationA GetUserObjectSecurity GetWinMetaFileBits GetWindowFeedbackSetting GopherOpenFileA GopherOpenFileW HasPolicyForegroundProcessingCompleted "
   "HeapQueryTagW HeapUsage HttpCheckDavCompliance HttpCheckDavComplianceA HttpCheckDavComplianceW HttpQueryInfoW HttpSendRequestA HttpSendRequestExA HttpSendRequestExW "
   "HttpSendRequestW HttpWebSocketQueryCloseStatus HttpWebSocketReceive IShellFolder_GetDisplayNameOf I_CryptAddSmartCardCertToStore I_CryptRegisterSmartCardStore "
   "I_NetLogonControl2 I_NetNameCompare I_NetPathCompare I_PFXImportCertStoreEx I_ScSetServiceBitsA I_ScSetServiceBitsW IdnToAscii IdnToNameprepUnicode IdnToUnicode "
   "ImageList_Copy ImageList_Create ImmCallImeConsoleIME ImmProcessKey InitializeEnclave InitializePointerDeviceInjection InitiateShutdownA InitiateShutdownW "
   "InitiateSystemShutdownA InitiateSystemShutdownW InputSpaceRegionFromPoint InstallPrinterDriverFromPackageA InstallPrinterDriverFromPackageW InternetCombineUrlA "
   "InternetCombineUrlW InternetDial InternetDialA InternetDialW InternetErrorDlg InternetGetCookieEx2 InternetSetCookieEx2 InternetSetCookieExA InternetSetCookieExW "
   "InternetSetFilePointer InternetSetOptionExA InternetSetOptionExW IsCalendarLeapDay IsNLSDefinedString K32EnumProcessModulesEx LoadIconWithScaleDown LoadRegTypeLib "
   "LoadStringBaseExW LookupPrivilegeDisplayNameA LookupPrivilegeDisplayNameW LpkUseGDIWidthCache LsaCreateTrustedDomainEx LsaEnumerateAccounts LsaEnumeratePrivileges "
   "LsaEnumerateTrustedDomains LsaEnumerateTrustedDomainsEx LsaLookupNames LsaLookupSids LsaQuerySecret LsaRemoveAccountRights LsaSetForestTrustInformation MBToWCSExt "
   "MapPointsByVisualIdentifier MapViewOfFileFromApp MenuWindowProcA MenuWindowProcW MessageBoxExA MessageBoxExW NetAccessSetInfo NetAddAlternateComputerName NetAuditWrite "
   "NetDfsAdd NetDfsAddFtRoot NetDfsAddRootTarget NetDfsGetClientInfo NetDfsGetInfo NetDfsRemoveFtRootForced NetDfsSetClientInfo NetDfsSetInfo NetEnumerateComputerNames "
   "NetGroupSetInfo NetGroupSetUsers NetLocalGroupAddMembers NetLocalGroupDelMembers NetLocalGroupSetInfo NetLocalGroupSetMembers NetMessageBufferSend "
   "NetRemoveAlternateComputerName NetRenameMachineInDomain NetReplExportDirSetInfo NetRplProfileSetInfo NetRplWkstaSetInfo NetServiceControl NetServiceInstall "
   "NetSessionGetInfo NetSetPrimaryComputerName NetShareSetInfo NetStatisticsGet NetUserSetGroups NetUserSetInfo NetValidateName NetValidatePasswordPolicy "
   "NetpAccessCheckAndAudit NetpAllocFtinfoEntry NetpCopyStringToBuffer NetpIsRemote NetpSmbCheck NetpwNameCanonicalize NhGetInterfaceDescriptionFromGuid "
   "NhGetInterfaceNameFromDeviceGuid NhGetInterfaceNameFromGuid NhpAllocateAndGetInterfaceInfoFromStack NlBindingSetAuthInfo NlsConvertIntegerToString NlsWriteEtwEvent "
   "NormalizeString NotifyCallbackData NotifyStableUnicastIpAddressTable NotifyUILanguageChange OleGetClipboardWithEnterpriseInfo OleLoadPicture OleLoadPictureFile "
   "OleSetMenuDescriptor PFXExportCertStoreEx PackageNameAndPublisherIdFromFamilyName ParseApplicationUserModelId ParseNetworkString PathMakeUniqueName PathRelativePathToA "
   "PathRelativePathToW PerfDecrementULongLongCounterValue PerfEnumerateCounterSetInstances PerfIncrementULongLongCounterValue PerfSetULongLongCounterValue "
   "PifMgr_GetProperties PifMgr_SetProperties PolyPatBlt PowerInformationWithPrivileges PowerReadACDefaultIndex PowerReadACValueIndex PowerReadDCDefaultIndex "
   "PowerReadDCValueIndex PowerReadValueUnitsSpecifier PowerRestoreACDefaultIndex PowerRestoreDCDefaultIndex PowerSettingRegisterNotificationEx PowerWriteACDefaultIndex "
   "PowerWriteACValueIndex PowerWriteDCDefaultIndex PowerWriteDCValueIndex PowerWriteValueUnitsSpecifier PrivacyGetZonePreferenceW Private1 PrivateCoInstall "
   "PrivateExtractIconExA PrivateExtractIconExW PrivilegedServiceAuditAlarmA PrivilegedServiceAuditAlarmW PropVariantChangeType PssDuplicateSnapshot PssWalkSnapshot "
   "QueryPathOfRegTypeLib QueryServiceConfig2A QueryServiceConfig2W QueryServiceObjectSecurity QueryServiceStatusEx QuerySourceCreateFromKey QueryUserCounters "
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
   "WSAAsyncGetHostByName WSAAsyncGetProtoByName WSAAsyncGetProtoByNumber WSAGetOverlappedResult WSAStringToAddressA WSAStringToAddressW WSAWaitForMultipleEvents "
   "WSCEnumProtocolsEx WSCInstallNameSpace WSCInstallProvider WSCUpdateProvider WTSEnumerateProcessesA WTSEnumerateProcessesW WTSEnumerateServersA WTSEnumerateServersW "
   "WTSEnumerateSessionsA WTSEnumerateSessionsExA WTSEnumerateSessionsExW WTSEnumerateSessionsW WTSQuerySessionInformationA WTSQuerySessionInformationW WTSQueryUserConfigA "
   "WTSQueryUserConfigW WTSSetSessionInformationA WTSSetSessionInformationW WTSSetUserConfigA WTSSetUserConfigW WTSVirtualChannelRead WahCompleteRequest "
   "WdtpInterfacePointer_UserMarshal WdtpInterfacePointer_UserSize WerpNotifyLoadStringResourceEx WinHttpOpen WinHttpSetTimeouts WinHttpWebSocketQueryCloseStatus "
   "WinHttpWebSocketReceive WmiNotificationRegistrationA WmiNotificationRegistrationW WmiQuerySingleInstanceMultipleA WmiQuerySingleInstanceMultipleW WmiSetSingleInstanceA "
   "WmiSetSingleInstanceW WriteConsoleOutputA WriteConsoleOutputAttribute WriteConsoleOutputCharacterA WriteConsoleOutputCharacterW WriteConsoleOutputW WriteFileEx "
   "WriteFileGather WritePrivateProfileStructA WritePrivateProfileStructW WriteProcessMemory aux32Message joy32Message mci32Message mid32Message midiInOpen midiOutOpen "
   "mixerOpen mod32Message mouse_event mxd32Message pSetupInfGetDigitalSignatureInfo pSetupOpenAndMapFileForRead pSetupSetArrayToMultiSzValue pSetupStringTableAddStringEx "
   "pSetupStringTableEnum pSetupStringTableLookUpStringEx tid32Message timeSetEvent wid32Message wod32Message "},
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
   "CryptSetOIDFunctionValue CryptSignMessage CryptStringToBinaryA CryptStringToBinaryW CryptUnprotectData CryptVerifyMessageHash CryptVerifyMessageSignature "
   "D3DKMTNetDispGetNextChunkInfo DdeCreateDataHandle DocumentEvent DrawCaptionTempA DrawCaptionTempW DrawThemeIcon DriverCallback DriverStoreFindDriverPackageA "
   "DriverStoreFindDriverPackageW DsGetDcOpenA DsGetDcOpenW ElfReadEventLogA ElfReadEventLogW EngAlphaBlend EngFillPath EnumPrintProcessorDatatypesA "
   "EnumPrintProcessorDatatypesW EnumPrintProcessorsA EnumPrintProcessorsW EnumPrinterDriversA EnumPrinterDriversW EnumPrintersA EnumPrintersW EnumResourceLanguagesExA "
   "EnumResourceLanguagesExW EventWriteTransfer FindFirstFileTransactedA FindFirstFileTransactedW FindNLSString FindPackagesByPackageFamily FtpGetFileA FtpGetFileEx "
   "FtpGetFileW GdiPlayScript GdipAddPathArc GdipAddPathArcI GdipAddPathPie GdipAddPathPieI GdipCloneBitmapArea GdipCloneBitmapAreaI GdipCreateLineBrushFromRectWithAngle "
   "GdipCreateLineBrushFromRectWithAngleI GdipCreateMatrix2 GdipCreateTexture2 GdipCreateTexture2I GdipCreateTextureIA GdipCreateTextureIAI GdipDrawCurve3 GdipDrawCurve3I "
   "GdipDrawString GdipEnumerateMetafileDestPoints GdipEnumerateMetafileDestPointsI GdipIsVisibleRegionRect GdipIsVisibleRegionRectI GdipRecordMetafileFileName "
   "GdipRecordMetafileFileNameI GdipRecordMetafileStream GdipRecordMetafileStreamI GdipSetMatrixElements GetBestRoute2 GetCalendarInfoEx GetClassFileOrMime "
   "GetDateFormatAWorker GetDateFormatEx GetDateFormatWWorker GetFileMUIPath GetFileNameFromBrowse GetGlyphOutline GetGlyphOutlineA GetGlyphOutlineW GetGlyphOutlineWow "
   "GetNameInfoW GetNamedPipeHandleStateW GetPrinterDataExA GetPrinterDataExW GetPrinterDriver2A GetPrinterDriver2W GetPrinterDriverPackagePathA GetPrinterDriverPackagePathW "
   "GetTextExtentExPointI GetTextExtentExPointW GetTextExtentExPointWPri GetThemeMargins GetThemePartSize GetThemeStream GetThreadWaitChain GetTimeFormatAWorker "
   "GetUrlCacheEntryBinaryBlob GetUrlCacheEntryInfoExA GetUrlCacheEntryInfoExW GetUrlCacheGroupAttributeA GetUrlCacheGroupAttributeW GopherCreateLocatorA GopherCreateLocatorW "
   "IShellFolder_ParseDisplayName IUnknown_QueryServiceExec I_CertProtectFunction I_DsUpdateReadOnlyServerDnsRecords I_NetDatabaseRedo I_NetDfsCreateLocalPartition "
   "I_NetLogonGetDomainInfo I_NetPathCanonicalize I_NetServerAuthenticate2 I_NetServerPasswordGet I_NetServerPasswordSet I_NetServerPasswordSet2 ImageList_LoadImage "
   "ImageList_LoadImageA ImageList_LoadImageW InitializeInputDeviceInjection InternalGetIPPhysicalInterfaceForDestination LookupAccountNameA LookupAccountNameW "
   "LookupAccountSidA LookupAccountSidW LookupSecurityDescriptorPartsA LookupSecurityDescriptorPartsW LpkGetCharacterPlacement LsaCallAuthenticationPackage "
   "MSChapSrvChangePassword MSChapSrvChangePassword2 MapViewOfFileExNuma MapVisualRelativePoints MayExecForward MenuHelp NamedEscape NetConfigSet NetDfsManagerGetConfigInfo "
   "NetGroupEnum NetLocalGroupEnum NetMessageNameEnum NetQueryDisplayInformation NetReplExportDirEnum NetReplImportDirEnum NetRplAdapterEnum NetRplBootEnum NetRplVendorEnum "
   "NetServerAliasEnum NetServerDiskEnum NetServerTransportEnum NetServiceEnum NetShareEnum NetShareEnumSticky NetUseEnum NetUserGetGroups NetWkstaTransportEnum "
   "NetWkstaUserEnum NetpAccessCheckAndAuditEx NetpParmsSetUserProperty OleConvertIStorageToOLESTREAMEx OleConvertOLESTREAMToIStorageEx OleCreate OleCreateFromData "
   "OleCreateLink OleCreateLinkFromData OleCreateLinkToFile OleCreateStaticFromData PerfQueryCounterSetRegistrationInfo PerfRegQueryValue PowerEnumerate PowerReadACValue "
   "PowerReadACValueIndexEx PowerReadDCValue PowerReadDCValueIndexEx PowerReadPossibleValue PowerWritePossibleValue ProcessSocketNotifications PropMgrClient_LookupProp "
   "QueryActCtxSettingsW QueryActCtxSettingsWWorker QueryActCtxW QueryActCtxWWorker RIMReadInput ReadEventLogA ReadEventLogW RegLoadMUIStringA RegLoadMUIStringW "
   "RegOpenKeyTransactedA RegOpenKeyTransactedW RemoteRegEnumValueWrapper SHEnumValueA SHEnumValueW SHInvokeCommandOnContextMenuEx SHInvokeCommandWithFlagsAndSite "
   "SHMessageBoxCheckExW SHOpenPropSheetW SHQueueUserWorkItem SHRegGetValueA SHRegGetValueW ScriptGetFontLanguageTags ScrollDC SetNamedSecurityInfoA SetUrlCacheEntryGroup "
   "SetUrlCacheEntryGroupA SetUrlCacheEntryGroupW SetWinEventHook SetWindowCompositionTransition SetupAddSectionToDiskSpaceListA SetupAddSectionToDiskSpaceListW "
   "SetupAddToDiskSpaceListA SetupAddToDiskSpaceListW SetupDiCreateDevRegKeyA SetupDiCreateDevRegKeyW SetupDiCreateDeviceInfoA SetupDiCreateDeviceInfoW SetupDiDrawMiniIcon "
   "SetupDiGetClassDevsExA SetupDiGetClassDevsExW SetupDiGetClassPropertyKeysExW SetupDiGetClassPropertyW SetupDiGetDeviceRegistryPropertyA SetupDiGetDeviceRegistryPropertyW "
   "SetupDiInstallClassExA SetupDiInstallClassExW SetupDiSetDeviceInterfacePropertyW SetupDiSetDevicePropertyW SetupGetFileCompressionInfoExA SetupGetFileCompressionInfoExW "
   "SetupGetLineTextA SetupGetLineTextW SetupGetSourceFileLocationA SetupGetSourceFileLocationW SetupInstallServicesFromInfSectionExA SetupInstallServicesFromInfSectionExW "
   "SetupQueryFileLogA SetupQueryFileLogW SetupRemoveSectionFromDiskSpaceListA SetupRemoveSectionFromDiskSpaceListW SspiPrepareForCredWrite StgConvertVariantToProperty "
   "TransactNamedPipe UTRegister UpdateAppContainerProfile UploadPrinterDriverPackageA UploadPrinterDriverPackageW UrlCacheFindFirstEntry VarFormatCurrency VarFormatNumber "
   "VarFormatPercent VarTokenizeFormatString WNetAddConnection4A WNetAddConnection4W WOW32DriverCallback WOWShellExecute WSAAsyncGetHostByAddr WSAConnect WSARecv WSASend "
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

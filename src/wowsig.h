/* written by tools/dev/mkwow.py from the MinGW-w64 headers: how 32-bit programs call Windows functions (wow.c). Do not edit. */
static const u8 wow_pool[]={
  0,1,1,7,1,0,2,4,2,1,2,2,0,1,9,3,3,3,3,1,1,2,2,2,0,0,1,2,0,1,1,2,0,1,2,2,2,0,1,4,2,2,2,2,0,1,4,2,2,1,2,0,1,3,7,40,2,6,0,0,
  1,7,44,0,0,3,2,2,1,0,0,3,1,1,7,5,0,0,2,2,1,0,1,4,2,1,2,2,0,1,1,1,0,0,4,2,1,2,1,0,0,3,2,1,1,0,2,3,1,2,2,0,0,4,1,1,7,5,1,1,
  1,1,7,78,1,0,1,2,1,0,0,1,0,5,2,2,2,1,2,1,1,0,0,0,3,2,1,2,1,1,2,2,2,1,1,3,2,2,2,1,0,1,1,0,0,1,7,0,0,1,4,2,1,1,2,0,1,5,2,1,
  1,1,2,0,2,2,1,9,0,0,1,6,2,1,2,1,2,2,0,1,3,2,1,1,0,1,4,2,1,1,1,0,1,5,2,1,1,1,1,0,1,11,2,1,1,1,1,1,1,1,1,1,6,0,1,11,2,1,1,1,
  1,2,1,1,1,1,1,0,1,9,2,1,1,1,1,1,1,1,1,0,1,0,0,2,2,2,2,0,1,2,2,1,0,1,4,2,2,1,1,0,1,2,1,1,0,2,2,2,7,2,0,1,9,2,1,1,1,1,2,1,
  1,1,0,2,1,2,0,0,2,7,3,2,0,0,2,7,4,2,0,2,5,9,1,2,1,2,2,0,1,2,2,7,5,0,1,3,2,2,2,0,2,2,2,3,0,1,1,7,6,0,1,1,7,7,0,1,5,2,2,1,
  2,6,0,1,6,2,2,1,7,8,1,7,9,0,0,0,0,1,5,2,1,2,2,6,0,1,1,6,0,1,9,2,1,7,10,2,1,1,2,1,2,0,1,8,2,1,1,2,1,1,2,1,0,1,4,2,2,2,1,0,
  6,2,2,2,0,1,6,1,1,2,1,2,1,0,1,9,2,1,2,1,2,1,2,2,2,0,1,5,2,1,2,1,1,0,1,2,1,2,0,1,2,2,6,0,1,4,2,1,6,2,0,2,2,2,1,0,1,3,2,2,
  1,0,1,6,2,2,9,2,2,2,1,0,2,5,2,1,1,1,1,0,1,3,1,2,2,0,2,5,1,1,1,1,2,0,2,1,8,11,0,2,1,8,12,0,2,3,2,1,1,0,2,4,2,2,2,2,0,2,6,2,
  2,1,6,2,1,0,2,6,2,2,1,2,2,1,0,2,6,2,2,2,1,1,7,13,0,2,5,2,2,2,9,1,2,0,1,2,2,7,13,0,2,4,1,1,1,1,0,2,4,7,13,1,1,2,0,2,4,7,13,2,
  1,1,0,2,3,2,9,3,2,0,2,5,2,2,1,9,3,2,0,2,7,2,1,1,7,13,1,1,2,0,2,6,2,7,13,1,1,1,2,0,2,14,1,1,1,1,1,1,1,1,1,1,1,1,1,2,0,2,2,1,
  1,0,2,7,2,1,1,1,1,2,2,0,2,4,2,1,1,1,0,2,7,2,1,1,1,1,1,1,0,2,1,7,14,0,2,4,2,2,2,1,0,2,2,7,13,2,0,2,0,0,2,3,7,13,1,2,0,2,8,2,
  1,1,1,1,1,1,7,13,0,2,3,1,1,1,0,1,4,6,6,7,13,1,0,1,10,2,2,7,13,7,13,1,1,2,2,7,15,7,16,0,1,11,2,2,2,7,13,7,13,1,1,2,2,7,17,7,16,0,1,10,
  2,2,7,13,7,13,1,1,2,2,7,17,7,16,0,2,7,2,7,13,2,9,4,2,1,2,0,2,8,2,7,13,2,9,4,2,1,2,2,0,1,9,2,1,1,7,18,1,2,1,7,18,6,0,2,6,1,1,1,1,
  1,1,0,2,6,7,13,1,1,2,1,1,0,2,1,1,0,2,6,7,13,2,9,4,2,1,2,0,1,4,1,2,2,2,0,2,12,1,2,2,1,1,1,1,1,2,2,2,2,0,2,4,2,1,1,7,13,0,1,5,
  6,2,2,1,1,0,1,5,2,1,1,2,2,0,1,3,2,1,2,0,1,7,2,1,1,2,2,2,2,0,0,1,7,19,0,1,8,2,1,2,1,2,1,2,7,5,0,2,1,8,20,0,1,9,2,1,1,2,1,1,
  1,2,1,0,1,5,2,2,1,2,1,0,1,6,2,2,1,2,1,2,0,1,7,2,2,2,6,1,1,1,0,1,3,2,1,6,0,1,6,2,1,7,13,1,1,6,0,1,2,2,8,2,0,1,3,2,9,5,2,0,
  1,4,2,1,2,1,0,1,4,2,2,9,6,2,0,1,4,2,2,9,7,2,0,1,5,2,2,9,7,2,1,0,1,2,9,4,1,0,1,3,9,5,1,2,0,0,1,1,0,2,5,1,1,8,12,1,2,0,1,8,
  2,1,1,1,2,2,1,2,0,2,3,2,2,2,0,2,3,2,2,1,0,1,5,2,1,6,6,1,0,2,6,2,1,2,1,2,1,0,1,1,7,21,0,1,1,9,3,0,1,7,1,2,1,1,2,1,6,0,1,5,
  2,2,2,1,1,0,0,1,7,22,0,1,5,1,1,2,7,23,2,0,1,4,2,2,8,22,6,0,1,6,2,2,1,1,7,24,1,0,1,3,2,2,7,25,0,1,3,2,2,7,26,0,1,3,2,2,7,27,0,1,
  3,2,2,7,28,0,1,3,1,2,1,1,2,0,0,0,2,6,6,0,1,7,2,2,1,1,2,2,1,0,1,6,1,1,2,2,2,1,0,1,5,2,2,2,2,2,0,1,3,2,7,3,2,0,1,4,2,1,2,6,
  0,1,2,2,7,14,0,1,2,1,6,0,1,5,2,1,2,1,2,0,1,4,1,1,2,1,0,1,3,1,7,29,2,0,1,4,2,1,1,7,30,0,1,4,2,1,1,7,31,0,1,4,7,20,2,1,1,0,1,3,
  1,2,6,0,1,7,2,2,2,2,2,2,1,0,1,8,2,1,1,6,6,6,6,6,0,0,1,7,32,0,1,1,7,33,0,1,1,7,34,0,1,3,2,1,7,35,0,1,4,2,7,5,2,1,0,1,5,2,7,5,
  2,1,1,0,1,6,2,2,2,2,1,2,0,1,3,2,6,6,0,1,4,2,6,6,2,0,1,5,1,1,1,1,2,0,1,5,2,2,2,2,1,0,1,5,2,2,6,6,1,0,1,6,2,7,36,1,2,1,1,0,
  1,4,2,2,6,2,0,1,3,2,6,2,0,0,1,7,15,0,0,1,7,17,0,1,5,1,1,2,1,2,0,1,4,1,2,1,2,0,1,7,2,2,1,1,2,2,2,0,3,0,0,1,8,2,2,1,2,2,2,2,
  1,0,2,2,1,2,0,0,1,7,37,0,1,6,2,2,1,2,1,1,0,2,3,2,1,2,0,1,2,2,7,38,0,1,5,2,1,2,2,2,0,1,8,2,1,2,1,7,39,2,1,1,0,2,5,1,1,1,1,1,
  0,2,4,1,2,2,2,0,1,4,7,40,1,2,6,0,1,3,7,40,1,2,0,1,4,7,40,9,8,2,6,0,0,1,7,40,0,0,1,7,41,0,1,2,7,19,1,0,1,3,7,19,1,1,0,1,4,2,1,1,
  6,0,1,4,2,1,1,8,30,0,1,4,2,1,1,8,31,0,3,3,2,3,3,0,2,2,2,7,42,0,2,4,2,7,42,7,42,1,0,2,5,2,1,2,2,1,0,2,6,2,2,2,1,1,2,0,1,2,2,7,
  20,0,1,4,2,6,1,2,0,1,5,2,6,1,2,1,0,1,3,2,7,43,1,0,1,4,1,2,1,1,0,2,6,2,2,1,1,1,1,0,1,6,2,1,1,1,1,7,5,0,2,5,2,1,1,1,2,0,2,6,
  2,1,1,1,2,2,0,1,3,1,1,2,0,1,1,8,45,0,2,2,3,1,0,1,5,2,2,9,2,2,1,0,1,6,2,1,1,1,1,1,0,1,5,1,15,1,1,1,0,1,3,1,1,1,0,1,5,1,9,10,
  2,1,6,0,1,6,2,7,46,1,2,2,2,0,1,5,2,7,47,2,1,1,0,2,3,1,1,2,0,1,5,7,20,2,1,1,1,0,1,6,2,2,1,2,2,2,0,1,4,2,1,2,7,5,0,1,4,1,1,2,
  2,0,1,4,2,2,7,48,1,0,1,8,2,1,1,1,6,2,1,1,0,1,2,2,7,49,0,1,2,2,7,50,0,1,2,2,3,0,1,6,1,2,2,2,2,2,0,1,3,9,3,2,2,0,0,4,1,1,1,15,
  0,0,3,7,51,2,1,0,1,5,2,2,1,2,2,0,1,5,2,2,1,2,7,5,0,1,5,2,2,1,7,5,9,11,0,1,3,2,2,6,0,1,9,2,2,1,2,1,1,7,13,6,2,0,1,8,2,1,2,2,
  2,2,2,2,0,1,7,2,2,2,1,2,2,2,0,1,5,2,1,1,2,1,0,1,5,2,2,1,1,6,0,1,12,2,2,2,2,2,2,2,2,2,2,2,2,0,1,6,2,2,2,2,2,2,0,1,6,2,2,2,
  1,2,1,0,1,6,2,2,1,1,2,1,0,1,1,8,25,0,1,1,8,26,0,1,1,8,27,0,1,1,8,28,0,1,6,6,2,9,12,2,1,1,0,1,6,2,2,2,1,2,2,0,1,7,2,1,1,1,1,1,
  1,0,0,1,7,52,0,0,3,2,2,2,0,0,2,7,52,2,0,2,2,2,6,0,0,2,1,2,0,2,2,1,7,53,0,2,1,7,54,0,2,1,7,55,0,0,4,1,1,2,2,0,1,3,2,2,8,13,0,1,
  4,2,2,2,6,0,1,1,7,56,0,1,1,7,57,0,2,5,2,1,7,58,1,1,0,2,5,2,1,7,59,1,1,0,1,5,2,1,2,1,6,0,1,3,1,1,7,60,0,1,5,2,2,2,1,2,0,1,6,2,
  2,2,1,2,6,0,2,5,2,1,1,2,2,0,2,7,2,1,2,2,1,1,6,0,1,2,9,14,1,0,1,12,2,1,1,1,1,1,1,1,1,2,2,1,0,1,4,1,7,61,2,6,0,1,4,1,7,62,2,6,
  0,1,4,2,3,2,1,0,1,2,2,8,63,0,2,4,2,2,1,9,15,0,2,1,9,0,0,1,6,2,2,1,9,16,2,1,0,1,7,2,2,1,9,16,2,7,64,1,0,1,7,2,2,1,1,1,1,1,0,2,
  4,1,9,17,2,1,0,1,3,2,1,7,65,0,1,5,2,7,65,2,1,7,66,0,2,6,2,2,2,2,2,1,0,1,1,7,67,0,1,1,7,68,0,1,2,1,7,69,0,1,2,8,70,2,0,1,2,1,7,71,
  0,1,3,7,41,7,19,1,0,1,4,7,41,7,0,1,1,0,1,13,2,1,1,1,1,1,1,1,1,2,2,1,1,0,1,2,6,2,0,1,5,1,1,2,1,1,0,1,6,1,1,2,2,1,2,0,1,6,1,1,
  2,2,1,1,0,1,7,1,1,2,2,1,1,2,0,1,1,7,72,0,1,7,2,1,1,1,1,2,2,0,1,6,2,1,1,1,2,2,0,1,3,2,2,7,20,0,1,1,8,20,0,1,1,7,0,0,1,1,7,19,
  0,1,5,2,1,1,1,7,5,0,1,7,2,1,2,2,2,2,6,0,1,1,7,73,0,0,1,7,73,0,3,3,3,1,1,0,1,3,2,1,3,0,2,4,2,2,1,1,0,2,7,2,2,2,1,1,7,74,1,0,
  2,5,2,2,2,1,1,0,2,3,2,7,75,2,0,2,4,2,2,7,75,2,0,1,9,2,1,2,1,2,1,2,7,5,9,18,0,2,6,1,1,1,2,1,1,0,1,2,1,7,76,0,1,4,1,15,1,1,0,1,
  8,1,1,2,1,2,1,2,2,0,2,1,3,0,1,2,2,7,77,1,14,1,1,1,14,0,1,1,1,1,1,6,0,1,0,1,9,19,1,1,5,3,14,2,7,79,12,1,1,5,3,14,2,7,79,13,1,1,7,3,
  2,2,2,2,7,79,12,1,1,7,3,2,2,2,2,7,79,13,1,1,6,3,2,2,2,7,79,12,1,1,6,3,2,2,2,7,79,13,1,3,1,3,1,1,2,2,1,1,2,2,2,2,1,2,3,2,2,2,1,0,
  3,2,2,1,1,3,1,2,1,2,3,9,20,1,2,0,2,6,2,1,9,4,2,1,2,1,1,1,2,1,5,1,5,1,1,2,1,1,1,1,2,1,3,1,1,3,2,1,1,1,5,2,5,5,1,4,2,4,4,1,
  2,2,1,2,1,1,1,9,21,1,2,1,2,1,1,1,5,1,5,2,1,1,1,5,2,3,3,1,1,3,6,6,2,1,1,1,7,80,1,1,1,4,1,14,2,1,2,1,1,1,14,1,3,1,1,1,1,2,1,14,
  1,2,4,2,2,2,14,1,0,1,7,79,1,1,3,14,1,1,1,1,3,14,3,1,1,14,3,2,2,1,1,1,2,1,2,1,3,1,14,1,2,1,1,1,1,1,6,1,1,4,6,2,2,1,1,2,2,2,1,1,
  2,3,1,2,1,1,2,3,3,2,1,1,1,4,3,2,2,1,1,0,2,6,6,1,1,2,6,6,1,1,3,1,1,7,79,1,1,4,1,2,2,1,1,0,1,14,1,1,3,1,1,1,1,3,3,1,3,1,1,1,
  6,6,2,2,2,2,7,79,1,2,1,9,23,1,1,3,1,2,1,1,1,2,7,80,9,23,0,0,1,9,24,1,5,2,5,1,1,2,1,9,22,1,1,4,2,2,2,10,1,1,4,2,2,2,11,1,1,4,2,1,
  1,1,1,1,5,2,2,1,1,1,1,1,3,2,2,7,79,1,5,3,2,6,7,79,1,3,3,2,6,1,1,1,2,1,7,79,1,1,2,2,12,1,1,2,2,13,1,1,4,2,2,2,12,1,1,4,2,2,2,13,
  1,1,3,2,2,1,1,2,3,2,1,2,1,2,4,2,2,2,7,79,1,14,2,2,2,1,1,3,6,2,2,1,14,3,2,2,14,1,1,4,6,2,2,14,1,1,4,6,2,2,2,1,5,1,2,1,4,1,4,1,
  2,5,2,2,2,2,9,25,1,3,2,1,1,1,1,2,14,2,1,2,3,2,1,14,1,5,3,5,5,5,1,4,3,4,4,4,1,1,3,14,2,10,1,1,2,2,14,0,0,1,7,81,1,5,2,5,2,1,4,2,
  4,2,1,1,3,14,2,11,0,1,4,2,2,8,81,6,1,4,2,4,1,1,3,1,5,1,3,1,4,1,2,4,2,2,2,2,1,2,4,2,6,2,2,1,1,5,6,2,2,2,2,1,1,4,2,2,2,2,1,1,
  2,2,10,1,0,4,2,2,2,9,25,1,0,5,2,2,2,9,26,2,0,1,6,2,2,1,1,2,2,0,1,5,1,7,77,7,77,7,77,2,1,0,2,14,2,1,1,4,14,2,1,2,1,2,2,1,9,27,1,1,
  3,2,2,10,1,5,2,2,6,1,4,2,2,6,1,2,3,2,2,6,1,1,3,2,6,1,1,1,3,2,2,11,1,1,3,14,2,12,1,1,3,14,2,13,1,1,3,2,2,12,0,1,6,6,1,2,2,2,1,1,
  1,2,2,11,0,1,3,2,2,12,0,1,3,2,2,13,
};
static const struct { const char *name; u16 sig; } wow_sigs[]={      /* sorted */
  {"AcquireSRWLockExclusive",163},{"AcquireSRWLockShared",163},{"AddAccessAllowedAce",168},{"AddAccessAllowedAceEx",175},{"AddAccessDeniedAce",168},
  {"AddAccessDeniedAceEx",175},{"AddMandatoryAce",175},{"AddVectoredContinueHandler",183},{"AddVectoredExceptionHandler",183},{"AdjustTokenPrivileges",189},
  {"AdjustWindowRect",198},{"AdjustWindowRectEx",204},{"AdjustWindowRectExForDpi",211},{"AllocateAndInitializeSid",219},{"AlphaBlend",233},{"AppendMenuA",81},
  {"AppendMenuW",81},{"Arc",247},{"AreDpiAwarenessContextsEqual",32},{"AreFileApisANSI",259},{"AssignProcessToJobObject",32},{"AttachConsole",88},
  {"AvRevertMmThreadCharacteristics",28},{"AvSetMmThreadCharacteristicsA",262},{"AvSetMmThreadCharacteristicsW",262},{"AvSetMmThreadPriority",267},
  {"BCryptGenRandom",272},{"Beep",279},{"BeginPaint",284},{"BitBlt",290},{"BrandingFormatString",302},{"BuildTrusteeWithNameW",306},{"BuildTrusteeWithSidA",312},
  {"BuildTrusteeWithSidW",306},{"CLSIDFromString",32},{"CallNextHookEx",5},{"CallWindowProcA",318},{"CallWindowProcW",318},{"CancelIo",28},{"CancelIoEx",327},
  {"CancelMibChangeNotify2",28},{"CancelSynchronousIo",28},{"CancelWaitableTimer",28},{"ChangeWindowMessageFilterEx",168},{"CharLowerA",302},{"CharLowerW",302},
  {"CharNextA",302},{"CharNextW",302},{"CharPrevA",262},{"CharPrevW",262},{"CharUpperA",302},{"CharUpperBuffW",267},{"CharUpperW",302},{"CheckDlgButton",198},
  {"CheckMenuItem",198},{"CheckMenuRadioItem",211},{"CheckRadioButton",204},{"CheckTokenMembership",333},{"ChildWindowFromPoint",339},{"ChooseColorA",344},
  {"ChooseFontA",349},{"ChoosePixelFormat",32},{"Chord",247},{"ClearCommBreak",28},{"ClientToScreen",32},{"ClipCursor",28},{"CloseClipboard",259},
  {"CloseDesktop",28},{"CloseHandle",28},{"CloseWindowStation",28},{"CoCreateGuid",28},{"CoCreateInstance",354},{"CoCreateInstanceEx",362},
  {"CoDecrementMTAUsage",28},{"CoFreeUnusedLibraries",373},{"CoGetApartmentType",32},{"CoGetClassObject",376},{"CoIncrementMTAUsage",384},{"CoInitialize",28},
  {"CoInitializeEx",267},{"CoInitializeSecurity",388},{"CoSetProxyBlanket",401},{"CoTaskMemAlloc",302},{"CoTaskMemFree",24},{"CoTaskMemRealloc",262},
  {"CoUninitialize",373},{"CombineRgn",412},{"CommandLineToArgvW",419},{"CompareFileTime",32},{"CompareStringA",424},{"CompareStringEx",433},
  {"CompareStringOrdinal",445},{"CompareStringW",424},{"ConnectNamedPipe",327},{"ConvertFiberToThread",259},{"ConvertInterfaceIndexToLuid",453},
  {"ConvertInterfaceLuidToGuid",32},{"ConvertSidToStringSidA",458},{"ConvertSidToStringSidW",458},{"ConvertStringSecurityDescriptorToSecurityDescriptorA",463},
  {"ConvertStringSecurityDescriptorToSecurityDescriptorW",463},{"ConvertStringSidToSidA",458},{"ConvertStringSidToSidW",458},{"ConvertThreadToFiber",302},
  {"ConvertThreadToFiberEx",470},{"CopyAcceleratorTableA",475},{"CopyAcceleratorTableW",475},{"CopyFileA",475},{"CopyFileExA",481},{"CopyFileExW",481},
  {"CopyFileW",475},{"CopyIcon",302},{"CopyImage",491},{"CopyRect",32},{"CopySid",499},{"CreateAcceleratorTableA",470},{"CreateAcceleratorTableW",470},
  {"CreateBitmap",505},{"CreateBitmapIndirect",513},{"CreateBrushIndirect",518},{"CreateCaret",272},{"CreateCompatibleBitmap",523},{"CreateCompatibleDC",302},
  {"CreateDCA",529},{"CreateDCW",529},{"CreateDIBSection",536},{"CreateDIBitmap",545},{"CreateDesktopW",554},{"CreateDialogIndirectParamA",564},
  {"CreateDialogIndirectParamW",564},{"CreateDialogParamA",564},{"CreateDialogParamW",564},{"CreateDirectoryA",573},{"CreateDirectoryW",573},
  {"CreateEllipticRgn",579},{"CreateEllipticRgnIndirect",302},{"CreateEventA",586},{"CreateEventExA",594},{"CreateEventExW",594},{"CreateEventW",586},
  {"CreateFiber",602},{"CreateFiberEx",609},{"CreateFileA",618},{"CreateFileMappingA",629},{"CreateFileMappingW",629},{"CreateFileW",618},{"CreateFontA",639},
  {"CreateFontIndirectA",302},{"CreateFontIndirectW",302},{"CreateFontW",639},{"CreateHatchBrush",656},{"CreateICA",529},{"CreateICW",529},{"CreateIcon",661},
  {"CreateIconFromResource",671},{"CreateIconFromResourceEx",678},{"CreateIconIndirect",688},{"CreateIoCompletionPort",693},{"CreateJobObjectA",700},
  {"CreateJobObjectW",700},{"CreateMenu",706},{"CreateMutexA",709},{"CreateMutexExA",594},{"CreateMutexExW",594},{"CreateMutexW",709},{"CreateNamedPipeA",716},
  {"CreateNamedPipeW",716},{"CreatePalette",302},{"CreatePatternBrush",302},{"CreatePen",728},{"CreatePenIndirect",302},{"CreatePipe",734},
  {"CreatePolygonRgn",523},{"CreatePopupMenu",706},{"CreateProcessA",742},{"CreateProcessAsUserW",759},{"CreateProcessW",777},{"CreateRectRgn",579},
  {"CreateRectRgnIndirect",302},{"CreateRemoteThread",794},{"CreateRemoteThreadEx",806},{"CreateRestrictedToken",819},{"CreateRoundRectRgn",833},
  {"CreateSemaphoreA",586},{"CreateSemaphoreExW",842},{"CreateSemaphoreW",586},{"CreateSolidBrush",852},{"CreateSymbolicLinkW",475},{"CreateThread",856},
  {"CreateToolhelp32Snapshot",656},{"CreateWaitableTimerA",709},{"CreateWaitableTimerExA",594},{"CreateWaitableTimerExW",594},{"CreateWaitableTimerW",709},
  {"CreateWellKnownSid",867},{"CreateWindowExA",874},{"CreateWindowExW",874},{"CreateWindowStationW",889},{"CryptAcquireContextA",897},
  {"CryptAcquireContextW",897},{"CryptBinaryToStringA",905},{"CryptBinaryToStringW",905},{"CryptGenRandom",913},{"CryptReleaseContext",267},
  {"CryptStringToBinaryA",919},{"CryptStringToBinaryW",919},{"DebugBreak",373},{"DecodePointer",302},{"DefDlgProcA",5},{"DefDlgProcW",5},{"DefWindowProcA",5},
  {"DefWindowProcW",5},{"DeleteCriticalSection",929},{"DeleteDC",28},{"DeleteFiber",24},{"DeleteFileA",28},{"DeleteFileW",28},{"DeleteMenu",198},
  {"DeleteObject",28},{"DeleteProcThreadAttributeList",24},{"DescribePixelFormat",168},{"DestroyAcceleratorTable",28},{"DestroyCaret",259},{"DestroyIcon",28},
  {"DestroyMenu",28},{"DestroyWindow",28},{"DeviceIoControl",934},{"DialogBoxIndirectParamA",564},{"DialogBoxIndirectParamW",564},{"DialogBoxParamA",564},
  {"DialogBoxParamW",564},{"DisableThreadLibraryCalls",28},{"DiscardVirtualMemory",32},{"DisconnectNamedPipe",28},{"DispatchMessageA",946},
  {"DispatchMessageW",946},{"DisplayConfigGetDeviceInfo",28},{"DrawEdge",272},{"DrawFocusRect",32},{"DrawIcon",168},{"DrawIconEx",951},{"DrawMenuBar",28},
  {"DrawTextA",963},{"DrawTextExA",971},{"DrawTextExW",971},{"DrawTextW",963},{"DuplicateHandle",980},{"DuplicateIcon",262},{"DuplicateToken",990},
  {"DuplicateTokenEx",996},{"Ellipse",211},{"EmptyClipboard",259},{"EnableMenuItem",198},{"EnableWindow",267},{"EncodePointer",302},{"EndDialog",32},
  {"EndPaint",1006},{"EnterCriticalSection",929},{"EnumChildWindows",1012},{"EnumDisplayDevicesA",1019},{"EnumDisplayDevicesW",1019},{"EnumDisplayMonitors",1026},
  {"EnumDisplaySettingsA",913},{"EnumDisplaySettingsExW",1019},{"EnumDisplaySettingsW",913},{"EnumDynamicTimeZoneInformation",453},{"EnumFontFamiliesA",1034},
  {"EnumFontFamiliesExA",1042},{"EnumFontFamiliesExW",1042},{"EnumFontFamiliesW",1034},{"EnumProcesses",913},{"EnumSystemLocalesW",1051},
  {"EnumUILanguagesW",1057},{"EqualPrefixSid",32},{"EqualRect",32},{"EqualRgn",32},{"EqualSid",32},{"ExcludeClipRect",211},{"ExitProcess",1064},
  {"ExitThread",1064},{"ExitWindowsEx",279},{"ExpandEnvironmentStringsA",475},{"ExpandEnvironmentStringsW",475},{"ExtCreatePen",1068},{"ExtSelectClipRgn",475},
  {"ExtTextOutA",1077},{"ExtTextOutW",1077},{"ExtractAssociatedIconA",1088},{"ExtractAssociatedIconW",1088},{"ExtractIconA",1094},{"ExtractIconExA",1100},
  {"ExtractIconExW",1100},{"ExtractIconW",1094},{"FileTimeToSystemTime",32},{"FillConsoleOutputAttribute",175},{"FillConsoleOutputCharacterA",175},
  {"FillRect",333},{"FillRgn",333},{"FindClose",28},{"FindFirstFileA",262},{"FindFirstFileExW",1108},{"FindFirstFileW",262},{"FindNextFileA",32},
  {"FindNextFileW",32},{"FindResourceA",1088},{"FindResourceExA",693},{"FindResourceExW",693},{"FindResourceW",1088},{"FindWindowA",262},{"FindWindowExA",529},
  {"FindWindowExW",529},{"FlashWindow",267},{"FlashWindowEx",1117},{"FlsAlloc",1122},{"FlsFree",88},{"FlsGetValue",852},{"FlsGetValue2",852},{"FlsSetValue",453},
  {"FlushConsoleInputBuffer",28},{"FlushFileBuffers",28},{"FlushInstructionCache",333},{"FlushViewOfFile",32},{"FormatMessageA",1127},{"FormatMessageW",1127},
  {"FrameRect",333},{"FrameRgn",1137},{"FreeAddrInfoW",1145},{"FreeConsole",259},{"FreeEnvironmentStringsA",28},{"FreeEnvironmentStringsW",28},{"FreeLibrary",28},
  {"FreeLibraryAndExitThread",76},{"FreeMibTable",24},{"FreeSid",302},{"GdiFlush",259},{"GetACP",259},{"GetAce",990},{"GetAclInformation",272},
  {"GetActiveWindow",706},{"GetAdaptersAddresses",1150},{"GetAddrInfoW",1159},{"GetAncestor",470},{"GetAsyncKeyState",88},
  {"GetAwarenessFromDpiAwarenessContext",28},{"GetBestInterface",453},{"GetBestInterfaceEx",32},{"GetBinaryTypeW",32},{"GetBitmapBits",913},{"GetBkColor",28},
  {"GetBkMode",28},{"GetCPInfo",453},{"GetCapture",706},{"GetCaretBlinkTime",259},{"GetCharABCWidthsFloatA",168},{"GetCharWidth32A",168},{"GetCharWidth32W",168},
  {"GetCharWidthA",168},{"GetCharWidthW",168},{"GetCharacterPlacementW",1167},{"GetClassInfoA",1177},{"GetClassInfoExA",1184},{"GetClassInfoExW",1191},
  {"GetClassInfoW",1198},{"GetClassLongA",267},{"GetClassLongW",267},{"GetClientRect",32},{"GetClipBox",32},{"GetClipCursor",28},{"GetClipRgn",32},
  {"GetClipboardData",852},{"GetClipboardFormatNameA",1205},{"GetClipboardFormatNameW",1205},{"GetClipboardOwner",706},{"GetCommState",32},
  {"GetCommandLineA",706},{"GetCommandLineW",706},{"GetComputerNameA",32},{"GetComputerNameExW",499},{"GetComputerNameW",32},{"GetConsoleCP",259},
  {"GetConsoleCursorInfo",32},{"GetConsoleMode",32},{"GetConsoleOutputCP",259},{"GetConsoleScreenBufferInfo",32},{"GetConsoleWindow",706},
  {"GetCurrentDirectoryA",453},{"GetCurrentDirectoryW",453},{"GetCurrentObject",470},{"GetCurrentProcess",706},{"GetCurrentProcessExplicitAppUserModelID",384},
  {"GetCurrentProcessId",259},{"GetCurrentProcessToken",1211},{"GetCurrentProcessorNumber",259},{"GetCurrentThread",706},{"GetCurrentThreadId",259},
  {"GetCurrentThreadStackLimits",1214},{"GetCursorPos",28},{"GetDC",302},{"GetDIBits",1219},{"GetDateFormatW",1229},{"GetDesktopWindow",706},
  {"GetDeviceCaps",267},{"GetDialogBaseUnits",259},{"GetDiskFreeSpaceA",1238},{"GetDiskFreeSpaceExA",37},{"GetDiskFreeSpaceExW",37},{"GetDiskFreeSpaceW",1238},
  {"GetDisplayConfigBufferSizes",499},{"GetDlgCtrlID",28},{"GetDlgItem",470},{"GetDlgItemInt",1019},{"GetDlgItemTextA",1019},{"GetDlgItemTextW",1019},
  {"GetDoubleClickTime",259},{"GetDpiForMonitor",81},{"GetDpiForSystem",259},{"GetDpiForWindow",28},{"GetDriveTypeA",28},{"GetDriveTypeW",28},
  {"GetDynamicTimeZoneInformation",28},{"GetEffectiveRightsFromAclW",1246},{"GetEnvironmentStrings",706},{"GetEnvironmentStringsA",706},
  {"GetEnvironmentStringsW",706},{"GetEnvironmentVariableA",475},{"GetEnvironmentVariableW",475},{"GetExitCodeProcess",32},{"GetExitCodeThread",32},
  {"GetFileAttributesA",28},{"GetFileAttributesExA",913},{"GetFileAttributesExW",913},{"GetFileAttributesW",28},{"GetFileInformationByHandle",32},
  {"GetFileInformationByHandleEx",1019},{"GetFileInformationByName",1019},{"GetFileSize",32},{"GetFileSizeEx",32},{"GetFileTime",37},{"GetFileType",28},
  {"GetFinalPathNameByHandleA",272},{"GetFinalPathNameByHandleW",272},{"GetFocus",706},{"GetForegroundWindow",706},{"GetFullPathNameA",1253},
  {"GetFullPathNameW",1253},{"GetHandleInformation",32},{"GetIconInfo",1260},{"GetIfEntry2",28},{"GetIpForwardTable2",1266},{"GetIpInterfaceTable",1266},
  {"GetKernelObjectSecurity",1271},{"GetKeyState",88},{"GetKeyboardLayout",852},{"GetKeyboardLayoutList",1266},{"GetKeyboardState",28},
  {"GetLargePageMinimum",706},{"GetLastError",259},{"GetLayout",28},{"GetLengthSid",28},{"GetLocalTime",24},{"GetLocaleInfoA",1279},{"GetLocaleInfoEx",1019},
  {"GetLocaleInfoW",1279},{"GetLogicalDriveStringsA",453},{"GetLogicalDriveStringsW",453},{"GetLogicalDrives",259},{"GetLogicalProcessorInformationEx",1286},
  {"GetLongPathNameA",475},{"GetLongPathNameW",475},{"GetMenu",302},{"GetMenuItemCount",28},{"GetMenuItemID",267},{"GetMenuItemInfoA",1293},
  {"GetMenuItemInfoW",1301},{"GetMenuItemRect",44},{"GetMenuState",198},{"GetMenuStringA",445},{"GetMenuStringW",445},{"GetMessageA",1309},
  {"GetMessageExtraInfo",706},{"GetMessagePos",259},{"GetMessageTime",259},{"GetMessageW",1309},{"GetModuleBaseNameA",412},{"GetModuleBaseNameW",412},
  {"GetModuleFileNameA",475},{"GetModuleFileNameExA",412},{"GetModuleFileNameExW",412},{"GetModuleFileNameW",475},{"GetModuleHandleA",302},
  {"GetModuleHandleExA",1317},{"GetModuleHandleExW",1317},{"GetModuleHandleW",302},{"GetMonitorInfoA",32},{"GetMonitorInfoW",32},
  {"GetNamedPipeClientProcessId",32},{"GetNamedPipeHandleStateA",1323},{"GetNamedPipeInfo",1238},{"GetNamedPipeServerProcessId",32},
  {"GetNamedSecurityInfoW",1333},{"GetNativeSystemInfo",1344},{"GetNextDlgGroupItem",1094},{"GetNextDlgTabItem",1094},{"GetNumberOfConsoleInputEvents",32},
  {"GetOEMCP",259},{"GetObjectA",913},{"GetObjectType",28},{"GetObjectW",913},{"GetOpenFileNameA",1349},{"GetOpenFileNameW",1354},{"GetOutlineTextMetricsA",1359},
  {"GetOverlappedResult",1366},{"GetOverlappedResultEx",1374},{"GetParent",302},{"GetPhysicalCursorPos",28},{"GetPhysicallyInstalledSystemMemory",28},
  {"GetPixel",198},{"GetPixelFormat",28},{"GetPriorityClass",28},{"GetPrivateProfileIntA",44},{"GetPrivateProfileIntW",44},{"GetPrivateProfileStringA",1383},
  {"GetPrivateProfileStringW",1383},{"GetProcAddress",262},{"GetProcessAffinityMask",1392},{"GetProcessHeap",706},{"GetProcessId",28},{"GetProcessIdOfThread",28},
  {"GetProcessMemoryInfo",475},{"GetProcessTimes",1238},{"GetProcessWindowStation",706},{"GetProcessWorkingSetSize",1392},{"GetProcessWorkingSetSizeEx",1398},
  {"GetProductInfo",1405},{"GetProfileIntA",475},{"GetProfileStringA",1413},{"GetPropA",262},{"GetPropW",262},{"GetQueueStatus",88},
  {"GetQueuedCompletionStatus",1421},{"GetQueuedCompletionStatusEx",1429},{"GetROP2",28},{"GetRgnBox",32},{"GetSaveFileNameA",1349},{"GetSaveFileNameW",1354},
  {"GetScrollInfo",913},{"GetSecurityDescriptorControl",333},{"GetSecurityDescriptorDacl",1439},{"GetSecurityDescriptorGroup",1446},
  {"GetSecurityDescriptorLength",28},{"GetSecurityDescriptorOwner",1446},{"GetSecurityDescriptorSacl",1439},{"GetSecurityInfo",1333},{"GetShortPathNameW",475},
  {"GetSidIdentifierAuthority",302},{"GetSidLengthRequired",88},{"GetSidSubAuthority",470},{"GetSidSubAuthorityCount",302},{"GetStartupInfoA",1452},
  {"GetStartupInfoW",1457},{"GetStdHandle",852},{"GetStockObject",852},{"GetStretchBltMode",28},{"GetStringTypeA",1462},{"GetStringTypeW",1470},
  {"GetSubMenu",470},{"GetSysColor",88},{"GetSysColorBrush",852},{"GetSystemDefaultLCID",259},{"GetSystemDefaultLangID",259},{"GetSystemDirectoryA",267},
  {"GetSystemDirectoryW",267},{"GetSystemFirmwareTable",1279},{"GetSystemInfo",1344},{"GetSystemMenu",470},{"GetSystemMetrics",88},{"GetSystemMetricsForDpi",279},
  {"GetSystemPowerStatus",28},{"GetSystemTime",24},{"GetSystemTimeAsFileTime",24},{"GetSystemTimePreciseAsFileTime",24},{"GetSystemTimes",333},
  {"GetTempFileNameA",44},{"GetTempFileNameW",44},{"GetTempPathA",453},{"GetTempPathW",453},{"GetTextAlign",28},{"GetTextColor",28},
  {"GetTextExtentExPointA",1477},{"GetTextExtentPoint32A",44},{"GetTextExtentPoint32W",44},{"GetTextExtentPointA",44},{"GetTextExtentPointW",44},
  {"GetTextFaceA",913},{"GetTextFaceW",913},{"GetTextMetricsA",32},{"GetTextMetricsW",32},{"GetThreadDescription",458},{"GetThreadDesktop",852},
  {"GetThreadDpiAwarenessContext",706},{"GetThreadIOPendingFlag",32},{"GetThreadId",28},{"GetThreadLocale",259},{"GetThreadPriority",28},{"GetThreadTimes",1238},
  {"GetThreadUILanguage",259},{"GetTickCount",259},{"GetTickCount64",1487},{"GetTimeFormatW",1229},{"GetTimeZoneInformation",28},
  {"GetTimeZoneInformationForYear",499},{"GetTokenInformation",1271},{"GetUnicastIpAddressTable",1266},{"GetUserDefaultLCID",259},{"GetUserDefaultLangID",259},
  {"GetUserDefaultLocaleName",267},{"GetUserDefaultUILanguage",259},{"GetUserNameA",32},{"GetUserNameExW",499},{"GetUserNameW",32},
  {"GetUserObjectInformationW",1271},{"GetVersion",259},{"GetVersionExA",28},{"GetVersionExW",28},{"GetViewportOrgEx",32},{"GetVolumeInformationA",1490},
  {"GetVolumeInformationW",1490},{"GetVolumePathNameA",475},{"GetVolumePathNameW",475},{"GetWindow",470},{"GetWindowDC",302},{"GetWindowLongA",267},
  {"GetWindowLongW",267},{"GetWindowOrgEx",32},{"GetWindowPlacement",32},{"GetWindowRect",32},{"GetWindowTextA",475},{"GetWindowTextLengthA",28},
  {"GetWindowTextLengthW",28},{"GetWindowTextW",475},{"GetWindowThreadProcessId",32},{"GetWindowsDirectoryA",267},{"GetWindowsDirectoryW",267},
  {"GlobalAlloc",1501},{"GlobalFree",302},{"GlobalLock",302},{"GlobalMemoryStatus",1506},{"GlobalMemoryStatusEx",28},{"GlobalReAlloc",1094},{"GlobalUnlock",28},
  {"GradientFill",1511},{"HeapAlloc",1520},{"HeapCreate",105},{"HeapFree",913},{"HeapQueryInformation",376},{"HeapReAlloc",5},{"HeapSetInformation",81},
  {"HeapSize",1520},{"HeapValidate",913},{"HeapWalk",1526},{"HideCaret",28},{"HiliteMenuItem",272},{"HttpQueryInfoA",1532},{"IIDFromString",32},
  {"ILCreateFromPathA",302},{"ILCreateFromPathW",302},{"ILFree",24},{"IcmpCloseHandle",28},{"IcmpCreateFile",706},{"IcmpSendEcho",1540},{"ImageList_Add",333},
  {"ImageList_AddMasked",475},{"ImageList_Create",1552},{"ImageList_Destroy",28},{"ImageList_GetImageCount",28},{"ImageList_ReplaceIcon",913},
  {"ImageList_SetBkColor",267},{"ImmGetCompositionStringW",1019},{"ImmGetContext",302},{"ImmReleaseContext",32},{"ImmSetCompositionFontA",32},
  {"ImmSetCompositionWindow",32},{"ImpersonateSelf",88},{"InetNtopA",1560},{"InetNtopW",1560},{"InetPtonA",499},{"InetPtonW",499},{"InflateRect",198},
  {"InitCommonControls",373},{"InitCommonControlsEx",28},{"InitOnceBeginInitialize",1567},{"InitOnceComplete",1575},{"InitOnceExecuteOnce",1582},
  {"InitOnceInitialize",1591},{"InitializeAcl",198},{"InitializeConditionVariable",1596},{"InitializeCriticalSection",929},
  {"InitializeCriticalSectionAndSpinCount",1601},{"InitializeCriticalSectionEx",1607},{"InitializeProcThreadAttributeList",1614},{"InitializeSListHead",24},
  {"InitializeSRWLock",163},{"InitializeSecurityDescriptor",267},{"InitializeSid",475},{"InsertMenuA",905},{"InsertMenuItemA",1621},{"InsertMenuItemW",1629},
  {"InsertMenuW",905},{"InterlockedCompareExchange",198},{"InterlockedCompareExchange64",1637},{"InterlockedDecrement",28},{"InterlockedExchange",267},
  {"InterlockedExchangeAdd",267},{"InterlockedFlushSList",302},{"InterlockedIncrement",28},{"InterlockedPopEntrySList",302},{"InterlockedPushEntrySList",1643},
  {"InterlockedPushListSListEx",1649},{"InternetCloseHandle",28},{"InternetGetConnectedState",267},{"InternetOpenA",1658},{"InternetOpenUrlA",1666},
  {"InternetOpenUrlW",1666},{"InternetOpenW",1658},{"InternetQueryDataAvailable",44},{"InternetQueryOptionA",81},{"InternetReadFile",44},
  {"InternetSetOptionA",1019},{"IntersectClipRect",211},{"IntersectRect",333},{"InvalidateRect",475},{"InvalidateRgn",475},{"InvertRect",32},{"IsBadReadPtr",32},
  {"IsBadWritePtr",32},{"IsCharAlphaA",88},{"IsClipboardFormatAvailable",88},{"IsDBCSLeadByteEx",279},{"IsDebuggerPresent",259},{"IsDialogMessageA",1675},
  {"IsDialogMessageW",1675},{"IsDlgButtonChecked",267},{"IsIconic",28},{"IsMenu",28},{"IsOS",88},{"IsProcessDPIAware",259},{"IsProcessInJob",333},
  {"IsProcessorFeaturePresent",88},{"IsRectEmpty",28},{"IsThreadAFiber",259},{"IsThreadDesktopComposited",259},{"IsUserAnAdmin",259},{"IsValidAcl",28},
  {"IsValidCodePage",88},{"IsValidDpiAwarenessContext",28},{"IsValidLocale",279},{"IsValidSecurityDescriptor",28},{"IsValidSid",28},{"IsWindow",28},
  {"IsWindowEnabled",28},{"IsWindowVisible",28},{"IsWow64Process",32},{"IsWow64Process2",333},{"IsZoomed",28},{"K32EnumProcessModules",1681},
  {"K32EnumProcessModulesEx",1688},{"K32EnumProcesses",913},{"K32GetModuleBaseNameA",412},{"K32GetModuleBaseNameW",412},{"K32GetModuleFileNameExA",412},
  {"K32GetModuleFileNameExW",412},{"K32GetProcessMemoryInfo",1696},{"KillTimer",32},{"LCIDToLocaleName",1703},{"LCMapStringA",424},{"LCMapStringEx",433},
  {"LCMapStringW",424},{"LeaveCriticalSection",929},{"LineTo",198},{"LoadAcceleratorsA",262},{"LoadAcceleratorsW",262},{"LoadBitmapA",262},{"LoadBitmapW",262},
  {"LoadCursorA",262},{"LoadCursorW",262},{"LoadIconA",262},{"LoadIconW",262},{"LoadImageA",1710},{"LoadImageW",1710},{"LoadLibraryA",302},
  {"LoadLibraryExA",1094},{"LoadLibraryExW",1094},{"LoadLibraryW",302},{"LoadMenuA",262},{"LoadMenuIndirectA",302},{"LoadMenuIndirectW",302},{"LoadMenuW",262},
  {"LoadResource",262},{"LoadStringA",1019},{"LoadStringW",1019},{"LocalAlloc",1501},{"LocalFileTimeToFileTime",32},{"LocalFree",302},{"LocalReAlloc",1094},
  {"LockFile",211},{"LockFileEx",1719},{"LockResource",302},{"LookupIconIdFromDirectory",267},{"LookupIconIdFromDirectoryEx",211},{"LookupPrivilegeValueA",333},
  {"LookupPrivilegeValueW",333},{"LsaFreeMemory",28},{"MapDialogRect",32},{"MapViewOfFile",1729},{"MapViewOfFileEx",1737},{"MapVirtualKeyA",279},
  {"MapVirtualKeyExA",1746},{"MapVirtualKeyExW",1746},{"MapVirtualKeyW",279},{"MapWindowPoints",412},{"MessageBeep",88},{"MessageBoxA",412},
  {"MessageBoxIndirectW",1752},{"MessageBoxW",412},{"ModifyMenuA",905},{"ModifyMenuW",905},{"MonitorFromPoint",1757},{"MonitorFromRect",470},
  {"MonitorFromWindow",470},{"MoveFileA",32},{"MoveFileExA",475},{"MoveFileExW",475},{"MoveFileW",32},{"MoveFileWithProgressA",1762},
  {"MoveFileWithProgressW",1762},{"MoveToEx",168},{"MoveWindow",1771},{"MsgWaitForMultipleObjects",1780},{"MsgWaitForMultipleObjectsEx",1780},{"MulDiv",1788},
  {"MultiByteToWideChar",424},{"NotifyIpInterfaceChange",1794},{"NotifyRouteChange2",1794},{"NotifyUnicastIpAddressChange",1794},{"NtClose",28},
  {"NtDelayExecution",453},{"NtQueryInformationProcess",1271},{"NtQueryMultipleValueKey",1803},{"NtQueryObject",1271},{"NtQuerySystemInformation",1470},
  {"NtQueryVolumeInformationFile",1813},{"NtWaitForSingleObject",913},{"NtYieldExecution",259},{"OfferVirtualMemory",475},{"OffsetRect",198},{"OffsetRgn",198},
  {"OffsetViewportOrgEx",168},{"OffsetWindowOrgEx",168},{"OleInitialize",28},{"OleUninitialize",373},{"OpenClipboard",28},{"OpenDesktopW",671},
  {"OpenEventA",1822},{"OpenEventW",1822},{"OpenFileMappingA",1822},{"OpenFileMappingW",1822},{"OpenInputDesktop",728},{"OpenMutexW",1822},{"OpenProcess",728},
  {"OpenProcessToken",990},{"OpenSemaphoreW",1822},{"OpenThread",728},{"OpenThreadToken",1614},{"OpenWaitableTimerW",1822},{"OpenWindowStationW",523},
  {"OutputDebugStringA",24},{"OutputDebugStringW",24},{"PaintRgn",32},{"PatBlt",1771},{"PathAddBackslashW",302},{"PathAppendA",32},{"PathAppendW",32},
  {"PathCchAppend",333},{"PathCchCombine",37},{"PathCchCombineEx",1413},{"PathCchRemoveFileSpec",32},{"PathCchSkipRoot",458},{"PathCombineA",1088},
  {"PathCombineW",1088},{"PathFileExistsA",28},{"PathFileExistsW",28},{"PathFindExtensionA",302},{"PathFindExtensionW",302},{"PathFindFileNameA",302},
  {"PathFindFileNameW",302},{"PathIsDirectoryA",28},{"PathIsDirectoryW",28},{"PathIsRelativeA",28},{"PathIsRelativeW",28},{"PathRemoveExtensionW",24},
  {"PathRemoveFileSpecA",28},{"PathRemoveFileSpecW",28},{"PathStripPathA",24},{"PathStripPathW",24},{"PeekConsoleInputA",44},{"PeekConsoleInputW",44},
  {"PeekMessageA",1828},{"PeekMessageW",1828},{"PeekNamedPipe",1837},{"Pie",247},{"PlaySound",475},{"PlaySoundA",475},{"PlaySoundW",475},{"PolyBezier",475},
  {"PolyBezierTo",475},{"PolyPolygon",412},{"Polygon",475},{"Polyline",475},{"PolylineTo",475},{"PostMessageA",81},{"PostMessageW",81},
  {"PostQueuedCompletionStatus",1846},{"PostQuitMessage",1064},{"PostThreadMessageA",1854},{"PostThreadMessageW",1854},{"PrefetchVirtualMemory",1861},
  {"PrivateExtractIconsW",1869},{"Process32First",1880},{"Process32FirstW",1886},{"Process32Next",1880},{"Process32NextW",1886},{"ProcessPrng",32},
  {"PtInRect",1892},{"PtInRegion",198},{"PulseEvent",28},{"QueryDepthSList",28},{"QueryDisplayConfig",1897},{"QueryFullProcessImageNameW",81},
  {"QueryInformationJobObject",1271},{"QueryInterruptTime",24},{"QueryInterruptTimePrecise",24},{"QueryPerformanceCounter",28},{"QueryPerformanceFrequency",28},
  {"QueryUnbiasedInterruptTime",28},{"QueryUnbiasedInterruptTimePrecise",24},{"QueueUserAPC",1906},{"RaiseException",1913},{"RaiseFailFastException",1920},
  {"ReadConsoleA",1927},{"ReadConsoleInputA",44},{"ReadConsoleInputW",44},{"ReadConsoleW",1927},{"ReadFile",1935},{"ReadFileEx",1944},{"RealizePalette",28},
  {"ReclaimVirtualMemory",32},{"RectInRegion",32},{"Rectangle",211},{"RedrawWindow",412},{"RegCloseKey",28},{"RegCreateKeyA",1954},{"RegCreateKeyExA",1960},
  {"RegCreateKeyExW",1960},{"RegCreateKeyW",1954},{"RegDeleteKeyA",32},{"RegDeleteKeyExA",272},{"RegDeleteKeyExW",272},{"RegDeleteKeyW",32},{"RegDeleteTreeA",32},
  {"RegDeleteTreeW",32},{"RegDeleteValueA",32},{"RegDeleteValueW",32},{"RegEnumKeyA",1019},{"RegEnumKeyExA",1973},{"RegEnumKeyExW",1973},{"RegEnumKeyW",1019},
  {"RegEnumValueA",1973},{"RegEnumValueW",1973},{"RegFlushKey",28},{"RegGetValueA",1984},{"RegGetValueW",1984},{"RegNotifyChangeKeyValue",1994},
  {"RegOpenKeyA",1954},{"RegOpenKeyExA",2002},{"RegOpenKeyExW",2002},{"RegOpenKeyW",1954},{"RegOverridePredefKey",32},{"RegQueryInfoKeyA",2010},
  {"RegQueryInfoKeyW",2010},{"RegQueryValueA",37},{"RegQueryValueExA",2025},{"RegQueryValueExW",2025},{"RegSetKeyValueA",2034},{"RegSetKeyValueW",2034},
  {"RegSetValueExA",2043},{"RegSetValueExW",2043},{"RegisterClassA",2052},{"RegisterClassExA",2057},{"RegisterClassExW",2062},{"RegisterClassW",2067},
  {"RegisterClipboardFormatA",28},{"RegisterClipboardFormatW",28},{"RegisterWaitForSingleObject",2072},{"RegisterWindowMessageA",28},
  {"RegisterWindowMessageW",28},{"ReleaseCapture",259},{"ReleaseDC",32},{"ReleaseMutex",28},{"ReleaseSRWLockExclusive",163},{"ReleaseSRWLockShared",163},
  {"ReleaseSemaphore",913},{"RemoveDirectoryA",28},{"RemoveDirectoryW",28},{"RemoveMenu",198},{"RemovePropA",262},{"RemovePropW",262},
  {"RemoveVectoredContinueHandler",28},{"RemoveVectoredExceptionHandler",28},{"ReplaceFileW",2082},{"ResetEvent",28},{"RestoreDC",267},{"ResumeThread",28},
  {"RevertToSelf",259},{"RoInitialize",88},{"RoUninitialize",373},{"RoundRect",2091},{"RtlCompareMemory",1088},{"RtlFreeUnicodeString",2101},
  {"RtlGetNtVersionNumbers",2106},{"RtlGetVersion",28},{"RtlInitUnicodeString",2112},{"RtlIpv4AddressToStringA",262},{"RtlIpv4AddressToStringW",262},
  {"RtlNtStatusToDosError",88},{"RtlPcToFileHeader",2118},{"RtlUTF8ToUnicodeN",1271},{"RtlUnicodeToUTF8N",1271},{"SHAddToRecentDocs",2123},
  {"SHAppBarMessage",2128},{"SHBrowseForFolderA",2134},{"SHBrowseForFolderW",2139},{"SHChangeNotify",2144},{"SHCloneSpecialIDList",523},
  {"SHCreateDirectoryExA",2151},{"SHCreateDirectoryExW",2151},{"SHCreateItemFromParsingName",2158},{"SHFileOperationA",2165},{"SHFileOperationW",2170},
  {"SHGetFileInfoA",2175},{"SHGetFileInfoW",2184},{"SHGetFolderLocation",2193},{"SHGetFolderPathA",1271},{"SHGetFolderPathW",1271},{"SHGetKnownFolderPath",1253},
  {"SHGetPathFromIDList",32},{"SHGetPathFromIDListA",32},{"SHGetPathFromIDListW",32},{"SHGetPropertyStoreForWindow",1954},{"SHGetSpecialFolderLocation",990},
  {"SHGetSpecialFolderPathA",272},{"SHGetSpecialFolderPathW",272},{"SHGetStockIconInfo",2201},{"SaveDC",28},{"ScreenToClient",32},
  {"ScrollConsoleScreenBufferA",2208},{"ScrollConsoleScreenBufferW",2208},{"SearchPathW",2216},{"SelectClipRgn",32},{"SelectObject",262},{"SelectPalette",1094},
  {"SendDlgItemMessageA",2225},{"SendDlgItemMessageW",2225},{"SendMessageA",5},{"SendMessageTimeoutA",2233},{"SendMessageTimeoutW",2233},{"SendMessageW",5},
  {"SetActiveWindow",302},{"SetBitmapBits",913},{"SetBkColor",267},{"SetBkMode",267},{"SetBrushOrgEx",168},{"SetCapture",302},{"SetCaretPos",279},
  {"SetClassLongA",198},{"SetClassLongW",198},{"SetClipboardData",1501},{"SetCommBreak",28},{"SetCommState",32},{"SetCommTimeouts",32},{"SetConsoleCP",88},
  {"SetConsoleCtrlHandler",2243},{"SetConsoleCursorInfo",32},{"SetConsoleCursorPosition",267},{"SetConsoleMode",267},{"SetConsoleOutputCP",88},
  {"SetConsoleScreenBufferSize",267},{"SetConsoleTextAttribute",267},{"SetConsoleTitleA",28},{"SetConsoleWindowInfo",913},{"SetCriticalSectionSpinCount",1601},
  {"SetCurrentDirectoryA",28},{"SetCurrentDirectoryW",28},{"SetCurrentProcessExplicitAppUserModelID",28},{"SetCursor",302},{"SetCursorPos",279},
  {"SetDIBits",1219},{"SetDIBitsToDevice",2249},{"SetDefaultDllDirectories",88},{"SetDlgItemInt",204},{"SetDlgItemTextA",913},{"SetDlgItemTextW",913},
  {"SetEndOfFile",28},{"SetEntriesInAclA",2264},{"SetEntriesInAclW",2272},{"SetEnvironmentVariableA",32},{"SetEnvironmentVariableW",32},{"SetErrorMode",88},
  {"SetEvent",28},{"SetFileAttributesA",267},{"SetFileAttributesW",267},{"SetFileInformationByHandle",1019},{"SetFilePointer",1019},{"SetFilePointerEx",2280},
  {"SetFileTime",37},{"SetFocus",302},{"SetForegroundWindow",28},{"SetGraphicsMode",267},{"SetHandleInformation",198},{"SetInformationJobObject",1019},
  {"SetKernelObjectSecurity",913},{"SetKeyboardState",28},{"SetLastError",1064},{"SetLayeredWindowAttributes",204},{"SetLayout",267},{"SetMapMode",267},
  {"SetMapperFlags",267},{"SetMenu",32},{"SetMenuDefaultItem",198},{"SetMenuInfo",2287},{"SetMenuItemInfoA",1621},{"SetMenuItemInfoW",1629},
  {"SetNamedPipeHandleState",37},{"SetNamedSecurityInfoW",919},{"SetPaletteEntries",168},{"SetPixel",204},{"SetPixelFormat",913},{"SetPixelV",204},
  {"SetPolyFillMode",267},{"SetPriorityClass",267},{"SetProcessAffinityMask",32},{"SetProcessDefaultLayout",88},{"SetProcessDpiAwarenessContext",28},
  {"SetProcessWindowStation",28},{"SetProcessWorkingSetSize",333},{"SetProcessWorkingSetSizeEx",412},{"SetPropA",333},{"SetPropW",333},{"SetROP2",267},
  {"SetRect",211},{"SetRectEmpty",28},{"SetRectRgn",211},{"SetScrollInfo",1019},{"SetSecurityDescriptorControl",198},{"SetSecurityDescriptorDacl",1019},
  {"SetSecurityDescriptorGroup",475},{"SetSecurityDescriptorOwner",475},{"SetSecurityDescriptorSacl",1019},{"SetSecurityInfo",919},{"SetStdHandle",453},
  {"SetStretchBltMode",267},{"SetTextAlign",267},{"SetTextCharacterExtra",267},{"SetTextColor",267},{"SetThreadAffinityMask",262},{"SetThreadDescription",32},
  {"SetThreadDesktop",28},{"SetThreadDpiAwarenessContext",302},{"SetThreadIdealProcessor",267},{"SetThreadLocale",88},{"SetThreadPriority",267},
  {"SetThreadPriorityBoost",267},{"SetThreadStackGuarantee",28},{"SetThreadUILanguage",88},{"SetTimer",2293},{"SetTokenInformation",1019},
  {"SetUnhandledExceptionFilter",2301},{"SetViewportOrgEx",168},{"SetWaitableTimer",2306},{"SetWaitableTimerEx",2316},{"SetWindowLongA",198},
  {"SetWindowLongW",198},{"SetWindowOrgEx",168},{"SetWindowPlacement",32},{"SetWindowPos",2328},{"SetWindowRgn",475},{"SetWindowTextA",32},{"SetWindowTextW",32},
  {"SetWindowsHookExA",2338},{"SetWindowsHookExW",2338},{"SetupDiDestroyDeviceInfoList",28},{"SetupDiEnumDeviceInfo",2346},{"SetupDiEnumDeviceInterfaces",2353},
  {"SetupDiGetClassDevsA",693},{"SetupDiGetClassDevsW",693},{"ShellAboutA",37},{"ShellAboutW",37},{"ShellExecuteA",2363},{"ShellExecuteExA",2372},
  {"ShellExecuteExW",2377},{"ShellExecuteW",2363},{"Shell_NotifyIconA",2382},{"Shell_NotifyIconGetRect",2388},{"Shell_NotifyIconW",2394},{"ShowCaret",28},
  {"ShowCursor",88},{"ShowWindow",267},{"SignalObjectAndWait",272},{"SizeofResource",32},{"Sleep",1064},{"SleepConditionVariableCS",2400},
  {"SleepConditionVariableSRW",2408},{"SleepEx",279},{"StrCmpIW",32},{"StrStrA",262},{"StrStrIA",262},{"StrStrIW",262},{"StrStrW",262},{"StretchBlt",233},
  {"StretchDIBits",2417},{"StringFromCLSID",458},{"StringFromGUID2",475},{"StringFromIID",458},{"SubtractRect",333},{"SuspendThread",28},{"SwapBuffers",28},
  {"SwitchDesktop",28},{"SwitchToFiber",24},{"SwitchToThread",259},{"SysAllocString",302},{"SysAllocStringLen",470},{"SysFreeString",24},
  {"SysReAllocString",2433},{"SysStringByteLen",28},{"SysStringLen",28},{"SystemFunction036",267},{"SystemParametersInfoA",1279},
  {"SystemParametersInfoForDpi",2438},{"SystemParametersInfoW",1279},{"SystemTimeToFileTime",32},{"SystemTimeToTzSpecificLocalTime",333},
  {"SystemTimeToTzSpecificLocalTimeEx",333},{"TerminateJobObject",267},{"TerminateProcess",267},{"TerminateThread",267},{"TextOutA",1994},{"TextOutW",1994},
  {"Thread32First",32},{"Thread32Next",32},{"TlsAlloc",259},{"TlsFree",88},{"TlsGetValue",852},{"TlsGetValue2",852},{"TlsSetValue",453},{"ToAsciiEx",2446},
  {"ToUnicode",2455},{"ToUnicodeEx",2464},{"TrackMouseEvent",2474},{"TrackPopupMenu",2479},{"TrackPopupMenuEx",2489},{"TranslateAcceleratorA",2498},
  {"TranslateAcceleratorW",2498},{"TranslateCharsetInfo",475},{"TranslateMessage",2505},{"TransparentBlt",233},{"TryAcquireSRWLockExclusive",2510},
  {"TryAcquireSRWLockShared",2510},{"TryEnterCriticalSection",2515},{"TzSpecificLocalTimeToSystemTime",333},{"TzSpecificLocalTimeToSystemTimeEx",333},
  {"URLDownloadToFileA",2208},{"URLDownloadToFileW",2208},{"UnhandledExceptionFilter",0},{"UnhookWindowsHookEx",28},{"UnionRect",333},{"UnlockFile",211},
  {"UnlockFileEx",2520},{"UnmapViewOfFile",28},{"UnrealizeObject",28},{"UnregisterClassA",32},{"UnregisterClassW",32},{"UnregisterWait",28},
  {"UnregisterWaitEx",32},{"UpdateColors",28},{"UpdateProcThreadAttribute",2529},{"UpdateWindow",28},{"ValidateRect",32},{"ValidateRgn",32},{"VariantClear",2539},
  {"VariantInit",2544},{"VerSetConditionMask",2549},{"VerifyVersionInfoA",2555},{"VerifyVersionInfoW",2555},{"VirtualAlloc",2561},{"VirtualAlloc2",2568},
  {"VirtualAllocEx",2579},{"VirtualFree",475},{"VirtualFreeEx",412},{"VirtualLock",32},{"VirtualProtect",44},{"VirtualProtectEx",2208},{"VirtualQuery",2587},
  {"VirtualQueryEx",2594},{"VirtualUnlock",32},{"WSAAsyncSelect",272},{"WSACleanup",259},{"WSACloseEvent",28},{"WSACreateEvent",706},{"WSAEnumNetworkEvents",333},
  {"WSAEventSelect",475},{"WSAGetLastError",259},{"WSAIoctl",2602},{"WSAResetEvent",28},{"WSASetEvent",28},{"WSASetLastError",1064},{"WSASocketA",2616},
  {"WSASocketW",2616},{"WSAStartup",2625},{"WSAStringToAddressW",1532},{"WSAWaitForMultipleEvents",1780},{"WaitForInputIdle",267},{"WaitForMultipleObjects",2631},
  {"WaitForMultipleObjectsEx",1780},{"WaitForSingleObject",267},{"WaitForSingleObjectEx",198},{"WaitNamedPipeA",267},{"WaitNamedPipeW",267},{"WaitOnAddress",412},
  {"WakeAllConditionVariable",1596},{"WakeByAddressAll",24},{"WakeByAddressSingle",24},{"WakeConditionVariable",1596},{"WideCharToMultiByte",2638},
  {"WinHelpA",44},{"WinHelpW",44},{"WindowFromDC",302},{"WindowFromPhysicalPoint",2649},{"WindowFromPoint",2649},{"WriteConsoleA",1927},{"WriteConsoleW",1927},
  {"WriteFile",1935},{"WritePrivateProfileStringA",37},{"WritePrivateProfileStringW",37},{"ZwClose",28},{"ZwDelayExecution",453},{"_TrackMouseEvent",2474},
  {"__WSAFDIsSet",2653},{"___lc_codepage_func",139},{"___mb_cur_max_func",139},{"__acrt_iob_func",2659},{"__daylight",1211},{"__doserrno",1211},
  {"__dstbias",1211},{"__fpe_flt_rounds",139},{"__iob_func",2663},{"__iscsym",2666},{"__iscsymf",2666},{"__p___argc",1211},{"__p___argv",2670},
  {"__p___wargc",1211},{"__p___wargv",2670},{"__p__commode",1211},{"__p__environ",2670},{"__p__fmode",1211},{"__p__pgmptr",2670},{"__p__wenviron",2670},
  {"__p__wpgmptr",2670},{"__pctype_func",1211},{"__set_app_type",159},{"__setusermatherr",2673},{"__stdio_common_vfprintf",2678},
  {"__stdio_common_vfprintf_p",2678},{"__stdio_common_vfprintf_s",2678},{"__stdio_common_vfscanf",2678},{"__stdio_common_vfwprintf",2687},
  {"__stdio_common_vfwprintf_p",2687},{"__stdio_common_vfwprintf_s",2687},{"__stdio_common_vfwscanf",2687},{"__stdio_common_vsnprintf_s",2696},
  {"__stdio_common_vsnwprintf_s",2707},{"__stdio_common_vsprintf",2718},{"__stdio_common_vsprintf_p",2718},{"__stdio_common_vsprintf_s",2718},
  {"__stdio_common_vsscanf",2718},{"__stdio_common_vswprintf",2728},{"__stdio_common_vswprintf_p",2728},{"__stdio_common_vswprintf_s",2728},
  {"__stdio_common_vswscanf",2728},{"__sys_errlist",2670},{"__sys_nerr",1211},{"__timezone",1211},{"__tzname",2670},{"_abs64",2738},{"_access",2742},
  {"_access_s",2742},{"_aligned_free",124},{"_aligned_malloc",2747},{"_aligned_msize",2752},{"_aligned_offset_malloc",2752},{"_aligned_realloc",2752},
  {"_amsg_exit",159},{"_assert",2758},{"_atoi64",2764},{"_beginthread",2768},{"_beginthreadex",2775},{"_c_exit",128},{"_callnewh",2785},{"_calloc_base",2747},
  {"_cexit",128},{"_chdir",2785},{"_chgsign",2789},{"_chmod",2742},{"_chsize",2793},{"_chsize_s",2798},{"_clearfp",139},{"_close",2666},{"_commit",2666},
  {"_configthreadlocale",2666},{"_configure_narrow_argv",2666},{"_configure_wide_argv",2666},{"_control87",2793},{"_controlfp",2793},{"_controlfp_s",2803},
  {"_copysign",2809},{"_copysignf",2814},{"_create_locale",2819},{"_crt_atexit",2824},{"_ctime64",2829},{"_dclass",2833},{"_difftime32",2837},
  {"_difftime64",2842},{"_dsign",2833},{"_dup",2666},{"_dup2",2793},{"_dupenv_s",2847},{"_endthread",128},{"_endthreadex",159},{"_eof",2666},{"_errno",1211},
  {"_execute_onexit_table",2853},{"_exit",159},{"_expand",2747},{"_fcloseall",139},{"_fdclass",2858},{"_fdopen",2862},{"_fdsign",2858},{"_fflush_nolock",2867},
  {"_fgetc_nolock",2867},{"_fgetwc_nolock",2867},{"_filelength",2666},{"_filelengthi64",2871},{"_fileno",2867},{"_findclose",2785},{"_findfirst",2747},
  {"_findfirst32",2747},{"_findfirst32i64",2747},{"_findfirst64",2747},{"_findfirst64i32",2747},{"_findfirsti64",2747},{"_findnext",148},{"_findnext32",148},
  {"_findnext32i64",148},{"_findnext64",148},{"_findnext64i32",148},{"_findnexti64",148},{"_finite",2833},{"_finitef",2858},{"_flushall",139},{"_fpreset",128},
  {"_fputc_nolock",2875},{"_fputwc_nolock",2875},{"_fread_nolock",2880},{"_free_base",124},{"_free_locale",2887},{"_fseek_nolock",2892},{"_fseeki64",2898},
  {"_fseeki64_nolock",2898},{"_fsopen",2904},{"_fstat64",2910},{"_fstat64i32",2910},{"_ftell_nolock",2867},{"_ftelli64",2915},{"_ftelli64_nolock",2915},
  {"_ftime64",124},{"_ftime64_s",2785},{"_fullpath",2752},{"_fwrite_nolock",2880},{"_get_current_locale",1211},{"_get_daylight",2785},{"_get_dstbias",2785},
  {"_get_errno",2785},{"_get_fmode",2785},{"_get_initial_narrow_environment",2670},{"_get_initial_wide_environment",2670},{"_get_invalid_parameter_handler",1211},
  {"_get_narrow_winmain_command_line",1211},{"_get_osfhandle",2919},{"_get_pgmptr",2923},{"_get_timezone",2785},{"_get_tzname",2927},
  {"_get_wide_winmain_command_line",1211},{"_get_wpgmptr",2923},{"_getc_nolock",2867},{"_getch",139},{"_getcwd",2934},{"_getdcwd",2939},{"_getdrives",139},
  {"_getmaxstdio",139},{"_getpid",139},{"_gmtime32",2829},{"_gmtime32_s",148},{"_gmtime64",2829},{"_gmtime64_s",148},{"_hypot",2809},{"_hypotf",2814},
  {"_i64toa",2945},{"_i64toa_s",2951},{"_i64tow",2945},{"_i64tow_s",2951},{"_initialize_narrow_environment",139},{"_initialize_onexit_table",2853},
  {"_initialize_wide_environment",139},{"_initterm",2958},{"_initterm_e",2963},{"_invalid_parameter_noinfo",128},{"_invalid_parameter_noinfo_noreturn",128},
  {"_isatty",2666},{"_isctype",2793},{"_isctype_l",2968},{"_isnan",2833},{"_isnanf",2858},{"_iswctype_l",2968},{"_itoa",2939},{"_itoa_s",2975},{"_itow",2939},
  {"_itow_s",2975},{"_kbhit",139},{"_localtime64",2829},{"_localtime64_s",148},{"_lock",159},{"_lock_file",2982},{"_locking",2986},{"_logb",2789},{"_lseek",2986},
  {"_lseeki64",2992},{"_ltoa",2939},{"_ltoa_s",2975},{"_ltow",2939},{"_ltow_s",2975},{"_malloc_base",2829},{"_mbclen",2829},{"_mbschr",2934},{"_mbsdec",2747},
  {"_mbsinc",2829},{"_mbslen",2829},{"_mbstowcs_s_l",2998},{"_memicmp",153},{"_mkdir",2785},{"_mktemp",2829},{"_mktemp_s",148},{"_mktime64",2764},{"_msize",2829},
  {"_msize_base",2829},{"_onexit",3008},{"_open",2803},{"_open_osfhandle",2742},{"_pipe",2803},{"_putc_nolock",2875},{"_putenv",2785},{"_putenv_s",148},
  {"_query_new_handler",1211},{"_read",3013},{"_realloc_base",2747},{"_recalloc",2752},{"_register_onexit_function",3019},
  {"_register_thread_local_exe_atexit_callback",3026},{"_rmdir",2785},{"_scalb",3031},{"_seh_filter_dll",2910},{"_seh_filter_exe",2910},
  {"_set_abort_behavior",2793},{"_set_app_type",159},{"_set_errno",2666},{"_set_fmode",2666},{"_set_invalid_parameter_handler",3036},{"_set_new_mode",2666},
  {"_setmaxstdio",2666},{"_setmode",2793},{"_snprintf",3041},{"_snwprintf",3048},{"_sopen",3055},{"_sopen_s",3062},{"_stat64",148},{"_stat64i32",148},
  {"_statusfp",139},{"_strcoll_l",3070},{"_strdate",2829},{"_strdup",2829},{"_stricmp",148},{"_stricoll",148},{"_strlwr",2829},{"_strlwr_s",148},
  {"_strnicmp",153},{"_strrev",2829},{"_strtime",2829},{"_strtod_l",3077},{"_strtoi64",3084},{"_strtoui64",3084},{"_strupr",2829},{"_strupr_s",148},
  {"_tell",2666},{"_telli64",2871},{"_time32",2785},{"_time64",2764},{"_tolower",2666},{"_toupper",2666},{"_towlower_l",3090},{"_towupper_l",3090},{"_tzset",128},
  {"_ui64toa",2945},{"_ui64toa_s",2951},{"_ui64tow",2945},{"_ui64tow_s",2951},{"_ultoa",2939},{"_ultoa_s",2975},{"_ultow",2939},{"_ungetc_nolock",2875},
  {"_ungetwc_nolock",2875},{"_unlink",2785},{"_unlock",159},{"_unlock_file",2982},{"_vscprintf",3096},{"_vscwprintf",3101},{"_vsnprintf",3106},
  {"_vsnwprintf",3113},{"_waccess",2742},{"_waccess_s",2742},{"_wasctime",2829},{"_wassert",2758},{"_wchdir",2785},{"_wchmod",2742},{"_wcreate_locale",2819},
  {"_wcsdup",2829},{"_wcserror",2919},{"_wcserror_s",3120},{"_wcsicmp",148},{"_wcsicmp_l",3070},{"_wcsicoll",148},{"_wcslwr",2829},{"_wcslwr_s",148},
  {"_wcsnicmp",153},{"_wcsnset",3126},{"_wcsrev",2829},{"_wcsset",2934},{"_wcstod_l",3077},{"_wcstoi64",3084},{"_wcstombs_l",3132},{"_wcstoui64",3084},
  {"_wcsupr",2829},{"_wcsupr_s",148},{"_wctime64",2829},{"_wdupenv_s",2847},{"_wfdopen",2862},{"_wfindfirst",2747},{"_wfindfirst32",2747},
  {"_wfindfirst32i64",2747},{"_wfindfirst64",2747},{"_wfindfirst64i32",2747},{"_wfindfirsti64",2747},{"_wfindnext",148},{"_wfindnext32",148},
  {"_wfindnext32i64",148},{"_wfindnext64",148},{"_wfindnext64i32",148},{"_wfindnexti64",148},{"_wfopen",3140},{"_wfopen_s",3145},{"_wfreopen",3151},
  {"_wfreopen_s",3157},{"_wfsopen",2904},{"_wfullpath",2752},{"_wgetcwd",2934},{"_wgetdcwd",2939},{"_wgetenv",2829},{"_wgetenv_s",3164},{"_wmkdir",2785},
  {"_wmktemp_s",148},{"_wopen",2803},{"_wputenv",2785},{"_wputenv_s",148},{"_wremove",2785},{"_wrename",148},{"_write",3013},{"_wrmdir",2785},
  {"_wsetlocale",2819},{"_wsopen",3055},{"_wsopen_s",3062},{"_wstat64",148},{"_wstat64i32",148},{"_wtof",3171},{"_wtoi",2785},{"_wtoi64",2764},{"_wtol",2785},
  {"_wtoll",2764},{"_wunlink",2785},{"abort",128},{"abs",2666},{"accept",1088},{"acos",2789},{"acosf",3175},{"acosh",2789},{"acoshf",3175},{"asctime",2829},
  {"asctime_s",153},{"asin",2789},{"asinf",3175},{"asinh",2789},{"asinhf",3175},{"atan",2789},{"atan2",2809},{"atan2f",2814},{"atanf",3175},{"atanh",2789},
  {"atanhf",3175},{"atexit",2824},{"atof",3171},{"atoi",2785},{"atol",2785},{"atoll",2764},{"bind",475},{"bsearch",3179},{"btowc",2666},{"calloc",2747},
  {"cbrt",2789},{"cbrtf",3175},{"ceil",2789},{"ceilf",3175},{"clearerr",2982},{"clearerr_s",2867},{"clock",139},{"closesocket",28},{"connect",475},
  {"copysign",2809},{"copysignf",2814},{"cos",2789},{"cosf",3175},{"cosh",2789},{"coshf",3175},{"div",3188},{"erf",2789},{"erfc",2789},{"erfcf",3175},
  {"erff",3175},{"exit",159},{"exp",2789},{"exp2",2789},{"exp2f",3175},{"expf",3175},{"expm1",2789},{"expm1f",3175},{"fabs",2789},{"fabsf",3175},{"fclose",2867},
  {"fdim",2809},{"feclearexcept",2666},{"fegetenv",2785},{"fegetround",139},{"feholdexcept",2785},{"feof",2867},{"ferror",2867},{"fesetenv",2785},
  {"fesetround",2666},{"fetestexcept",2666},{"fflush",2867},{"fgetc",2867},{"fgetpos",3193},{"fgets",3198},{"fgetwc",2867},{"fgetws",3198},{"floor",2789},
  {"floorf",3175},{"fma",3204},{"fmaf",3210},{"fmax",2809},{"fmaxf",2814},{"fmin",2809},{"fminf",2814},{"fmod",2809},{"fmodf",2814},{"fopen",3140},
  {"fopen_s",3145},{"fprintf",3216},{"fputc",2875},{"fputs",3222},{"fputwc",2875},{"fputws",3222},{"fread",2880},{"free",124},{"freeaddrinfo",3227},
  {"freopen",3151},{"freopen_s",3157},{"frexp",3232},{"frexpf",3237},{"fseek",2892},{"fsetpos",3193},{"ftell",2867},{"fwprintf",3242},{"fwrite",2880},
  {"getaddrinfo",3248},{"getc",2867},{"getchar",139},{"getenv",2829},{"getenv_s",3164},{"gethostbyname",302},{"gethostname",267},{"getpeername",333},
  {"getsockname",333},{"getsockopt",905},{"getwc",2867},{"gmtime",2829},{"htonl",88},{"htons",88},{"hypot",2809},{"hypotf",2814},{"if_indextoname",1501},
  {"if_nametoindex",28},{"ilogb",2833},{"imaxabs",2738},{"inet_addr",28},{"inet_ntoa",852},{"inet_ntop",1560},{"inet_pton",499},{"ioctlsocket",913},
  {"isalnum",2666},{"isalpha",2666},{"isblank",2666},{"iscntrl",2666},{"isdigit",2666},{"isgraph",2666},{"islower",2666},{"isprint",2666},{"ispunct",2666},
  {"isspace",2666},{"isupper",2666},{"iswalnum",2666},{"iswalpha",2666},{"iswcntrl",2666},{"iswctype",2793},{"iswdigit",2666},{"iswgraph",2666},{"iswlower",2666},
  {"iswprint",2666},{"iswpunct",2666},{"iswspace",2666},{"iswupper",2666},{"iswxdigit",2666},{"isxdigit",2666},{"labs",2666},{"ldexp",3031},{"ldexpf",3256},
  {"ldiv",3188},{"lgamma",2789},{"lgammaf",3175},{"lgammal",2789},{"listen",267},{"llabs",2738},{"llrint",3261},{"llrintf",3265},{"llround",3261},
  {"llroundf",3265},{"localeconv",1211},{"log",2789},{"log10",2789},{"log10f",3175},{"log1p",2789},{"log1pf",3175},{"log2",2789},{"log2f",3175},{"logb",2789},
  {"logf",3175},{"lrint",2833},{"lrintf",2858},{"lround",2833},{"lroundf",2858},{"lstrcatA",262},{"lstrcatW",262},{"lstrcmpA",32},{"lstrcmpW",32},
  {"lstrcmpiA",32},{"lstrcmpiW",32},{"lstrcpyA",262},{"lstrcpyW",262},{"lstrcpynA",1094},{"lstrcpynW",1094},{"lstrlenA",28},{"lstrlenW",28},{"malloc",2829},
  {"mblen",148},{"mbrlen",2752},{"mbrtowc",3269},{"mbsrtowcs",3276},{"mbstowcs",2752},{"mbstowcs_s",3283},{"mbtowc",153},{"memchr",3126},{"memcmp",153},
  {"memcpy",2752},{"memcpy_s",3291},{"memmove",2752},{"memmove_s",3291},{"memset",3126},{"modf",3232},{"modff",3237},{"nearbyint",2789},{"nearbyintf",3175},
  {"nextafter",2809},{"nextafterf",2814},{"nexttoward",2809},{"ntohl",88},{"ntohs",88},{"perror",124},{"pow",2809},{"powf",2814},{"printf",3298},{"putc",2875},
  {"putchar",2666},{"puts",2785},{"putwc",2875},{"qsort",3303},{"qsort_s",3311},{"raise",2666},{"rand",139},{"rand_s",2785},{"realloc",2747},{"recv",272},
  {"recvfrom",3320},{"remainder",2809},{"remainderf",2814},{"remove",2785},{"rename",148},{"rewind",2982},{"rint",2789},{"rintf",3175},{"round",2789},
  {"roundf",3175},{"scalbln",3031},{"scalbn",3031},{"scalbnf",3256},{"select",3329},{"send",272},{"sendto",2043},{"setbuf",3340},{"setlocale",2819},
  {"setsockopt",1994},{"setvbuf",3345},{"shutdown",267},{"signal",3352},{"sin",2789},{"sinf",3175},{"sinh",2789},{"sinhf",3175},{"sndPlaySoundA",267},
  {"sndPlaySoundW",267},{"snprintf",3041},{"socket",728},{"sprintf",3358},{"sprintf_s",3041},{"sqrt",2789},{"sqrtf",3175},{"srand",159},{"sscanf",3358},
  {"strcat",2747},{"strcat_s",153},{"strchr",2934},{"strcmp",148},{"strcoll",148},{"strcpy",2747},{"strcpy_s",153},{"strcspn",2747},{"strdup",2829},
  {"strerror",2919},{"strerror_s",3120},{"strftime",3269},{"strlen",2829},{"strncat",2752},{"strncat_s",3291},{"strncmp",153},{"strncpy",2752},{"strncpy_s",3291},
  {"strnlen",2747},{"strpbrk",2747},{"strrchr",2934},{"strspn",2747},{"strstr",2747},{"strtod",3364},{"strtof",3369},{"strtoimax",3084},{"strtok",2747},
  {"strtok_s",3374},{"strtol",3380},{"strtold",3364},{"strtoll",3084},{"strtoul",3380},{"strtoull",3084},{"strtoumax",3084},{"strxfrm",2752},{"swprintf",3048},
  {"swprintf_s",3048},{"swscanf",3386},{"system",2785},{"tan",2789},{"tanf",3175},{"tanh",2789},{"tanhf",3175},{"terminate",128},{"tgamma",2789},{"tgammaf",3175},
  {"time",2764},{"timeBeginPeriod",88},{"timeEndPeriod",88},{"timeGetDevCaps",267},{"timeGetTime",259},{"tmpfile",2663},{"tmpfile_s",2923},{"tolower",2666},
  {"toupper",2666},{"towlower",2666},{"towupper",2666},{"trunc",2789},{"truncf",3175},{"ungetc",2875},{"ungetwc",2875},{"vfprintf",3392},{"vfwprintf",3398},
  {"vprintf",3096},{"vsnprintf",3106},{"vsprintf",3404},{"vsscanf",3404},{"vswprintf",3113},{"waveOutClose",28},{"waveOutGetDevCapsA",475},
  {"waveOutGetDevCapsW",475},{"waveOutGetErrorTextA",1205},{"waveOutGetErrorTextW",1205},{"waveOutGetID",32},{"waveOutGetNumDevs",259},{"waveOutGetPosition",475},
  {"waveOutGetVolume",32},{"waveOutMessage",81},{"waveOutOpen",3410},{"waveOutPause",28},{"waveOutPrepareHeader",475},{"waveOutReset",28},{"waveOutRestart",28},
  {"waveOutSetVolume",267},{"waveOutUnprepareHeader",475},{"waveOutWrite",475},{"wcrtomb",3126},{"wcscat",2747},{"wcscat_s",153},{"wcschr",2934},{"wcscmp",148},
  {"wcscoll",148},{"wcscpy",2747},{"wcscpy_s",153},{"wcscspn",2747},{"wcsdup",2829},{"wcsftime",3269},{"wcslen",2829},{"wcsncat",2752},{"wcsncat_s",3291},
  {"wcsncmp",153},{"wcsncpy",2752},{"wcsncpy_s",3291},{"wcsnlen",2747},{"wcspbrk",2747},{"wcsrchr",2934},{"wcsrtombs",3276},{"wcsspn",2747},{"wcsstr",2747},
  {"wcstod",3364},{"wcstof",3369},{"wcstok",3374},{"wcstok_s",3374},{"wcstol",3380},{"wcstold",3364},{"wcstoll",3084},{"wcstombs",2752},{"wcstombs_s",3283},
  {"wcstoul",3380},{"wcstoull",3084},{"wcsxfrm",2752},{"wctob",2666},{"wctomb",2742},{"wmemchr",3126},{"wmemcmp",153},{"wmemcpy",2752},{"wmemcpy_s",3291},
  {"wmemmove",2752},{"wmemmove_s",3291},{"wmemset",3126},{"wprintf",3419},{"wsprintfA",3358},{"wsprintfW",3386},{"wvsprintfA",3424},{"wvsprintfW",3430},
};
static const u16 wow_cbs[]={      /* functions of programs that Windows calls */
  0,    /* 0: long (struct _EXCEPTION_POINTERS *) */
  5,    /* 1: long (struct HWND__ *, unsigned int, unsigned int, long) */
  12,    /* 2: unsigned long (union _LARGE_INTEGER, union _LARGE_INTEGER, union _LARGE_INTEGER, union _LARGE_INTEGER, unsigned long, unsigned long, void *, void *, void *) */
  24,    /* 3: void (void *) */
  28,    /* 4: unsigned long (void *) */
  32,    /* 5: int (struct HWND__ *, long) */
  37,    /* 6: int (struct HMONITOR__ *, struct HDC__ *, struct tagRECT *, long) */
  44,    /* 7: int (const struct tagLOGFONTA *, const struct tagTEXTMETRICA *, unsigned long, long) */
  51,    /* 8: int (struct _RTL_RUN_ONCE *, void *, void **) */
  58,    /* 9: void (struct tagHELPINFO *) */
  63,    /* 10: void (void *, struct _MIB_IPINTERFACE_ROW *, enum _MIB_NOTIFICATION_TYPE) */
  69,    /* 11: void (unsigned long, unsigned long, struct _OVERLAPPED *) */
  76,    /* 12: void (void *, unsigned char) */
  81,    /* 13: int (struct HWND__ *, unsigned int, long, long) */
  88,    /* 14: int (unsigned long) */
  92,    /* 15: void (struct HWND__ *, unsigned int, unsigned int, unsigned long) */
  99,    /* 16: void (void *, unsigned long, unsigned long) */
  105,    /* 17: long (int, unsigned int, long) */
  111,    /* 18: void (unsigned long, unsigned long, struct _OVERLAPPED *, unsigned long) */
  119,    /* 19: int (struct _exception *) */
  124,    /* 20: void (void *) */
  128,    /* 21: void (void) */
  131,    /* 22: void (const unsigned short *, const unsigned short *, const unsigned short *, unsigned int, unsigned int) */
  139,    /* 23: int (void) */
  142,    /* 24: void (void *, unsigned long, void *) */
  148,    /* 25: int (const void *, const void *) */
  153,    /* 26: int (void *, const void *, const void *) */
  159,    /* 27: void (int) */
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
  {0,12,24,4},{0,0,0,8},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{1,28,48,1},{1,0,0,1},{0,4,8,8},{1,12,16,1},{0,16,24,12},
  {0,0,0,4},{1,4,8,1},{1,0,0,1},{1,0,0,1},{1,0,0,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},
  {1,28,48,1},{1,32,56,1},{1,36,64,1},{3,0,0,4},{0,4,4,8},{1,12,16,1},{1,16,24,1},{0,20,32,8},{3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},
  {1,16,32,1},{0,20,40,4},{1,24,48,1},{1,28,56,1},{2,32,64,9},{0,36,72,4},{1,0,0,1},{0,4,8,12},{1,0,0,1},{1,4,8,1},{1,0,0,1},{1,4,8,1},
  {3,0,0,4},{0,4,4,8},{1,12,16,1},{0,16,24,280},{3,0,0,4},{0,4,4,8},{1,12,16,1},{0,16,24,540},{0,0,0,8},{1,8,8,1},{1,12,16,1},{0,16,24,4},
  {1,20,32,15},{0,0,0,4},{1,4,8,1},{3,0,0,4},{1,4,8,1},{0,8,16,24},{1,32,40,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,4},
  {2,20,40,13},{1,24,48,1},{0,28,56,4},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,4},{2,20,40,13},{1,24,48,1},{0,28,56,4},{1,0,0,1},
  {0,4,8,4},{1,8,16,1},{1,12,24,1},{0,16,32,2},{0,18,36,4},{1,22,40,1},{1,26,48,1},{1,0,0,1},{0,4,8,4},{1,8,16,1},{1,12,24,1},{0,16,32,2},
  {0,18,36,4},{1,22,40,1},{1,26,48,1},{1,0,0,1},{0,4,8,348},{1,0,0,1},{0,4,8,688},{3,0,0,4},{1,4,8,1},{0,8,16,528},{0,0,0,12},{1,12,16,1},
  {0,16,24,12},{1,28,40,1},{0,0,0,12},{1,12,16,1},{0,16,24,12},{1,28,40,1},{3,0,0,4},{0,4,4,12},{1,16,16,1},{0,20,24,4},{1,24,32,1},{0,0,0,8},
  {1,8,8,1},{0,12,16,8},{1,20,24,1},{3,0,0,4},{0,4,4,20},{1,24,24,1},{3,0,0,4},{0,4,4,20},{1,24,24,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},
  {1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{0,28,48,4},{1,32,56,1},{1,36,64,1},{1,40,72,1},{1,44,80,1},{0,48,88,4},{1,52,96,1},{1,56,104,1},
  {3,0,0,4},{0,4,4,4},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{0,28,48,4},{1,32,56,1},{1,36,64,1},{1,40,72,1},{1,44,80,1},
  {0,48,88,4},{1,52,96,1},{1,56,104,1},{3,0,0,4},{1,4,8,1},{0,8,16,12},{1,20,32,1},{0,24,40,480},{1,504,520,1},{3,0,0,4},{1,4,8,1},{0,8,16,20},
  {3,0,0,4},{1,4,8,1},{0,8,16,12},{1,20,32,1},{0,24,40,928},{1,952,968,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{0,12,16,4},{0,0,0,8},{1,8,8,1},
  {1,12,16,1},{0,0,0,16},{1,0,0,1},{1,4,8,1},{0,8,16,4},{1,12,24,1},{0,16,32,12},{0,0,0,4},{0,4,16,386},{0,390,4,4},{1,396,8,1},{0,0,0,4},
  {1,4,8,64},{0,0,0,4},{1,4,8,1},{0,8,16,24},{1,0,0,1},{1,4,8,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{0,0,0,16},{1,16,16,1},{1,20,24,1},
  {1,24,32,1},{1,28,40,1},{1,0,0,1},{1,4,8,1},{0,8,16,4},{1,12,24,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{1,16,32,1},{1,20,40,1},
  {1,24,48,1},{1,28,56,1},{1,32,64,1},{1,36,72,1},{0,40,80,8},{1,48,88,1},{1,52,96,1},{1,56,104,1},{1,60,112,1},{1,64,120,1},{1,68,128,1},{1,72,136,1},
  {1,76,144,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,20},{1,36,56,1},{1,40,64,1},{0,44,72,4},{1,0,0,1},{1,4,8,1},{0,8,16,20},
  {0,0,0,48},{1,48,48,1},{0,0,0,20},{1,20,24,1},{1,24,32,1},{0,28,40,16},{1,44,56,1},{0,0,0,20},{1,20,24,1},{0,0,0,12},{1,12,16,1},{1,16,24,1},
  {0,0,0,8},{1,8,8,1},{0,12,16,4},{1,16,24,1},{0,20,32,4},{1,24,40,1},{0,28,48,4},{1,0,0,1},{0,4,8,4},{1,8,16,1},{1,0,0,1},{1,4,8,1},
  {0,8,16,4},{1,0,0,1},{1,4,8,1},{1,8,16,1},{0,12,24,20},{1,32,48,1},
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
  {28,40,248,4},    /* 38: struct _PROCESS_HEAP_ENTRY */
  {8,16,252,2},    /* 39: struct ip_option_information */
  {4,8,254,1},    /* 40: struct _RTL_RUN_ONCE */
  {4,8,255,1},    /* 41: struct _RTL_CONDITION_VARIABLE */
  {4,16,256,1},    /* 42: struct _SINGLE_LIST_ENTRY */
  {40,72,257,10},    /* 43: struct _PROCESS_MEMORY_COUNTERS */
  {28,40,267,5},    /* 44: struct tagHELPINFO */
  {40,80,272,10},    /* 45: struct tagMSGBOXPARAMSW */
  {16,24,282,2},    /* 46: struct _KEY_VALUE_ENTRY */
  {8,16,284,2},    /* 47: struct _IO_STATUS_BLOCK */
  {8,16,286,2},    /* 48: struct _WIN32_MEMORY_RANGE_ENTRY */
  {296,304,288,4},    /* 49: struct tagPROCESSENTRY32 */
  {556,568,292,4},    /* 50: struct tagPROCESSENTRY32W */
  {80,152,296,5},    /* 51: struct _EXCEPTION_RECORD */
  {8,16,301,2},    /* 52: struct _UNICODE_STRING */
  {36,48,303,4},    /* 53: struct _AppBarData */
  {32,64,307,8},    /* 54: struct _browseinfoA */
  {32,64,315,8},    /* 55: struct _browseinfoW */
  {30,56,323,8},    /* 56: struct _SHFILEOPSTRUCTA */
  {30,56,331,8},    /* 57: struct _SHFILEOPSTRUCTW */
  {352,360,339,2},    /* 58: struct _SHFILEINFOA */
  {692,696,341,2},    /* 59: struct _SHFILEINFOW */
  {536,544,343,3},    /* 60: struct _SHSTOCKICONINFO */
  {32,48,346,4},    /* 61: struct _EXPLICIT_ACCESS_A */
  {32,48,350,4},    /* 62: struct _EXPLICIT_ACCESS_W */
  {28,40,354,5},    /* 63: struct tagMENUINFO */
  {24,32,359,4},    /* 64: struct _REASON_CONTEXT */
  {28,32,363,3},    /* 65: struct _SP_DEVINFO_DATA */
  {28,32,366,3},    /* 66: struct _SP_DEVICE_INTERFACE_DATA */
  {60,112,369,15},    /* 67: struct _SHELLEXECUTEINFOA */
  {60,112,384,15},    /* 68: struct _SHELLEXECUTEINFOW */
  {508,528,399,6},    /* 69: struct _NOTIFYICONDATAA */
  {28,40,405,3},    /* 70: struct _NOTIFYICONIDENTIFIER */
  {956,976,408,6},    /* 71: struct _NOTIFYICONDATAW */
  {16,24,414,4},    /* 72: struct tagTRACKMOUSEEVENT */
  {16,24,418,3},    /* 73: struct tagVARIANT */
  {16,16,421,1},    /* 74: struct MEM_EXTENDED_PARAMETER */
  {28,48,422,5},    /* 75: struct _MEMORY_BASIC_INFORMATION */
  {400,408,427,4},    /* 76: struct WSAData */
  {260,520,431,2},    /* 77: struct fd_set */
  {32,40,433,3},    /* 78: struct _exception */
  {8,16,436,2},    /* 79: struct localeinfo_struct */
  {12,24,438,3},    /* 80: struct _onexit_table_t */
  {32,48,441,5},    /* 81: struct addrinfo */
  {16,32,446,4},    /* 82: struct hostent */
  {80,152,450,19},    /* 83: struct lconv */
  {48,80,469,8},    /* 84: struct tagCREATESTRUCTW */
  {28,40,477,3},    /* 85: struct tagWINDOWPOS */
  {52,56,480,2},    /* 86: struct tagNCCALCSIZE_PARAMS */
  {48,64,482,5},    /* 87: struct tagDRAWITEMSTRUCT */
  {24,32,487,2},    /* 88: struct tagMEASUREITEMSTRUCT */
  {20,32,489,3},    /* 89: struct tagDELETEITEMSTRUCT */
  {32,56,492,7},    /* 90: struct tagCOMPAREITEMSTRUCT */
  {12,24,499,3},    /* 91: struct tagCOPYDATASTRUCT */
  {12,24,502,3},    /* 92: struct tagNMHDR */
  {36,56,505,5},    /* 93: struct tagMDICREATESTRUCTW */
};
enum {WS_RTL_SRWLOCK=0,WS_EXCEPTION_POINTERS=1,WS_tagPAINTSTRUCT=2,WS_TRUSTEE_W=3,WS_TRUSTEE_A=4,WS_OVERLAPPED=5,WS_tagCHOOSECOLORA=6,WS_tagCHOOSEFONTA=7,WS_COSERVERINFO=8,WS_tagMULTI_QI=9,WS_tagSOLE_AUTHENTICATION_SERVICE=10,WS_tagBITMAP=11,WS_tagLOGBRUSH=12,WS_SECURITY_ATTRIBUTES=13,WS_ICONINFO=14,WS_STARTUPINFOA=15,WS_PROCESS_INFORMATION=16,WS_STARTUPINFOW=17,WS_SID_AND_ATTRIBUTES=18,WS_RTL_CRITICAL_SECTION=19,WS_tagMSG=20,WS_FLASHWINFO=21,WS_addrinfoW=22,WS_IP_ADAPTER_ADDRESSES_LH=23,WS_tagGCP_RESULTSW=24,WS_tagWNDCLASSA=25,WS_tagWNDCLASSEXA=26,WS_tagWNDCLASSEXW=27,WS_tagWNDCLASSW=28,WS_SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX=29,WS_tagMENUITEMINFOA=30,WS_tagMENUITEMINFOW=31,WS_SYSTEM_INFO=32,WS_tagOFNA=33,WS_tagOFNW=34,WS_OUTLINETEXTMETRICA=35,WS_OVERLAPPED_ENTRY=36,WS_MEMORYSTATUS=37,WS_PROCESS_HEAP_ENTRY=38,WS_ip_option_information=39,WS_RTL_RUN_ONCE=40,WS_RTL_CONDITION_VARIABLE=41,WS_SINGLE_LIST_ENTRY=42,WS_PROCESS_MEMORY_COUNTERS=43,WS_tagHELPINFO=44,WS_tagMSGBOXPARAMSW=45,WS_KEY_VALUE_ENTRY=46,WS_IO_STATUS_BLOCK=47,WS_WIN32_MEMORY_RANGE_ENTRY=48,WS_tagPROCESSENTRY32=49,WS_tagPROCESSENTRY32W=50,WS_EXCEPTION_RECORD=51,WS_UNICODE_STRING=52,WS_AppBarData=53,WS_browseinfoA=54,WS_browseinfoW=55,WS_SHFILEOPSTRUCTA=56,WS_SHFILEOPSTRUCTW=57,WS_SHFILEINFOA=58,WS_SHFILEINFOW=59,WS_SHSTOCKICONINFO=60,WS_EXPLICIT_ACCESS_A=61,WS_EXPLICIT_ACCESS_W=62,WS_tagMENUINFO=63,WS_REASON_CONTEXT=64,WS_SP_DEVINFO_DATA=65,WS_SP_DEVICE_INTERFACE_DATA=66,WS_SHELLEXECUTEINFOA=67,WS_SHELLEXECUTEINFOW=68,WS_NOTIFYICONDATAA=69,WS_NOTIFYICONIDENTIFIER=70,WS_NOTIFYICONDATAW=71,WS_tagTRACKMOUSEEVENT=72,WS_tagVARIANT=73,WS_MEM_EXTENDED_PARAMETER=74,WS_MEMORY_BASIC_INFORMATION=75,WS_WSAData=76,WS_fd_set=77,WS_exception=78,WS_localeinfo_struct=79,WS_onexit_table_t=80,WS_addrinfo=81,WS_hostent=82,WS_lconv=83,WS_tagCREATESTRUCTW=84,WS_tagWINDOWPOS=85,WS_tagNCCALCSIZE_PARAMS=86,WS_tagDRAWITEMSTRUCT=87,WS_tagMEASUREITEMSTRUCT=88,WS_tagDELETEITEMSTRUCT=89,WS_tagCOMPAREITEMSTRUCT=90,WS_tagCOPYDATASTRUCT=91,WS_tagNMHDR=92,WS_tagMDICREATESTRUCTW=93};
static const struct { u8 n; const char *names; } wow_pops[]={      /* functions that Willows does not have: words of arguments, names */
  {0,
   " AllocConsole AllowForegroundActivation AnyLinkedFonts AnyPopup BaseAttachCompleteThunk BaseDumpAppcompatCache BaseDumpAppcompatCacheWorker BaseFlushAppcompatCache "
   "BaseFlushAppcompatCacheWorker BaseInitAppcompatCacheSupport BaseInitAppcompatCacheSupportWorker BaseIsAppcompatInfrastructureDisabled "
   "BaseIsAppcompatInfrastructureDisabledWorker BaseWriteErrorElevationRequiredEvent BufferedPaintInit BufferedPaintUnInit CM_Apply_PowerScheme CM_Get_Version "
   "CM_Request_Eject_PC CanUserWritePwrScheme CancelShutdown CeipIsOptedIn CheckAllowDecryptedRemoteDestinationPolicy CheckDBCSEnabledExt ClientThreadSetup "
   "CloseLsaPerformanceData CloseProfileUserMapping CoAddRefServerProcess CoBuildVersion CoFreeAllLibraries CoGetCurrentProcess CoHandlePriorityEventsFromMessagePump "
   "CoImpersonateClient CoReleaseServerProcess CoResumeClassObjects CoRevertToSelf CoRevokeMallocSpy CoSuspendClassObjects CoTestCancel CommDlgExtendedError "
   "CountClipboardFormats CreateDirectoryJunctionsForSystem CreateSocketHandle CreateThreadpoolCleanupGroup CreateTimerQueue CredProfileLoaded CredProfileUnloaded "
   "CtxInitUser32 D3DKMTCheckExclusiveOwnership D3DKMTVailConnect D3DKMTVailDisconnect DAD_DragLeave DdQueryVisRgnUniqueness DevicePowerClose DisableProcessWindowsGhosting "
   "DllCanUnloadNow DllRegisterServer DllUnregisterServer DoConnectoidsExist DoSoundConnect DoSoundDisconnect DwmCreatedBitmapRemotingOutput DwmFlush "
   "DwmGetRemoteSessionOcclusionEvent DwmGetRemoteSessionOcclusionState DwmKernelShutdown DwmKernelStartup DwmStopRedirection DwmpEnableDDASupport EnableOneCoreTransformMode "
   "EndMenu EngCreateClip EngCreateSemaphore FlushProcessWriteBuffers ForceNexusLookup GdiAddInitialFonts GdiCurrentProcessSplWow64 GdiEntry13 GdiGetBatchLimit GdiInitSpool "
   "GdiIsTrackingEnabled GdiIsUMPDSandboxingEnabled GdiLoadType1Fonts GdiProcessSetup GdiQueryTable GdiSupportsFontChangeEvent GdipCreateHalftonePalette "
   "GetActiveProcessorGroupCount GetAdapterOrderMap GetClipboardSequenceNumber GetClipboardViewer GetComPlusPackageInstallStatus GetConsoleAliasExesLengthA "
   "GetConsoleAliasExesLengthW GetConsoleInputWaitHandle GetCurrentPackageVirtualizationContext GetCurrentThreadCompartmentId GetCursor GetDefaultCompartmentId "
   "GetEUDCTimeStamp GetEnabledXStateFeatures GetErrorMode GetInputDesktop GetInputState GetKBCodePage GetMUILanguage GetMaximumProcessorGroupCount GetMenuCheckMarkDimensions "
   "GetNumberOfConsoleFonts GetOpenClipboardWindow GetProgmanWindow GetShellChangeNotifyWindow GetShellWindow GetSystemDEPPolicy GetSystemDefaultUILanguage GetTaskmanWindow "
   "GetThemeAppProperties GetThreadDpiHostingBehavior GetThreadEnabledXStateFeatures GetThreadErrorMode GetUnpredictedMessagePos GetUrlmonThreadNotificationHwnd "
   "GetWPAOACSupportLevel IEGetUserPrivateNamespaceName I_CryptAllocTls I_ScIsSecurityProcess Icmp6CreateFile ImageList_EndDrag ImmCreateContext InSendMessage InitDManipHook "
   "InitNetworkAddressControl InitSecurityInterfaceA InitSecurityInterfaceW InternetClearAllPerSiteCookieDecisions IsAppThemed IsCompositionActive IsInternetESCEnabled "
   "IsMouseInPointerEnabled IsOneCoreTransformMode IsProcess16Bit IsProcessRestricted IsProfilesEnabled IsPwrHibernateAllowed IsPwrShutdownAllowed IsPwrSuspendAllowed "
   "IsQueueAttached IsSETEnabled IsSystemResumeAutomatic IsThemeActive IsTimeZoneRedirectionEnabled IsUserAdmin IsWow64Message LoadAppInitDlls LoadLocalFonts LoadRemoteFonts "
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
   "ClearCustData CloseCodeAuthzLevel CloseCompartment CloseConsoleHandle CloseEncryptedFileRaw CloseEnhMetaFile CloseEventLog CloseFigure CloseGestureInfoHandle "
   "CloseGetIPPhysicalInterfaceForDestination CloseIoRing CloseMetaFile ClosePackageInfo ClosePrinter ClosePseudoConsole CloseServiceHandle CloseState CloseThemeData "
   "CloseThreadWaitChainSession CloseThreadpool CloseThreadpoolCleanupGroup CloseThreadpoolIo CloseThreadpoolTimer CloseThreadpoolWait CloseThreadpoolWork "
   "CloseTouchInputHandle CloseWindow CmdBatNotification CoAllowUnmarshalerCLSID CoDisableCallCancellation CoDisconnectContext CoEnableCallCancellation CoFileTimeNow "
   "CoFreeLibrary CoGetCallerTID CoGetContextToken CoGetCurrentLogicalThreadId CoGetProcessIdentifier CoGetState CoInternetGetMobileBrowserAppCompatMode "
   "CoInternetGetMobileBrowserForceDesktopMode CoInternetSetMobileBrowserAppCompatMode CoInternetSetMobileBrowserForceDesktopMode CoInvalidateRemoteMachineBindings "
   "CoIsHandlerConnected CoIsOle1Class CoPopServiceDomain CoPushServiceDomain CoQueryReleaseObject CoRegisterActivationFilter CoRegisterMallocSpy CoRegisterSurrogate "
   "CoReleaseMarshalData CoRetireServer CoRevokeClassObject CoSetCancelObject CoSetMessageDispatcher CoSetState CoUnloadingWOW CoVrfCheckThreadState CoVrfGetThreadState "
   "CoVrfReleaseThreadState ComPs_NdrDllCanUnloadNow ConsoleIMERoutine ConvertDefaultLocale ConvertNLSDayOfWeekToWin32DayOfWeek CreateActCtxA CreateActCtxW "
   "CreateActCtxWWorker CreateAntiMoniker CreateAnycastIpAddressEntry CreateColorSpaceA CreateColorSpaceW CreateCompartment CreateDataAdviseHolder "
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
   "DeleteIPAddress DeleteIpForwardEntry DeleteIpForwardEntry2 DeleteIpNetEntry DeleteIpNetEntry2 DeleteMetaFile DeletePrinter DeletePrinterConnectionA "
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
   "FindVolumeMountPointClose FixSlashesAndColonW FlattenPath FlushEfsCache FlushIpNetTable FlushIpPathTable FontIsLinked ForceSyncFgPolicy FreeAddrInfoEx FreeAddrInfoExW "
   "FreeContextBuffer FreeCredentialsHandle FreeDnsSettings FreeEncryptedFileKeyInfo FreeEncryptedFileMetadata FreeEncryptionCertificateHashList FreeGPOListA FreeGPOListW "
   "FreeInterfaceDnsSettings FreeMRUList FreeMemoryJobObject FreeP3PObject FreePrintPropertyValue FreePrinterNotifyInfo FreeResource FreeVirtualBuffer GdiCleanCacheDC "
   "GdiConvertAndCheckDC GdiConvertBitmap GdiConvertBrush GdiConvertDC GdiConvertEnhMetaFile GdiConvertFont GdiConvertMetaFilePict GdiConvertPalette GdiConvertRegion "
   "GdiConvertToDevmodeW GdiCreateLocalEnhMetaFile GdiCreateLocalMetaFilePict GdiDeleteLocalDC GdiDeleteSpoolFileHandle GdiEndDocEMF GdiGetBitmapBitsSize GdiGetCodePage "
   "GdiGetDC GdiGetLocalBrush GdiGetLocalDC GdiGetLocalFont GdiGetPageCount GdiInitializeLanguagePack GdiIsMetaFileDC GdiIsMetaPrintDC GdiIsPlayMetafileDC GdiIsScreenDC "
   "GdiReleaseDC GdiReleaseLocalDC GdiSetAttrs GdiSetBatchLimit GdiSetLastError GdiStartPageEMF GdiSwapBuffers GdiTrackHCreate GdiTrackHDelete GdiValidateHandle GdipAlloc "
   "GdipClearPathMarkers GdipClosePathFigure GdipClosePathFigures GdipCreateImageAttributes GdipCreateMatrix GdipCreateRegion GdipDeleteBrush GdipDeleteCachedBitmap "
   "GdipDeleteCustomLineCap GdipDeleteFont GdipDeleteFontFamily GdipDeleteGraphics GdipDeleteMatrix GdipDeletePath GdipDeletePathIter GdipDeletePen "
   "GdipDeletePrivateFontCollection GdipDeleteRegion GdipDeleteStringFormat GdipDisposeImage GdipDisposeImageAttributes GdipFree GdipGetGenericFontFamilyMonospace "
   "GdipGetGenericFontFamilySansSerif GdipGetGenericFontFamilySerif GdipImageForceValidation GdipInvertMatrix GdipNewInstalledFontCollection GdipNewPrivateFontCollection "
   "GdipPathIterRewind GdipResetClip GdipResetLineTransform GdipResetPageTransform GdipResetPath GdipResetPathGradientTransform GdipResetPenTransform "
   "GdipResetTextureTransform GdipResetWorldTransform GdipReversePath GdipSetEmpty GdipSetInfinite GdipSetPathMarker GdipStartPathFigure GdipStringFormatGetGenericDefault "
   "GdipStringFormatGetGenericTypographic GdiplusNotificationHook GdiplusNotificationUnhook GdiplusShutdown GetActiveProcessorCount GetActivePwrScheme GetAddSitesFileUrl "
   "GetAddrInfoExCancel GetAddrInfoExOverlappedResult GetAnycastIpAddressEntry GetAppCompatFlags2 GetArcDirection GetAutoRotationState GetBitmapAttributes "
   "GetBitmapDpiScaleValue GetBrushAttributes GetBufferedPaintDC GetBufferedPaintTargetDC GetCIMSSM GetCaretPos GetColorSpace GetConsoleAliasesLengthA "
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
   "GetNumberOfConsoleMouseButtons GetNumberOfInterfaces GetP3PRequestStatus GetPolyFillMode GetPrintExecutionData GetProcessDefaultLayout GetProcessHandleFromHwnd "
   "GetProcessUserModeExceptionPolicy GetProcessVersion GetProfileType GetPropertyName GetPwrCapabilities GetSendMessageReceiver GetSessionCompartmentId GetSiteSidFromToken "
   "GetSiteSidFromUrl GetSpoolFileHandle GetSystemDpiForProcess GetSystemPaletteUse GetTapeStatus GetTcpStatistics GetTeredoPort GetTextCharacterExtra GetTextCharset "
   "GetTopLevelWindow GetTopWindow GetTraceLoggerHandle GetTrusteeFormA GetTrusteeFormW GetTrusteeNameA GetTrusteeNameW GetTrusteeTypeA GetTrusteeTypeW GetUdpStatistics "
   "GetUnicastIpAddressEntry GetUserGeoID GetVarConversionLocaleSetting GetWinStationInfo GetWindowContextHelpId GetWindowDpiAwarenessContext GetWindowDpiHostingBehavior "
   "GetWindowTheme GhostWindowFromHungWindow GlobalAddAtomA GlobalAddAtomW GlobalCompact GlobalDeleteAtom GlobalFindAtomA GlobalFindAtomW GlobalFix GlobalFlags GlobalHandle "
   "GlobalSize GlobalUnWire GlobalUnfix GlobalWire Heap32Next HeapDestroy HeapLock HeapUnlock HlinkGoBack HlinkGoForward HttpCloseDependencyHandle "
   "HttpIndicatePageLoadComplete HttpPushClose HungWindowFromGhostWindow IEInstallScope ILClone ILCloneFirst ILCreateFromPath ILFindLastID ILGetNext ILGetSize ILRemoveLastID "
   "IMPQueryIMEA IMPQueryIMEW IStream_Reset IUnknown_AtomicRelease IUnknown_HasFocusIO I_BrowserResetNetlogonState I_BrowserResetStatistics I_CryptAddRefLruEntry "
   "I_CryptAllocTlsEx I_CryptDetachTls I_CryptDisableLruOfEntries I_CryptEnumMatchingLruEntries I_CryptGetAsn1Decoder I_CryptGetAsn1Encoder I_CryptGetDefaultCryptProv "
   "I_CryptGetLruEntryData I_CryptGetLruEntryIdentifier I_CryptGetOssGlobal I_CryptGetTls I_CryptReleaseLruEntry I_CryptUninstallAsn1Module I_CryptUninstallOssGlobal "
   "I_CryptUnregisterSmartCardStore I_NetDfsIsThisADomainName ImageList_DestroyShared ImageList_DragLeave ImageList_DragShowNolock ImageList_DrawIndirect ImageList_Duplicate "
   "ImageList_GetBkColor ImageList_GetFlags ImageList_Read ImmActivateLayout ImmCreateIMCC ImmDestroyContext ImmDestroyIMCC ImmDestroySoftKeyboard ImmDisableIME ImmDisableIme "
   "ImmDisableTextFrameService ImmFreeLayout ImmGenerateMessage ImmGetAppCompatFlags ImmGetDefaultIMEWnd ImmGetIMCCLockCount ImmGetIMCCSize ImmGetIMCLockCount "
   "ImmGetOpenStatus ImmGetVirtualKey ImmIMPQueryIMEA ImmIMPQueryIMEW ImmIsIME ImmLoadIME ImmLockClientImc ImmLockIMC ImmLockIMCC ImmLockImeDpi "
   "ImmPutImeMenuItemsIntoMappedFile ImmUnlockClientImc ImmUnlockIMC ImmUnlockIMCC ImmUnlockImeDpi ImmWINNLSGetEnableStatus ImmWINNLSGetIMEHotkey ImpersonateAnonymousToken "
   "ImpersonateLoggedOnUser ImpersonateNamedPipeClient ImpersonateSecurityContext ImportCookieFileA ImportCookieFileW InSendMessageEx InitAtomTable InitMUILanguage "
   "InitializeCompartmentEntry InitializeFlatSB InitializeIpForwardEntry InitializeIpInterfaceEntry InitializeLpkHooks InitializeProcessForWsWatch "
   "InitializeUnicastIpAddressEntry InitializeWin32EntryTable InstallApplication InstallELAMCertificateInfo InternalCreateIpForwardEntry InternalCreateIpNetEntry "
   "InternalDeleteIpForwardEntry InternalDeleteIpNetEntry InternalDeleteObject InternalIcmpCreateFileEx InternalSetIfEntry InternalSetIpForwardEntry InternalSetIpNetEntry "
   "InternalSetIpStats InternalSetTcpEntry InternalSetTeredoPort InternetAttemptConnect InternetAutodialHangup InternetFreeProxyInfoList InternetInitializeAutoProxyDll "
   "InternetUnlockRequestFile IpReleaseAddress IpRenewAddress IsAdminOverrideActive IsAsyncMoniker IsBadCodePtr IsCharAlphaNumericA IsCharAlphaNumericW IsCharAlphaW "
   "IsCharLowerA IsCharLowerW IsCharSpaceA IsCharSpaceW IsCharUpperA IsCharUpperW IsDBCSLeadByte IsDWORDProperty IsEnclaveTypeSupported IsGUIThread IsHungAppWindow "
   "IsImmersiveProcess IsInDesktopWindowBand IsLFNDrive IsLFNDriveA IsLFNDriveW IsLoggingEnabledA IsLoggingEnabledW IsNativeVhdBoot IsNetDrive IsServerSideWindow "
   "IsStringProperty IsThemeDialogTextureEnabled IsThreadMessageQueueAttached IsThreadTSFEventAware IsThreadpoolTimerSet IsTokenRestricted IsTokenUntrusted IsTopLevelWindow "
   "IsUserCetAvailableInEnvironment IsValidIid IsValidInterface IsValidLocaleName IsWinEventHookInstalled IsWindowArranged IsWindowInDestroy IsWindowRedirectedForPrint "
   "IsWindowUnicode K32EmptyWorkingSet K32InitializeProcessForWsWatch LeaveCriticalPolicySection LoadCursorFromFileA LoadCursorFromFileW LocalCompact LocalFlags LocalHandle "
   "LocalLock LocalSize LocalUnlock LockServiceDatabase LockSetForegroundWindow LockWindowStation LockWindowUpdate LpkInitialize LsaClearAuditLog LsaClose LsaConnectUntrusted "
   "LsaDelete LsaDeregisterLogonProcess LsaDisableUserArso LsaEnableUserArso LsaFreeReturnBuffer LsaGetDeviceRegistrationInfo LsaIsUserArsoAllowed LsaNtStatusToWinError "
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
   "StrokePath SubmitThreadpoolWork SvchostPushServiceGlobals SwapMouseButton SystemFunction035 TermsrvDeleteKey TermsrvSyncUserIniFileExt TrimVirtualBuffer UTUnRegister "
   "UnRegisterForPrintAsyncNotifications UnhookWinEvent UninitializeFlatSB UnloadKeyboardLayout UnloadNetworkFonts UnlockServiceDatabase UnlockWindowStation "
   "UnregisterBadMemoryNotification UnregisterDeviceNotification UnregisterGPNotification UnregisterPowerSettingNotification UnregisterSuspendResumeNotification "
   "UnregisterTouchWindow UnregisterWaitUntilOOBECompleted UpdateCalendarDayOfWeek UpdatePerUserSystemParameters UpdateUrlCacheContentPath UrlCacheCloseEntryHandle "
   "UrlCacheFreeEntryInfo UrlGetLocationA UrlGetLocationW UrlIsNoHistoryA UrlIsNoHistoryW UrlIsOpaqueA UrlIsOpaqueW User32InitializeImmEntryTable UserBSTR_free_inst "
   "UserBSTR_free_local UserEXCEPINFO_free_inst UserEXCEPINFO_free_local UserHWND_free_inst UserHWND_free_local UserMSG_free_inst UserMSG_free_local UserRealizePalette "
   "UserVARIANT_free_inst UserVARIANT_free_local VDMOperationStarted VerifyCatalogFile VerifyConsoleIoHandle VkKeyScanA VkKeyScanW WINNLSGetEnableStatus WINNLSGetIMEHotkey "
   "WNetClearConnections WNetCloseEnum WNetConnectionDialog1A WNetConnectionDialog1W WNetDisconnectDialog1A WNetDisconnectDialog1W WNetFMXGetPermCaps WNetGetFormatNameProc "
   "WNetGetSearchDialog WNetSupportGlobalEnum WOWAppExit WSACancelAsyncRequest WSAInstallServiceClassA WSAInstallServiceClassW WSALookupServiceEnd WSARemoveServiceClass "
   "WSASetBlockingHook WSAUnadvertiseProvider WSApSetPostRoutine WSCUnInstallNameSpace WTSCloseServer WTSFreeMemory WTSOpenServerA WTSOpenServerW WTSStopRemoteControlSession "
   "WTSUnRegisterSessionNotification WTSVirtualChannelClose WTSVirtualChannelPurgeInput WTSVirtualChannelPurgeOutput WahCloseApcHelper WahCloseHandleHelper "
   "WahCloseNotificationHandleHelper WahCreateHandleContextTable WahDestroyHandleContextTable WahNotifyAllProcesses WahOpenApcHelper WahOpenHandleHelper "
   "WahOpenNotificationHandleHelper WdtpInterfacePointer_UserFree WerRegisterAppLocalDump WerSetFlags WerSetFlagsWorker WerUnregisterAdditionalProcess "
   "WerUnregisterCustomMetadata WerUnregisterExcludedMemoryBlock WerUnregisterFile WerUnregisterFileWorker WerUnregisterMemoryBlock WerUnregisterMemoryBlockWorker "
   "WerpInitiateRemoteRecovery WerpNotifyUseStringResource WidenPath Win32DeleteFile WinHttpCloseHandle WinHttpConnectionFreeNameList WinHttpConnectionFreeProxyInfo "
   "WinHttpConnectionFreeProxyList WinHttpConnectionGetNameList WinHttpFreeProxyResult WinHttpFreeProxyResultEx WinHttpFreeProxySettings WinHttpGetDefaultProxyConfiguration "
   "WinHttpGetIEProxyConfigForCurrentUser WinHttpSetDefaultProxyConfiguration WinHttpSetProxySettingsPerUser WmiCloseBlock WmiFreeBuffer Wow64DisableWow64FsRedirection "
   "Wow64EnableWow64FsRedirection Wow64RevertWow64FsRedirection Wow64SuspendThread WriteCabinetState WriteGlobalPwrPolicy WriteHitLogging WspiapiFreeAddrInfo "
   "WspiapiLegacyFreeAddrInfo WspiapiLoad WspiapiStrdup ZombifyActCtx ZombifyActCtxWorker ZonesReInit getprotobyname getprotobynumber joyConfigChanged joyReleaseCapture "
   "lstrlen mciDriverYield mciExecute mciFreeCommandResource mciGetCreatorTask mciGetDeviceIDA mciGetDeviceIDW mciGetDriverData midiInClose midiInReset midiInStart midiInStop "
   "midiOutClose midiOutReset midiStreamClose midiStreamPause midiStreamRestart midiStreamStop mixerClose mmTaskBlock mmTaskSignal pSetupCenterWindowRelativeToParent "
   "pSetupDoesUserHavePrivilege pSetupDuplicateString pSetupFree pSetupGetCurrentDriverSigningPolicy pSetupGetFileTitle pSetupGetQueueFlags pSetupGetRealSystemTime "
   "pSetupIsBiDiLocalizedSystemEx pSetupIsGuidNull pSetupMakeSurePathExists pSetupMalloc pSetupOutOfMemory pSetupSetGlobalFlags pSetupStringTableDestroy "
   "pSetupStringTableDuplicate pSetupVerifyCatalogFile pSetupVerifyQueuedCatalogs pldcGet timeKillEvent waveInClose waveInReset waveInStart waveInStop waveOutBreakLoop "
   "winmmSetDebugLevel "},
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
   "CheckEscapesW CheckForHiberboot CheckForReadOnlyResource CheckProcessForClipboardAccess CheckRemoteDebuggerPresent CheckWindowThreadDesktop ChrCmpIA ChrCmpIW "
   "ClearBitmapAttributes ClearBrushAttributes ClearEventLogA ClearEventLogW ClosePrivateNamespace CloseSpoolFileHandle CloseTrace CoAllowSetForegroundWindow CoCancelCall "
   "CoCopyProxy CoCreateFreeThreadedMarshaler CoDeactivateObject CoDisconnectObject CoFreeUnusedLibrariesEx CoGetApartmentID CoGetCallContext CoGetCallState CoGetComCatalog "
   "CoGetMalloc CoGetModuleType CoGetObjectContext CoGetPSClsid CoGetSystemSecurityPermissions CoGetTreatAsClass CoInitializeWOW CoInternetIsFeatureEnabled CoLoadLibrary "
   "CoMarshalHresult CoQueryAuthenticationServices CoReactivateObject CoRegisterChannelHook CoRegisterInitializeSpy CoRegisterMessageFilter CoRegisterPSClsid "
   "CoRegisterSurrogateEx CoRevokeInitializeSpy CoSwitchCallContext CoTreatAsClass CoUnmarshalHresult CompleteAuthToken ConnectToPrinterDlg ControlMagnification "
   "ConvertCalDateTimeToSystemTime ConvertCompartmentGuidToId ConvertCompartmentIdToGuid ConvertInterfaceAliasToLuid ConvertInterfaceGuidToLuid ConvertInterfaceLuidToIndex "
   "ConvertInterfaceNameToLuidA ConvertInterfaceNameToLuidW ConvertIpv4MaskToLength ConvertLengthToIpv4Mask ConvertStringToGuidA ConvertStringToGuidW "
   "ConvertStringToInterfacePhysicalAddress CopyBindInfo CopyEnhMetaFileA CopyEnhMetaFileW CopyMetaFileA CopyMetaFileW CopyStgMedium CreateBindCtx CreateBoundaryDescriptorA "
   "CreateBoundaryDescriptorW CreateClassMoniker CreateDIBPatternBrush CreateDIBPatternBrushPt CreateFileMoniker CreateOPMProtectedOutput CreateObjrefMoniker "
   "CreatePackageVirtualizationContext CreatePointerMoniker CreatePrinterIC CreateTraceInstanceId CreateUrlCacheGroup CredGetSessionTypes CredIsProtectedA CredIsProtectedW "
   "CredWriteA CredWriteW CredpConvertOneCredentialSize CryptCreateAsyncHandle CryptFreeOIDFunctionAddress CryptInitOIDFunctionSet CryptMemRealloc CryptObjectLocatorRelease "
   "CryptRegisterOIDInfo CryptSIPGetCaps CryptSIPRemoveSignedDataMsg CryptSIPVerifyIndirectData CryptSetProviderA CryptSetProviderU CryptSetProviderW CtfImmGenerateMessage "
   "CtfImmGetIMEFileName CtfImmSetDefaultRemoteKeyboardLayout CtfImmTIMActivate CveEventWrite D3DKMTGetPresentQueueEvent D3DKMTGetProcessSchedulingPriorityClass "
   "D3DKMTNetDispQueryMiracastDisplayDeviceStatus D3DKMTNetDispStartMiracastDisplayDevice D3DKMTNetDispStopMiracastDisplayDevice D3DKMTSetProcessSchedulingPriorityClass "
   "D3DKMTVailPromoteCompositionSurface DAD_DragMove DAD_SetDragImage DDCCIGetCapabilitiesStringLength DDCCIGetTimingReport DPA_Clone DPA_CreateEx DPA_DeletePtr DPA_GetPtr "
   "DPA_GetPtrIndex DPA_Grow DSA_Create DSA_DeleteItem DSA_GetItemPtr DdDestroyFullscreenSprite DdNotifyFullscreenSpriteUpdate DdeAccessData DdeCmpStringHandles "
   "DdeFreeStringHandle DdeKeepStringHandle DdeQueryNextServer DeactivateActCtx DeactivateActCtxWorker DecryptFileA DecryptFileW DelayLoadFailureHook DeleteAce "
   "DeleteAppContainerProfileInternal DeleteFileTransactedA DeleteFileTransactedW DeleteFormA DeleteFormW DeleteGroup DeletePersistentTcpPortReservation "
   "DeletePersistentUdpPortReservation DeletePrinterDataA DeletePrinterDataW DeletePrinterKeyA DeletePrinterKeyW DeleteTimerQueueEx DeleteUrlCacheContainerA "
   "DeleteUrlCacheContainerW DeriveAppContainerSidFromAppContainerName DestroyDCompositionHwndTarget DevicePropertySheets DisableMediaSense DllDebugObjectRPCHook DllInstall "
   "DoEnvironmentSubstA DoEnvironmentSubstW DocumentPropertySheets DragAcceptFiles DragQueryPoint DriverStoreEnumDriverPackageA DriverStoreEnumDriverPackageW DsGetSiteNameA "
   "DsGetSiteNameW DsRoleCancel DsRoleIfmHandleFree DupWideToAnsi DuplicatePackageVirtualizationContext DwmEnableBlurBehindWindow DwmExtendFrameIntoClientArea "
   "DwmGetColorizationColor DwmGetCompositionTimingInfo DwmGetGraphicsStreamClient DwmGetGraphicsStreamTransformHint DwmQueryThumbnailSourceSize DwmSetDxFrameDuration "
   "DwmSetPresentParameters DwmShowContact DwmStartRedirection DwmTransitionOwnedWindow DwmUpdateThumbnailProperties DwmValidateWindow DwmpAllocateSecurityDescriptor "
   "DwmpDxUnbindSwapChain ElfBackupEventLogFileA ElfBackupEventLogFileW ElfChangeNotify ElfClearEventLogFileA ElfClearEventLogFileW ElfNumberOfRecords ElfOldestRecord "
   "EnableHookObject EnableProcessOptionalXStateFeatures EnableRouter EnableThemeDialogTexture EncryptionDisable EndBufferedAnimation EndBufferedPaint EndDeferWindowPosEx "
   "EndPanningFeedback EndUpdateResourceA EndUpdateResourceW EngGetCurrentCodePage EngQueryEMFInfo EnterSynchronizationBarrier EnumPageFilesA EnumPageFilesW EnumPropsA "
   "EnumPropsW EnumPwrSchemes EnumSystemCodePagesA EnumSystemCodePagesW EnumSystemLocalesA EnumWindowStationsA EnumWindowStationsW EnumWindows EnumerateSecurityPackagesA "
   "EnumerateSecurityPackagesW EscapeCommFunction EudcUnloadLinkW EventActivityIdControl EventUnregister ExcludeUpdateRgn ExitVDM ExportCookieFileA ExportCookieFileW "
   "ExtendVirtualBuffer Extract FDSA_DeleteItem FONTOBJ_cGetAllGlyphHandles FONTOBJ_pQueryGlyphAttrs FONTOBJ_pvTrueTypeFontFile FatalAppExitA FatalAppExitW "
   "FileBearsMarkOfTheWeb FileEncryptionStatusA FileEncryptionStatusW FileTimeToLocalFileTime FindFirstFreeAce FindFirstVolumeA FindFirstVolumeW FindMediaType FindNextStreamW "
   "FindWindowW FlatSB_GetScrollPos FlushIpNetTable2 FmtIdToPropStgName FreeDDElParam FreeIconList FreeLibraryWhenCallbackReturns FreePrintNamedPropertyArray "
   "FreePropVariantArray FrostCrashedWindow FtpCreateDirectoryA FtpCreateDirectoryW FtpDeleteFileA FtpDeleteFileW FtpGetFileSize FtpRemoveDirectoryA FtpRemoveDirectoryW "
   "FtpSetCurrentDirectoryA FtpSetCurrentDirectoryW GUIDFormatToGlobalPowerPolicy GUIDFormatToPowerPolicy GdiAddGlsBounds GdiArtificialDecrementDriver GdiDllInitialize "
   "GdiEndPageEMF GdiGetEntry GdiRealizationInfo GdiResetDCEMF GdiSetPixelFormat GdiSetServerAttr GdiStartDocEMF GdipBeginContainer2 GdipBitmapUnlockBits GdipCloneBrush "
   "GdipCloneCustomLineCap GdipCloneFont GdipCloneFontFamily GdipCloneImage GdipCloneImageAttributes GdipCloneMatrix GdipClonePath GdipClonePen GdipCloneRegion "
   "GdipCloneStringFormat GdipCreateBitmapFromDirectDrawSurface GdipCreateBitmapFromFile GdipCreateBitmapFromFileICM GdipCreateBitmapFromHICON GdipCreateBitmapFromStream "
   "GdipCreateBitmapFromStreamICM GdipCreateFontFromDC GdipCreateFromHDC GdipCreateFromHWND GdipCreateFromHWNDICM GdipCreateHICONFromBitmap GdipCreateMetafileFromFile "
   "GdipCreateMetafileFromStream GdipCreatePath GdipCreatePathGradientFromPath GdipCreatePathIter GdipCreateRegionHrgn GdipCreateRegionPath GdipCreateRegionRect "
   "GdipCreateRegionRectI GdipCreateSolidFill GdipEndContainer GdipFlush GdipGetAdjustableArrowCapFillState GdipGetAdjustableArrowCapHeight "
   "GdipGetAdjustableArrowCapMiddleInset GdipGetAdjustableArrowCapWidth GdipGetBrushType GdipGetClip GdipGetClipBounds GdipGetClipBoundsI GdipGetCompositingMode "
   "GdipGetCompositingQuality GdipGetCustomLineCapBaseCap GdipGetCustomLineCapBaseInset GdipGetCustomLineCapStrokeJoin GdipGetCustomLineCapType GdipGetCustomLineCapWidthScale "
   "GdipGetDC GdipGetDpiX GdipGetDpiY GdipGetFamily GdipGetFontCollectionFamilyCount GdipGetFontSize GdipGetFontStyle GdipGetFontUnit GdipGetHatchBackgroundColor "
   "GdipGetHatchForegroundColor GdipGetHatchStyle GdipGetHemfFromMetafile GdipGetImageDecodersSize GdipGetImageEncodersSize GdipGetImageFlags GdipGetImageGraphicsContext "
   "GdipGetImageHeight GdipGetImageHorizontalResolution GdipGetImagePaletteSize GdipGetImagePixelFormat GdipGetImageRawFormat GdipGetImageType GdipGetImageVerticalResolution "
   "GdipGetImageWidth GdipGetInterpolationMode GdipGetLineBlendCount GdipGetLineColors GdipGetLineGammaCorrection GdipGetLinePresetBlendCount GdipGetLineRect GdipGetLineRectI "
   "GdipGetLineTransform GdipGetLineWrapMode GdipGetMatrixElements GdipGetMetafileDownLevelRasterizationLimit GdipGetMetafileHeaderFromEmf GdipGetMetafileHeaderFromFile "
   "GdipGetMetafileHeaderFromMetafile GdipGetMetafileHeaderFromStream GdipGetNearestColor GdipGetPageScale GdipGetPageUnit GdipGetPathData GdipGetPathFillMode "
   "GdipGetPathGradientBlendCount GdipGetPathGradientCenterColor GdipGetPathGradientCenterPoint GdipGetPathGradientCenterPointI GdipGetPathGradientGammaCorrection "
   "GdipGetPathGradientPath GdipGetPathGradientPointCount GdipGetPathGradientPresetBlendCount GdipGetPathGradientRect GdipGetPathGradientRectI "
   "GdipGetPathGradientSurroundColorCount GdipGetPathGradientTransform GdipGetPathGradientWrapMode GdipGetPathLastPoint GdipGetPenBrushFill GdipGetPenColor "
   "GdipGetPenCompoundCount GdipGetPenCustomEndCap GdipGetPenCustomStartCap GdipGetPenDashCap197819 GdipGetPenDashCount GdipGetPenDashOffset GdipGetPenDashStyle "
   "GdipGetPenEndCap GdipGetPenFillType GdipGetPenLineJoin GdipGetPenMiterLimit GdipGetPenMode GdipGetPenStartCap GdipGetPenTransform GdipGetPenUnit GdipGetPenWidth "
   "GdipGetPixelOffsetMode GdipGetPointCount GdipGetPropertyCount GdipGetRegionDataSize GdipGetSmoothingMode GdipGetSolidFillColor GdipGetStringFormatAlign "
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
   "HandleDelegatedInput Heap32ListFirst Heap32ListNext HeapCompact HlinkNavigateMoniker HlinkNavigateString HttpDuplicateDependencyHandle HttpIsHostHstsEnabled "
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
   "SetConsoleNumberOfCommandsW SetConsoleReserveKeys SetConsoleScreenBufferInfoEx SetConvertStg SetCoreWindow SetCursorContents SetDCBrushColor SetDCPenColor "
   "SetDeviceGammaRamp SetDocumentBitStg SetEnhMetaFileBits SetErrorInfo SetEventWhenCallbackReturns SetFileCompletionNotificationModes SetFileShortNameA SetFileShortNameW "
   "SetHandleContext SetICMMode SetICMProfileA SetICMProfileW SetIoRateControlInformationJobObject SetIoRingCompletionEvent SetIpStatisticsEx SetJobCompartmentId "
   "SetLastErrorEx SetLocalPrimaryComputerNameA SetLocalPrimaryComputerNameW SetMailslotInfo SetMenuContextHelpId SetMessageWaitingIndicator SetMetaFileBitsEx "
   "SetMirrorRendering SetOPMSigningKeyAndSequenceNumbers SetParent SetPhysicalCursorPos SetProcessAffinityUpdateMode SetProcessLaunchForegroundPolicy SetProcessPriorityBoost "
   "SetProcessShutdownParameters SetRelAbs SetSecurityAccessMask SetSecurityDescriptorRMControl SetServiceStatus SetSessionCompartmentId SetShellWindowEx SetSystemCursor "
   "SetSystemMenu SetSystemPaletteUse SetSystemPowerState SetSystemTimeAdjustment SetThreadContext SetThreadErrorMode SetThreadInputBlocked SetThreadToken "
   "SetThreadpoolStackInformation SetThreadpoolThreadMaximum SetThreadpoolThreadMinimum SetTraceCallback SetUrlCacheConfigInfoA SetUrlCacheConfigInfoW SetUrlCacheHeaderData "
   "SetVDMCurrentDirectories SetVolumeLabelA SetVolumeLabelW SetVolumeMountPointA SetVolumeMountPointW SetVolumeMountPointWStub SetWindowCompositionAttribute "
   "SetWindowContextHelpId SetWindowDisplayAffinity SetWindowsHookA SetWindowsHookW SetWorldTransform SetupAddToSourceListA SetupAddToSourceListW SetupDiAskForOEMDisk "
   "SetupDiChangeState SetupDiCreateDeviceInfoList SetupDiDeleteDeviceInfo SetupDiDeleteDeviceInterfaceData SetupDiGetClassBitmapIndex SetupDiGetDeviceInfoListClass "
   "SetupDiGetDeviceInfoListDetailA SetupDiGetDeviceInfoListDetailW SetupDiGetSelectedDevice SetupDiInstallDevice SetupDiInstallDeviceInterfaces SetupDiInstallDriverFiles "
   "SetupDiMoveDuplicateDevice SetupDiOpenClassRegKey SetupDiRegisterCoDeviceInstallers SetupDiRemoveDevice SetupDiRemoveDeviceInterface SetupDiRestartDevices "
   "SetupDiSelectBestCompatDrv SetupDiSelectDevice SetupDiSetSelectedDevice SetupDiUnremoveDevice SetupEnumPublishedInfA SetupEnumPublishedInfW SetupFindNextLine "
   "SetupFreeSourceListA SetupFreeSourceListW SetupGetBackupInformationA SetupGetBackupInformationW SetupGetFileQueueFlags SetupGetLineCountA SetupGetLineCountW "
   "SetupInitializeFileLogA SetupInitializeFileLogW SetupLogErrorA SetupLogErrorW SetupRemoveFromSourceListA SetupRemoveFromSourceListW SetupSetThreadLogToken "
   "SfmDxGetSwapChainStats SfmDxReleaseSwapChain SfmDxSetSwapChainBindingStatus SfmDxSetSwapChainStats SheGetDirA SheGetDirW SheShortenPathA SheShortenPathW "
   "Shell_GetImageLists Shell_NotifyIcon ShowCertificate ShowConsoleCursor ShowOwnedPopups ShowSecurityInfo ShowWindowAsync ShutdownBlockReasonCreate SspiCopyAuthIdentity "
   "SspiGetTargetHostName StartDocA StartDocDlgA StartDocDlgW StartDocW StgGetIFillLockBytesOnFile StgGetIFillLockBytesOnILockBytes StrCSpnA StrCSpnIA StrCSpnIW StrCSpnW "
   "StrCatW StrChrA StrChrIA StrChrIW StrChrW StrCmpCA StrCmpCW StrCmpICA StrCmpICW StrCmpLogicalW StrCmpW StrCpyW StrPBrkA StrPBrkW StrSpnA StrSpnW StrTrimA StrTrimW "
   "Str_SetPtrW SwitchToThisWindow SysAllocStringByteLen SystemFunction003 SystemFunction006 SystemFunction007 SystemFunction028 SystemFunction029 SystemFunction030 "
   "SystemFunction031 SystemFunction032 SystemFunction033 SystemTimeToVariantTime TermsrvConvertSysRootToUserDir TermsrvDeleteValue TermsrvGetWindowsDirectoryA "
   "TermsrvGetWindowsDirectoryW TermsrvOpenUserClasses ThemeInitApiHook TileChildWindows TranslateMDISysAccel TranslateMessageEx TransmitCommChar UndelegateInput "
   "UnenableRouter UnhookWindowsHook UnicodeToMultiByte UninstallApplication UnloadUserProfile UnlockUrlCacheEntryFile UnlockUrlCacheEntryFileA UnlockUrlCacheEntryFileW "
   "UnlockUrlCacheEntryStream UnmapViewOfFileEx UnregisterHotKey UnregisterPointerInputTarget UnregisterPointerInputTargetEx UnregisterTraceGuids UpdateLayeredWindowIndirect "
   "UpdateProcessTracing UpdateWindowInputSinkHints UrlCacheContainerSetEntryMaximumAge UrlCacheFindNextEntry UrlCacheGetContentPaths UrlCacheGetGlobalLimit UrlIsA UrlIsW "
   "UserBSTR_from_local UserBSTR_to_local UserEXCEPINFO_from_local UserEXCEPINFO_to_local UserHWND_from_local UserHWND_to_local UserMSG_from_local UserMSG_to_local "
   "UserRegisterWowHandlers UserVARIANT_from_local UserVARIANT_to_local UtGetDvtd16Info UtGetDvtd32Info VARIANT_UserFree VDMConsoleOperation ValidatePowerPolicies VarAbs "
   "VarBoolFromDec VarBoolFromI1 VarBoolFromI2 VarBoolFromI4 VarBoolFromR4 VarBoolFromUI1 VarBoolFromUI2 VarBoolFromUI4 VarCyFromBool VarCyFromDec VarCyFromI1 VarCyFromI2 "
   "VarCyFromI4 VarCyFromR4 VarCyFromUI1 VarCyFromUI2 VarCyFromUI4 VarDateFromBool VarDateFromDec VarDateFromI1 VarDateFromI2 VarDateFromI4 VarDateFromR4 VarDateFromUI1 "
   "VarDateFromUI2 VarDateFromUI4 VarDecAbs VarDecCmp VarDecFix VarDecFromBool VarDecFromI1 VarDecFromI2 VarDecFromI4 VarDecFromR4 VarDecFromUI1 VarDecFromUI2 VarDecFromUI4 "
   "VarDecInt VarDecNeg VarFix VarI1FromBool VarI1FromDec VarI1FromI2 VarI1FromI4 VarI1FromR4 VarI1FromUI1 VarI1FromUI2 VarI1FromUI4 VarI2FromBool VarI2FromDec VarI2FromI1 "
   "VarI2FromI4 VarI2FromR4 VarI2FromUI1 VarI2FromUI2 VarI2FromUI4 VarI4FromBool VarI4FromDec VarI4FromI1 VarI4FromI2 VarI4FromR4 VarI4FromUI1 VarI4FromUI2 VarI4FromUI4 "
   "VarI8FromBool VarI8FromDec VarI8FromI1 VarI8FromI2 VarI8FromR4 VarI8FromUI1 VarI8FromUI2 VarI8FromUI4 VarInt VarNeg VarNot VarR4FromBool VarR4FromDec VarR4FromI1 "
   "VarR4FromI2 VarR4FromI4 VarR4FromUI1 VarR4FromUI2 VarR4FromUI4 VarR8FromBool VarR8FromDec VarR8FromI1 VarR8FromI2 VarR8FromI4 VarR8FromR4 VarR8FromUI1 VarR8FromUI2 "
   "VarR8FromUI4 VarUI1FromBool VarUI1FromDec VarUI1FromI1 VarUI1FromI2 VarUI1FromI4 VarUI1FromR4 VarUI1FromUI2 VarUI1FromUI4 VarUI2FromBool VarUI2FromDec VarUI2FromI1 "
   "VarUI2FromI2 VarUI2FromI4 VarUI2FromR4 VarUI2FromUI1 VarUI2FromUI4 VarUI4FromBool VarUI4FromDec VarUI4FromI1 VarUI4FromI2 VarUI4FromI4 VarUI4FromR4 VarUI4FromUI1 "
   "VarUI4FromUI2 VarUI8FromBool VarUI8FromDec VarUI8FromI1 VarUI8FromI2 VarUI8FromR4 VarUI8FromUI1 VarUI8FromUI2 VarUI8FromUI4 VariantCopy VariantCopyInd VectorFromBstr "
   "VkKeyScanExA VkKeyScanExW WINNLSEnableIME WNetCancelConnectionA WNetCancelConnectionW WNetConnectionDialog WNetDisconnectDialog WNetGetNetworkInformationA "
   "WNetGetNetworkInformationW WNetRestoreConnection WSAAdvertiseProvider WSAEnumNameSpaceProvidersA WSAEnumNameSpaceProvidersExA WSAEnumNameSpaceProvidersExW "
   "WSAEnumNameSpaceProvidersW WSAProviderCompleteAsyncCall WSARecvDisconnect WSASendDisconnect WSCDeinstallProvider WSCEnableNSProvider WSCUnInstallNameSpaceEx2 "
   "WSCWriteNameSpaceOrder WSCWriteProviderOrder WTSQueryUserToken WTSRegisterSessionNotification WTSShutdownSystem WTSUnRegisterSessionNotificationEx WahCloseSocketHandle "
   "WahCloseThread WahCreateNotificationHandle WahCreateSocketHandle WahInsertHandleContext WahOpenCurrentThread WahReferenceContextByHandle WahRemoveHandleContext "
   "WahWriteLSPEvent WaitForDebugEvent WaitForDebugEventEx WaitForPrinterChange WaitForThreadpoolIoCallbacks WaitForThreadpoolTimerCallbacks WaitForThreadpoolWaitCallbacks "
   "WaitForThreadpoolWorkCallbacks WerGetFlags WerGetFlagsWorker WerRegisterAdditionalProcess WerRegisterCustomMetadata WerRegisterExcludedMemoryBlock WerRegisterMemoryBlock "
   "WerRegisterMemoryBlockWorker WerRegisterRuntimeExceptionModule WerRegisterRuntimeExceptionModuleWorker WerUnregisterRuntimeExceptionModule "
   "WerUnregisterRuntimeExceptionModuleWorker WerpGetDebugger WerpStringLookup WinExec WinHttpAutoProxySvcMain WinHttpConnectionDeletePolicyEntries "
   "WinHttpConnectionDeleteProxyInfo WinHttpConnectionGetProxyList WinHttpConnectionUpdateIfIndexTable WinHttpCreateProxyResolver WinHttpDetectAutoProxyConfigUrl "
   "WinHttpGetProxyResult WinHttpGetProxyResultEx WinHttpGetProxySettingsVersion WinHttpPacJsWorkerMain WinHttpQueryDataAvailable WinHttpReceiveResponse WinHttpResetAutoProxy "
   "WinHttpTimeFromSystemTime WinHttpTimeToSystemTime WinHttpWebSocketCompleteUpgrade WindowFromAccessibleObject WmiEnumerateGuids WmiQueryGuidInformation "
   "Wow64GetThreadContext Wow64SetThreadContext WriteClassStg WriteClassStm WriteProcessorPwrScheme WriteProfileSectionA WriteProfileSectionW WriteStringStream WspiapiClone "
   "WspiapiParseV4Address auxGetVolume auxSetVolume getservbyname getservbyport joyGetPos joyGetPosEx joyGetThreshold joySetThreshold lstrcat lstrcmp lstrcmpi lstrcpy "
   "mciGetDeviceIDFromElementIDA mciGetDeviceIDFromElementIDW mciGetYieldProc mciSetDriverData midiInGetID midiOutGetID midiOutGetVolume midiOutSetVolume midiOutShortMsg "
   "mmioClose mmioFlush mmioStringToFOURCCA mmioStringToFOURCCW pGetDriverPackageHash pSetupAddMiniIconToList pSetupCaptureAndConvertAnsiArg pSetupDoLastKnownGoodBackup "
   "pSetupEnablePrivilege pSetupGetField pSetupGuidFromString pSetupInfIsInbox pSetupModifyGlobalFlags pSetupMultiByteToUnicode pSetupRealloc pSetupRegistryDelnode "
   "pSetupRetrieveServiceConfig pSetupSetQueueFlags pSetupStringTableInitializeEx pSetupStringTableStringFromId pSetupUnicodeToMultiByte timeGetSystemTime waveInGetID "
   "waveOutGetPitch waveOutGetPlaybackRate waveOutSetPitch waveOutSetPlaybackRate "},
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
   "CopyContext CopyFile2 CreateDCompositionHwndTarget CreateDirectoryExA CreateDirectoryExW CreateDiscardableBitmap CreateDispTypeInfo CreateEnvironmentBlock "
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
   "SetLocaleInfoW SetMagicColors SetMiterLimit SetNetworkInformation SetPointerDeviceInputSpace SetProcessDefaultCpuSetMasks SetProcessDefaultCpuSets "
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
   "CM_Query_Arbitrator_Free_Size CM_Set_DevNode_Problem_Ex CM_Set_HW_Prof_FlagsA CM_Set_HW_Prof_FlagsW CertAddCRLContextToStore CertAddCRLLinkToStore "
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
   "DefMDIChildProcW DefSubclassProc DeleteIE3Cache DeleteLinkFile DeleteProfileDirectory2 DeleteUrlCacheGroup DeviceMode DispGetIDsOfNames DispatchAPICall "
   "DlgDirSelectComboBoxExA DlgDirSelectComboBoxExW DlgDirSelectExA DlgDirSelectExW DoDragDrop DragQueryFile DragQueryFileA DragQueryFileW DrawAnimatedRects DrawCaption "
   "DrawEscape DrawFrame DrawFrameControl DrawScrollBar DrawSizeBox DrawStatusText DrawStatusTextA DrawStatusTextW DrawThemeParentBackgroundEx DsAddressToSiteNamesA "
   "DsAddressToSiteNamesW DsEnumerateDomainTrustsA DsEnumerateDomainTrustsW DsGetDcNextA DsGetDcNextW DsGetForestTrustInformationW DsMergeForestTrustInformationW "
   "DsRoleAbortDownlevelServerUpgrade DsRoleDnsNameToFlatName DuplicateConsoleHandle DwmGetWindowAttribute DwmRenderGesture DwmSetIconicLivePreviewBitmap "
   "DwmSetWindowAttribute DwmTetherContact EncryptMessage EndGdiRendering EngCreateDeviceBitmap EngCreateDeviceSurface EngFindResource EnumCalendarInfoA EnumCalendarInfoExA "
   "EnumCalendarInfoExW EnumCalendarInfoW EnumDateFormatsExEx EnumDisplaySettingsExA EnumFontsA EnumFontsW EnumJobNamedProperties EnumLanguageGroupLocalesA "
   "EnumLanguageGroupLocalesW EnumMRUListW EnumMetaFile EnumObjects EnumProcessModules EnumResourceNamesA EnumResourceNamesW EnumSystemLocalesEx EnumTimeFormatsEx "
   "EnumerateLocalComputerNamesA EnumerateLocalComputerNamesW EudcLoadLinkW EvaluateProximityToPolygon EventRegister ExpandEnvironmentStringsForUserA "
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
   "SetWindowSubclass SetWindowThemeAttribute SetupCommitFileQueue SetupCommitFileQueueA SetupCommitFileQueueW SetupDefaultQueueCallback SetupDefaultQueueCallbackA "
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
   "CreateConsoleScreenBuffer CreateFile2 CreateMappedBitmap CreateOPMProtectedOutputs CreatePseudoConsole CreateSessionMappedDIBSection CreateStdAccessibleProxyA "
   "CreateStdAccessibleProxyW CreateUriWithFragment CreateUrlCacheEntryA CreateUrlCacheEntryW CredBackupCredentials CredReadByTokenHandle CredUnprotectA CredUnprotectW "
   "CredpEncodeSecret CryptAcquireContextU CryptCreateHash CryptDeriveKey CryptEncodeObject CryptExportPublicKeyInfo CryptGetDefaultProviderA CryptGetDefaultProviderW "
   "CryptGetHashParam CryptGetKeyParam CryptGetMessageCertificates CryptGetProvParam CryptImportPublicKeyInfoEx2 CryptMsgGetParam CryptObjectLocatorInitialize "
   "CryptRegisterOIDFunction CryptSIPGetSealedDigest CryptSIPGetSignedDataMsg CryptSIPPutSignedDataMsg CryptSignMessageWithKey CryptUpdateProtectedState "
   "CryptVerifyCertificateSignature D3DKMTShareObjects DDCCIGetVCPFeature DEVICECAPABILITIES DdeConnectList DdeQueryStringA DdeQueryStringW DefDriverProc DefFrameProcA "
   "DefFrameProcW DeletePrinterDriverExA DeletePrinterDriverExW DeviceCapabilities DeviceCapabilitiesA DeviceCapabilitiesW DevicePowerEnumDevices DispGetParam DlgDirListA "
   "DlgDirListComboBoxA DlgDirListComboBoxW DlgDirListW DragObject DrawMenuBarTemp DsAddressToSiteNamesExA DsAddressToSiteNamesExW DsDeregisterDnsHostRecordsA "
   "DsDeregisterDnsHostRecordsW DuplicateEncryptionInfoFile DuplicateEncryptionInfoFileExt DwmDefWindowProc DwmTetherTextContact EditWndProc EnableThreadProfiling "
   "EngMultiByteToUnicodeN EngMultiByteToWideChar EngPaint EngUnicodeToMultiByteN EngWideCharToMultiByte EnumEnhMetaFile EnumPrinterKeyA EnumPrinterKeyW EnumProcessModulesEx "
   "EnumResourceLanguagesA EnumResourceLanguagesW EnumResourceTypesExA EnumResourceTypesExW Escape EventAccessControl EventProviderEnabled EventSetInformation EventWrite "
   "EventWriteEndScenario EventWriteStartScenario ExtFloodFill ExtractIconEx ExtractIconResInfoA ExtractIconResInfoW FDSA_Initialize FONTOBJ_cGetGlyphs "
   "FillConsoleOutputCharacterW FindActCtxSectionGuid FindActCtxSectionGuidWorker FindActCtxSectionStringA FindActCtxSectionStringW FindActCtxSectionStringWWorker "
   "FindFirstFileNameTransactedW FindFirstStreamTransactedW FlatSB_SetScrollRange FlushPrinter FoldStringA FoldStringW ForceNexusLookupExW FtpFindFirstFileA FtpFindFirstFileW "
   "FtpOpenFileA FtpOpenFileW FtpPutFileA FtpPutFileEx FtpPutFileW GdiFullscreenControl GdiPlayEMF GdiPlayJournal GdiPlayPageEMF GdipAddPathEllipse GdipAddPathEllipseI "
   "GdipAddPathLine GdipAddPathLineI GdipAddPathRectangle GdipAddPathRectangleI GdipBeginContainer GdipBeginContainerI GdipBitmapLockBits GdipCreateCustomLineCap "
   "GdipCreateFont GdipCreatePath2 GdipCreatePath2I GdipDrawClosedCurve2 GdipDrawClosedCurve2I GdipDrawCurve2 GdipDrawCurve2I GdipEmfToWmfBits GdipFillPolygon "
   "GdipFillPolygonI GdipIsVisiblePathPoint GdipIsVisiblePathPointI GdipIsVisibleRegionPoint GdipIsVisibleRegionPointI GdipPathIterEnumerate GdipPathIterNextPathType "
   "GdipPathIterNextSubpath GdipPlayMetafileRecord GdipSetImageAttributesColorKeys GdipSetImageAttributesRemapTable GdipTransformPoints GdipTransformPointsI GetAltTabInfo "
   "GetAltTabInfoA GetAltTabInfoW GetAppContainerNamedObjectPath GetApplicationRecoveryCallback GetApplicationRecoveryCallbackWorker GetAppliedGPOListA GetAppliedGPOListW "
   "GetCharABCWidthsFloatI GetCharABCWidthsI GetCharWidthI GetCorePrinterDriversA GetCorePrinterDriversW GetCursorFrameInfo GetEventLogInformation GetFileSecurityA "
   "GetFileSecurityW GetFirmwareEnvironmentVariableExA GetFirmwareEnvironmentVariableExW GetFontData GetFontFileInfo GetFullPathNameTransactedA GetFullPathNameTransactedW "
   "GetGeoInfoA GetGeoInfoW GetGlyphIndicesA GetGlyphIndicesW GetInformationCodeAuthzLevelW GetInterfaceDnsSettings GetLabelsFromNamedHost GetMailslotInfo "
   "GetManagedApplications GetMouseMovePointsEx GetNamedPipeAttribute GetNetworkInformation GetOwnerModuleFromPidAndInfo GetPackageInfo GetPackagesByPackageFamily GetPrinterA "
   "GetPrinterW GetPrivateObjectSecurity GetPrivateProfileStructA GetPrivateProfileStructW GetProcessSessionFonts GetProfileStringW GetRawInputData GetRawPointerDeviceData "
   "GetStringBitmapA GetStringBitmapW GetStringScripts GetStringTypeExA GetStringTypeExW GetSystemCpuSetInformation GetTabbedTextExtentA GetTabbedTextExtentW GetTapePosition "
   "GetThemeBool GetThemeColor GetThemeEnumValue GetThemeInt GetThemeIntList GetThemePosition GetThemePropertyOrigin GetThemeRect GetThemeTextMetrics GetUILanguageInfo "
   "GetUserObjectInformationA GetUserObjectSecurity GetWinMetaFileBits GetWindowFeedbackSetting GopherOpenFileA GopherOpenFileW HasPolicyForegroundProcessingCompleted "
   "HeapQueryTagW HeapUsage HttpCheckDavCompliance HttpCheckDavComplianceA HttpCheckDavComplianceW HttpQueryInfoW HttpSendRequestA HttpSendRequestExA HttpSendRequestExW "
   "HttpSendRequestW HttpWebSocketQueryCloseStatus HttpWebSocketReceive IShellFolder_GetDisplayNameOf I_CryptAddSmartCardCertToStore I_CryptRegisterSmartCardStore "
   "I_NetLogonControl2 I_NetNameCompare I_NetPathCompare I_PFXImportCertStoreEx I_ScSetServiceBitsA I_ScSetServiceBitsW IdnToAscii IdnToNameprepUnicode IdnToUnicode "
   "ImageList_Copy ImmCallImeConsoleIME ImmProcessKey InitializeEnclave InitializePointerDeviceInjection InitiateShutdownA InitiateShutdownW InitiateSystemShutdownA "
   "InitiateSystemShutdownW InputSpaceRegionFromPoint InstallPrinterDriverFromPackageA InstallPrinterDriverFromPackageW InternetCombineUrlA InternetCombineUrlW InternetDial "
   "InternetDialA InternetDialW InternetErrorDlg InternetGetCookieEx2 InternetSetCookieEx2 InternetSetCookieExA InternetSetCookieExW InternetSetFilePointer "
   "InternetSetOptionExA InternetSetOptionExW IsCalendarLeapDay IsNLSDefinedString LoadIconWithScaleDown LoadRegTypeLib LoadStringBaseExW LookupPrivilegeDisplayNameA "
   "LookupPrivilegeDisplayNameW LpkUseGDIWidthCache LsaCreateTrustedDomainEx LsaEnumerateAccounts LsaEnumeratePrivileges LsaEnumerateTrustedDomains "
   "LsaEnumerateTrustedDomainsEx LsaLookupNames LsaLookupSids LsaQuerySecret LsaRemoveAccountRights LsaSetForestTrustInformation MBToWCSExt MapPointsByVisualIdentifier "
   "MapViewOfFileFromApp MenuWindowProcA MenuWindowProcW MessageBoxExA MessageBoxExW NetAccessSetInfo NetAddAlternateComputerName NetAuditWrite NetDfsAdd NetDfsAddFtRoot "
   "NetDfsAddRootTarget NetDfsGetClientInfo NetDfsGetInfo NetDfsRemoveFtRootForced NetDfsSetClientInfo NetDfsSetInfo NetEnumerateComputerNames NetGroupSetInfo "
   "NetGroupSetUsers NetLocalGroupAddMembers NetLocalGroupDelMembers NetLocalGroupSetInfo NetLocalGroupSetMembers NetMessageBufferSend NetRemoveAlternateComputerName "
   "NetRenameMachineInDomain NetReplExportDirSetInfo NetRplProfileSetInfo NetRplWkstaSetInfo NetServiceControl NetServiceInstall NetSessionGetInfo NetSetPrimaryComputerName "
   "NetShareSetInfo NetStatisticsGet NetUserSetGroups NetUserSetInfo NetValidateName NetValidatePasswordPolicy NetpAccessCheckAndAudit NetpAllocFtinfoEntry "
   "NetpCopyStringToBuffer NetpIsRemote NetpSmbCheck NetpwNameCanonicalize NhGetInterfaceDescriptionFromGuid NhGetInterfaceNameFromDeviceGuid NhGetInterfaceNameFromGuid "
   "NhpAllocateAndGetInterfaceInfoFromStack NlBindingSetAuthInfo NlsConvertIntegerToString NlsWriteEtwEvent NormalizeString NotifyCallbackData "
   "NotifyStableUnicastIpAddressTable NotifyUILanguageChange OleGetClipboardWithEnterpriseInfo OleLoadPicture OleLoadPictureFile OleSetMenuDescriptor PFXExportCertStoreEx "
   "PackageNameAndPublisherIdFromFamilyName ParseApplicationUserModelId ParseNetworkString PathMakeUniqueName PathRelativePathToA PathRelativePathToW "
   "PerfDecrementULongLongCounterValue PerfEnumerateCounterSetInstances PerfIncrementULongLongCounterValue PerfSetULongLongCounterValue PifMgr_GetProperties "
   "PifMgr_SetProperties PolyPatBlt PowerInformationWithPrivileges PowerReadACDefaultIndex PowerReadACValueIndex PowerReadDCDefaultIndex PowerReadDCValueIndex "
   "PowerReadValueUnitsSpecifier PowerRestoreACDefaultIndex PowerRestoreDCDefaultIndex PowerSettingRegisterNotificationEx PowerWriteACDefaultIndex PowerWriteACValueIndex "
   "PowerWriteDCDefaultIndex PowerWriteDCValueIndex PowerWriteValueUnitsSpecifier PrivacyGetZonePreferenceW Private1 PrivateCoInstall PrivateExtractIconExA "
   "PrivateExtractIconExW PrivilegedServiceAuditAlarmA PrivilegedServiceAuditAlarmW PropVariantChangeType PssDuplicateSnapshot PssWalkSnapshot QueryPathOfRegTypeLib "
   "QueryServiceConfig2A QueryServiceConfig2W QueryServiceObjectSecurity QueryServiceStatusEx QuerySourceCreateFromKey QueryUserCounters QuirkIsEnabledForPackage3Worker "
   "QuirkIsEnabledForPackage4Worker ReadConsoleInputExA ReadConsoleInputExW ReadConsoleOutputA ReadConsoleOutputAttribute ReadConsoleOutputCharacterA "
   "ReadConsoleOutputCharacterW ReadConsoleOutputW ReadFileScatter ReadProcessMemory ReadUrlCacheEntryStream ReadUrlCacheEntryStreamEx RegLoadAppKeyA RegLoadAppKeyW "
   "RegOpenHKCUKeyExU RegOpenKeyExU RegQueryMultipleValuesA RegQueryMultipleValuesW RegSetValueA RegSetValueW RegisterMediaTypeClass RegisterWaitForSingleObjectEx "
   "RemoteRegEnumKeyWrapper RemoteRegQueryMultipleValuesWrapper ReportInertia RetrieveUrlCacheEntryStreamA RetrieveUrlCacheEntryStreamW ReuseDDElParam RsopFileAccessCheck "
   "RsopSetPolicySettingStatus RxNetAccessSetInfo SHBindToFolderIDListParent SHBindToObject SHCoCreateInstance SHCreateItemFromRelativeName SHCreateItemInKnownFolder "
   "SHCreateItemWithParent SHCreatePropertyBagOnProfileSection SHCreatePropertyBagOnRegKey SHCreatePropertyStoreOnXML SHCreateShellItemArray SHCreateThreadWithHandle "
   "SHDoDragDrop SHGetDataFromIDListA SHGetDataFromIDListW SHGetFileDescriptionW SHGetFileInfo SHGetFolderPathEx SHGetIniStringW SHGetKnownFolderItem SHGetNewLinkInfo "
   "SHGetNewLinkInfoA SHGetNewLinkInfoW SHGetPropertyStoreFromParsingName SHGetViewStatePropertyBag SHInvokeCommandOnContextMenu SHInvokePrinterCommandA "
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

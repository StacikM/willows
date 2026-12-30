/* written by tools/dev/mkwow.py from the MinGW-w64 headers: how 32-bit programs call Windows functions (wow.c). Do not edit. */
static const u8 wow_pool[]={
  0,1,1,7,1,0,2,4,2,1,2,2,0,1,9,3,3,3,3,1,1,2,2,2,0,1,1,2,0,1,2,2,2,0,1,4,2,2,2,2,0,1,4,2,2,1,2,0,0,1,2,0,1,3,7,39,2,6,0,1,
  2,2,6,0,1,3,7,40,1,2,0,0,5,2,2,1,6,2,0,1,9,2,2,1,2,2,9,11,2,7,40,2,0,1,1,7,40,0,1,12,7,40,7,40,2,1,1,1,7,41,1,7,40,7,41,2,2,0,1,9,
  7,40,7,40,7,41,1,1,7,40,7,41,2,2,0,1,2,7,40,7,41,0,1,4,7,40,1,7,41,1,0,1,4,7,40,7,41,1,2,0,1,4,7,40,1,7,42,6,0,1,4,2,7,42,2,7,40,0,1,8,
  7,40,2,2,1,2,9,11,2,2,0,1,2,7,40,6,0,1,4,7,40,1,2,1,0,1,8,2,2,2,2,2,1,1,7,41,0,0,1,7,48,0,0,3,2,2,1,0,0,3,1,1,7,5,0,0,2,2,1,0,
  1,4,2,1,2,2,0,1,1,1,0,0,4,2,1,2,1,0,0,3,2,1,1,0,0,4,1,1,7,5,1,1,1,1,7,82,1,0,1,2,1,0,0,1,0,5,2,2,2,1,2,1,1,0,0,0,3,2,1,2,
  1,1,2,2,2,1,1,3,2,2,2,1,0,1,1,0,0,1,7,0,0,1,4,2,1,1,2,0,1,5,2,1,1,1,2,0,2,2,1,9,0,0,1,6,2,1,2,1,2,2,0,1,3,2,1,1,0,1,4,2,
  1,1,1,0,1,5,2,1,1,1,1,0,1,11,2,1,1,1,1,1,1,1,1,1,6,0,1,11,2,1,1,1,1,2,1,1,1,1,1,0,1,9,2,1,1,1,1,1,1,1,1,0,1,0,0,2,2,2,2,0,
  1,2,2,1,0,1,4,2,2,1,1,0,1,2,1,1,0,2,2,2,7,2,0,1,9,2,1,1,1,1,2,1,1,1,0,2,1,2,0,0,2,7,3,2,0,0,2,7,4,2,0,2,5,9,1,2,1,2,2,0,
  1,2,2,7,5,0,1,3,2,2,2,0,2,2,2,3,0,1,1,7,6,0,1,1,7,7,0,1,5,2,2,1,2,6,0,1,6,2,2,1,7,8,1,7,9,0,0,0,0,1,5,2,1,2,2,6,0,1,1,6,
  0,1,9,2,1,7,10,2,1,1,2,1,2,0,1,8,2,1,1,2,1,1,2,1,0,1,4,2,2,2,1,0,6,2,2,2,0,1,6,1,1,2,1,2,1,0,1,9,2,1,2,1,2,1,2,2,2,0,1,5,
  2,1,2,1,1,0,1,2,1,2,0,1,4,2,1,6,2,0,1,3,2,2,1,0,1,6,2,2,9,2,2,2,1,0,2,5,2,1,1,1,1,0,1,3,1,2,2,0,2,2,2,1,0,2,5,1,1,1,1,2,
  0,2,1,8,11,0,2,1,8,12,0,2,3,2,1,1,0,2,4,2,2,2,2,0,2,6,2,2,1,6,2,1,0,2,6,2,2,1,2,2,1,0,2,6,2,2,2,1,1,7,13,0,2,5,2,2,2,9,1,2,
  0,1,2,2,7,13,0,2,4,1,1,1,1,0,2,4,7,13,1,1,2,0,2,4,7,13,2,1,1,0,2,7,2,1,1,7,13,1,1,2,0,2,6,2,7,13,1,1,1,2,0,2,14,1,1,1,1,1,1,1,
  1,1,1,1,1,1,2,0,2,2,1,1,0,2,7,2,1,1,1,1,2,2,0,2,4,2,1,1,1,0,2,7,2,1,1,1,1,1,1,0,2,1,7,14,0,2,4,2,2,2,1,0,2,2,7,13,2,0,2,0,
  0,2,3,7,13,1,2,0,2,8,2,1,1,1,1,1,1,7,13,0,2,3,1,1,1,0,1,4,6,6,7,13,1,0,1,10,2,2,7,13,7,13,1,1,2,2,7,15,7,16,0,1,11,2,2,2,7,13,7,13,
  1,1,2,2,7,17,7,16,0,1,10,2,2,7,13,7,13,1,1,2,2,7,17,7,16,0,2,7,2,7,13,2,9,3,2,1,2,0,2,8,2,7,13,2,9,3,2,1,2,2,0,1,9,2,1,1,7,18,1,2,
  1,7,18,6,0,2,6,1,1,1,1,1,1,0,2,6,7,13,1,1,2,1,1,0,2,1,1,0,2,6,7,13,2,9,3,2,1,2,0,1,4,1,2,2,2,0,2,12,1,2,2,1,1,1,1,1,2,2,2,2,
  0,2,4,2,1,1,7,13,0,1,5,6,2,2,1,1,0,1,3,2,1,2,0,0,1,7,19,0,1,8,2,1,2,1,2,1,2,7,5,0,2,1,8,20,0,1,9,2,1,1,2,1,1,1,2,1,0,1,5,2,
  2,1,2,1,0,1,6,2,2,1,2,1,2,0,1,7,2,2,2,6,1,1,1,0,1,3,2,1,6,0,1,6,2,1,7,13,1,1,6,0,1,2,2,8,2,0,1,3,2,9,4,2,0,1,4,2,1,2,1,0,
  1,4,2,2,9,5,2,0,1,4,2,2,9,6,2,0,1,5,2,2,9,6,2,1,0,1,2,9,3,1,0,1,3,9,4,1,2,0,0,1,1,0,2,5,1,1,8,12,1,2,0,1,8,2,1,1,1,2,2,1,
  2,0,2,3,2,2,2,0,2,3,2,2,1,0,1,5,2,1,6,6,1,0,2,6,2,1,2,1,2,1,0,1,1,7,21,0,1,1,9,7,0,1,7,1,2,1,1,2,1,6,0,1,5,2,2,2,1,1,0,0,
  1,7,22,0,1,5,1,1,2,7,23,2,0,1,4,2,2,8,22,6,0,1,6,2,2,1,1,7,24,1,0,1,3,2,2,7,25,0,1,3,2,2,7,26,0,1,3,2,2,7,27,0,1,3,2,2,7,28,0,1,
  3,1,2,1,1,2,0,0,0,2,6,6,0,1,7,2,2,1,1,2,2,1,0,1,6,1,1,2,2,2,1,0,1,5,2,2,2,2,2,0,1,3,2,7,3,2,0,1,4,2,1,2,6,0,1,2,2,7,14,0,
  1,2,1,6,0,1,5,2,1,2,1,2,0,1,4,1,1,2,1,0,1,3,1,7,29,2,0,1,4,2,1,1,7,30,0,1,4,2,1,1,7,31,0,1,4,7,20,2,1,1,0,1,3,1,2,6,0,1,7,2,
  2,2,2,2,2,1,0,1,8,2,1,1,6,6,6,6,6,0,0,1,7,32,0,1,1,7,33,0,1,1,7,34,0,1,3,2,1,7,35,0,1,4,2,7,5,2,1,0,1,5,2,7,5,2,1,1,0,1,6,2,
  2,2,2,1,2,0,1,3,2,6,6,0,1,4,2,6,6,2,0,1,5,1,1,1,1,2,0,1,5,2,2,2,2,1,0,1,5,2,2,6,6,1,0,1,6,2,7,36,1,2,1,1,0,1,4,2,2,6,2,0,
  1,3,2,6,2,0,0,1,7,15,0,0,1,7,17,0,1,5,1,1,2,1,2,0,1,4,1,2,1,2,0,1,7,2,2,1,1,2,2,2,0,3,0,0,1,8,2,2,1,2,2,2,2,1,0,2,2,1,2,0,
  0,1,7,37,0,1,6,2,2,1,2,1,1,0,2,3,2,1,2,0,2,3,1,2,2,0,1,5,2,1,2,2,2,0,1,8,2,1,2,1,7,38,2,1,1,0,2,5,1,1,1,1,1,0,2,4,1,2,2,2,
  0,1,4,7,39,1,2,6,0,1,3,7,39,1,2,0,1,4,7,39,9,8,2,6,0,0,1,7,39,0,0,1,7,45,0,1,2,7,19,1,0,1,3,7,19,1,1,0,1,4,2,1,1,6,0,1,5,2,1,1,
  2,2,0,1,4,2,1,1,8,30,0,1,4,2,1,1,8,31,0,3,3,2,3,3,0,2,2,2,7,46,0,2,4,2,7,46,7,46,1,0,2,5,2,1,2,2,1,0,2,6,2,2,2,1,1,2,0,1,2,2,
  7,20,0,1,4,2,6,1,2,0,1,3,2,7,47,1,0,1,4,1,2,1,1,0,2,6,2,2,1,1,1,1,0,1,6,2,1,1,1,1,7,5,0,2,5,2,1,1,1,2,0,2,6,2,1,1,1,2,2,0,
  1,3,1,1,2,0,1,1,8,49,0,2,2,3,1,0,1,5,2,2,9,2,2,1,0,1,6,2,1,1,1,1,1,0,1,5,1,15,1,1,1,0,1,3,1,1,1,0,1,5,1,9,26,2,1,6,0,1,6,2,
  7,50,1,2,2,2,0,1,5,2,7,51,2,1,1,0,2,3,1,1,2,0,1,5,7,20,2,1,1,1,0,1,6,2,2,1,2,2,2,0,1,4,2,1,2,7,5,0,1,4,1,1,2,2,0,1,4,2,2,7,
  52,1,0,1,8,2,1,1,1,6,2,1,1,0,1,2,2,7,53,0,1,2,2,7,54,0,1,2,2,3,0,1,6,1,2,2,2,2,2,0,1,3,9,7,2,2,0,0,4,1,1,1,15,0,0,3,7,55,2,1,
  0,1,5,2,2,1,2,2,0,1,5,2,2,1,2,7,5,0,1,5,2,2,1,7,5,9,27,0,1,3,2,2,6,0,1,9,2,2,1,2,1,1,7,13,6,2,0,1,8,2,1,2,2,2,2,2,2,0,1,7,
  2,2,2,1,2,2,2,0,1,5,2,1,1,2,1,0,1,5,2,2,1,1,6,0,1,12,2,2,2,2,2,2,2,2,2,2,2,2,0,1,6,2,2,2,2,2,2,0,1,6,2,2,2,1,2,1,0,1,6,2,
  2,1,1,2,1,0,1,1,8,25,0,1,1,8,26,0,1,1,8,27,0,1,1,8,28,0,1,6,6,2,9,28,2,1,1,0,1,6,2,2,2,1,2,2,0,1,7,2,1,1,1,1,1,1,0,0,1,7,56,0,
  0,3,2,2,2,0,0,2,7,56,2,0,2,2,2,6,0,0,2,1,2,0,2,2,1,7,57,0,2,1,7,58,0,2,1,7,59,0,0,4,1,1,2,2,0,1,3,2,2,8,13,0,1,4,2,2,2,6,0,1,
  1,7,60,0,1,1,7,61,0,2,5,2,1,7,62,1,1,0,2,5,2,1,7,63,1,1,0,1,5,2,1,2,1,6,0,1,3,1,1,7,64,0,1,5,2,2,2,1,2,0,1,6,2,2,2,1,2,6,0,2,
  5,2,1,1,2,2,0,2,7,2,1,2,2,1,1,6,0,1,2,9,30,1,0,1,12,2,1,1,1,1,1,1,1,1,2,2,1,0,1,4,1,7,65,2,6,0,1,4,1,7,66,2,6,0,1,4,2,3,2,1,
  0,1,2,2,8,67,0,1,7,2,1,1,2,2,2,2,0,2,4,2,2,1,9,31,0,2,1,9,0,0,1,6,2,2,1,9,32,2,1,0,1,7,2,2,1,9,32,2,7,68,1,0,1,7,2,2,1,1,1,1,
  1,0,1,3,2,1,7,69,0,1,5,2,7,69,2,1,7,70,0,2,6,2,2,2,2,2,1,0,1,1,7,71,0,1,1,7,72,0,1,2,1,7,73,0,1,2,8,74,2,0,1,2,1,7,75,0,1,3,7,45,
  7,19,1,0,1,4,7,45,7,0,1,1,0,1,13,2,1,1,1,1,1,1,1,1,2,2,1,1,0,1,2,6,2,0,1,5,1,1,2,1,1,0,1,6,1,1,2,2,1,2,0,1,6,1,1,2,2,1,1,0,
  1,7,1,1,2,2,1,1,2,0,1,1,7,76,0,1,7,2,1,1,1,1,2,2,0,1,6,2,1,1,1,2,2,0,1,3,2,2,7,20,0,1,1,8,20,0,1,1,7,0,0,1,1,7,19,0,1,5,2,1,
  1,1,7,5,0,1,7,2,1,2,2,2,2,6,0,1,1,7,77,0,0,1,7,77,0,3,3,3,1,1,0,1,3,2,1,3,0,2,4,2,2,1,1,0,2,7,2,2,2,1,1,7,78,1,0,2,5,2,2,2,
  1,1,0,2,3,2,7,79,2,0,2,4,2,2,7,79,2,0,1,9,2,1,2,1,2,1,2,7,5,9,33,0,2,6,1,1,1,2,1,1,0,1,2,1,7,80,0,1,4,1,15,1,1,0,1,8,1,1,2,1,
  2,1,2,2,0,2,1,3,0,1,2,2,7,81,1,14,1,1,1,14,0,1,1,1,1,1,6,0,1,0,1,9,34,1,1,5,3,14,2,7,83,2,1,1,7,3,2,2,2,2,7,83,2,1,1,6,3,2,2,2,
  7,83,2,1,3,1,3,1,1,2,2,1,1,2,2,2,2,1,2,3,2,2,2,1,0,3,2,2,1,1,3,1,2,1,2,3,9,35,1,2,0,2,6,2,1,9,3,2,1,2,1,1,1,2,1,5,1,5,1,1,
  2,1,1,1,1,2,1,3,1,1,3,2,1,1,1,5,2,5,5,1,4,2,4,4,1,2,2,1,2,1,1,1,9,36,1,2,1,2,1,1,1,5,1,5,2,1,1,1,5,2,3,3,1,1,3,6,6,2,1,1,
  1,7,84,1,1,1,4,1,14,2,1,2,1,1,1,14,1,3,1,1,1,1,2,1,14,1,2,4,2,2,2,14,1,0,1,7,83,1,1,3,14,1,1,1,1,3,14,3,1,1,14,3,2,2,1,1,1,2,1,2,
  1,3,1,14,1,2,1,1,1,1,1,6,1,1,4,6,2,2,1,1,2,2,2,1,1,2,3,1,2,1,1,2,3,3,2,1,1,1,4,3,2,2,1,1,0,2,6,6,1,1,2,6,6,1,1,3,1,1,7,83,
  1,1,4,1,2,2,1,1,0,1,14,1,1,3,1,1,1,1,3,3,1,3,1,1,1,6,6,2,2,2,2,7,83,1,2,1,9,38,1,1,3,1,2,1,1,1,2,7,84,9,38,0,0,1,9,39,1,5,2,5,
  1,1,2,1,9,37,1,1,4,2,2,2,10,1,1,4,2,2,2,11,1,1,4,2,1,1,1,1,1,5,2,2,1,1,1,1,1,3,2,2,7,83,1,5,3,2,6,7,83,1,3,3,2,6,1,1,1,2,1,7,
  83,1,1,4,2,2,2,2,1,1,3,2,2,1,1,2,3,2,1,2,1,2,4,2,2,2,7,83,1,14,2,2,2,1,1,3,6,2,2,1,14,3,2,2,14,1,1,4,6,2,2,14,1,1,4,6,2,2,2,1,
  5,1,2,1,4,1,4,1,2,5,2,2,2,2,9,40,1,3,2,1,1,1,1,2,14,2,1,2,3,2,1,14,1,5,3,5,5,5,1,4,3,4,4,4,1,1,3,14,2,10,1,1,2,2,14,0,0,1,7,85,
  1,5,2,5,2,1,4,2,4,2,1,1,3,14,2,11,0,1,4,2,2,8,85,6,1,4,2,4,1,1,3,1,5,1,3,1,4,1,2,4,2,2,2,2,1,2,4,2,6,2,2,1,1,5,6,2,2,2,2,1,
  1,2,2,10,1,0,4,2,2,2,9,40,1,0,5,2,2,2,9,41,2,0,1,6,2,2,1,1,2,2,0,1,5,1,7,81,7,81,7,81,2,1,0,2,14,2,1,1,4,14,2,1,2,1,2,2,1,9,42,1,
  1,3,2,2,10,1,5,2,2,6,1,4,2,2,6,1,2,3,2,2,6,1,1,3,2,6,1,1,1,3,2,2,11,1,1,3,14,2,2,0,1,6,6,1,2,2,2,1,0,1,3,2,7,88,1,1,1,2,2,11,
};
static const struct { const char *name; u16 sig; } wow_sigs[]={      /* sorted */
  {"AcquireSRWLockExclusive",315},{"AcquireSRWLockShared",315},{"AddAccessAllowedAce",320},{"AddAccessAllowedAceEx",327},{"AddAccessDeniedAce",320},
  {"AddAccessDeniedAceEx",327},{"AddMandatoryAce",327},{"AddVectoredContinueHandler",335},{"AddVectoredExceptionHandler",335},{"AdjustTokenPrivileges",341},
  {"AdjustWindowRect",350},{"AdjustWindowRectEx",356},{"AdjustWindowRectExForDpi",363},{"AllocateAndInitializeSid",371},{"AlphaBlend",385},{"AppendMenuA",239},
  {"AppendMenuW",239},{"Arc",399},{"AreDpiAwarenessContextsEqual",28},{"AreFileApisANSI",411},{"AssignProcessToJobObject",28},{"AttachConsole",246},
  {"AvRevertMmThreadCharacteristics",24},{"AvSetMmThreadCharacteristicsA",414},{"AvSetMmThreadCharacteristicsW",414},{"AvSetMmThreadPriority",419},
  {"BCryptGenRandom",424},{"Beep",431},{"BeginPaint",436},{"BitBlt",442},{"BrandingFormatString",454},{"BuildTrusteeWithNameW",458},{"BuildTrusteeWithSidA",464},
  {"BuildTrusteeWithSidW",458},{"CLSIDFromString",28},{"CallWindowProcA",470},{"CallWindowProcW",470},{"CancelIo",24},{"CancelIoEx",479},
  {"CancelMibChangeNotify2",24},{"CancelSynchronousIo",24},{"CancelWaitableTimer",24},{"ChangeWindowMessageFilterEx",320},{"CharLowerA",454},{"CharLowerW",454},
  {"CharNextA",454},{"CharNextW",454},{"CharPrevA",414},{"CharPrevW",414},{"CharUpperA",454},{"CharUpperBuffW",419},{"CharUpperW",454},{"CheckDlgButton",350},
  {"CheckMenuItem",350},{"CheckMenuRadioItem",363},{"CheckRadioButton",356},{"CheckTokenMembership",485},{"ChildWindowFromPoint",491},{"ChooseColorA",496},
  {"ChooseFontA",501},{"Chord",399},{"ClearCommBreak",24},{"ClientToScreen",28},{"CloseClipboard",411},{"CloseDesktop",24},{"CloseHandle",24},
  {"CloseWindowStation",24},{"CoCreateGuid",24},{"CoCreateInstance",506},{"CoCreateInstanceEx",514},{"CoDecrementMTAUsage",24},{"CoFreeUnusedLibraries",525},
  {"CoGetApartmentType",28},{"CoGetClassObject",528},{"CoIncrementMTAUsage",536},{"CoInitialize",24},{"CoInitializeEx",419},{"CoInitializeSecurity",540},
  {"CoSetProxyBlanket",553},{"CoTaskMemAlloc",454},{"CoTaskMemFree",47},{"CoTaskMemRealloc",414},{"CoUninitialize",525},{"CombineRgn",564},
  {"CommandLineToArgvW",571},{"CompareFileTime",28},{"CompareStringA",576},{"CompareStringEx",585},{"CompareStringOrdinal",597},{"CompareStringW",576},
  {"ConnectNamedPipe",479},{"ConvertInterfaceIndexToLuid",605},{"ConvertInterfaceLuidToGuid",28},{"ConvertSidToStringSidA",58},{"ConvertSidToStringSidW",58},
  {"ConvertStringSecurityDescriptorToSecurityDescriptorA",610},{"ConvertStringSecurityDescriptorToSecurityDescriptorW",610},{"ConvertStringSidToSidA",58},
  {"ConvertStringSidToSidW",58},{"CopyAcceleratorTableA",617},{"CopyAcceleratorTableW",617},{"CopyFileA",617},{"CopyFileExA",623},{"CopyFileExW",623},
  {"CopyFileW",617},{"CopyIcon",454},{"CopyImage",633},{"CopyRect",28},{"CopySid",641},{"CreateAcceleratorTableA",647},{"CreateAcceleratorTableW",647},
  {"CreateBitmap",652},{"CreateBitmapIndirect",660},{"CreateBrushIndirect",665},{"CreateCaret",424},{"CreateCompatibleBitmap",670},{"CreateCompatibleDC",454},
  {"CreateDCA",676},{"CreateDCW",676},{"CreateDIBSection",683},{"CreateDIBitmap",692},{"CreateDesktopW",701},{"CreateDialogIndirectParamA",711},
  {"CreateDialogIndirectParamW",711},{"CreateDialogParamA",711},{"CreateDialogParamW",711},{"CreateDirectoryA",720},{"CreateDirectoryW",720},
  {"CreateEllipticRgn",726},{"CreateEllipticRgnIndirect",454},{"CreateEventA",733},{"CreateEventExA",741},{"CreateEventExW",741},{"CreateEventW",733},
  {"CreateFileA",749},{"CreateFileMappingA",760},{"CreateFileMappingW",760},{"CreateFileW",749},{"CreateFontA",770},{"CreateFontIndirectA",454},
  {"CreateFontIndirectW",454},{"CreateFontW",770},{"CreateHatchBrush",787},{"CreateICA",676},{"CreateICW",676},{"CreateIcon",792},{"CreateIconFromResource",802},
  {"CreateIconFromResourceEx",809},{"CreateIconIndirect",819},{"CreateIoCompletionPort",824},{"CreateJobObjectA",831},{"CreateJobObjectW",831},{"CreateMenu",837},
  {"CreateMutexA",840},{"CreateMutexExA",741},{"CreateMutexExW",741},{"CreateMutexW",840},{"CreateNamedPipeA",847},{"CreateNamedPipeW",847},{"CreatePalette",454},
  {"CreatePatternBrush",454},{"CreatePen",859},{"CreatePenIndirect",454},{"CreatePipe",865},{"CreatePolygonRgn",670},{"CreatePopupMenu",837},
  {"CreateProcessA",873},{"CreateProcessAsUserW",890},{"CreateProcessW",908},{"CreateRectRgn",726},{"CreateRectRgnIndirect",454},{"CreateRemoteThread",925},
  {"CreateRemoteThreadEx",937},{"CreateRestrictedToken",950},{"CreateRoundRectRgn",964},{"CreateSemaphoreA",733},{"CreateSemaphoreExW",973},
  {"CreateSemaphoreW",733},{"CreateSolidBrush",983},{"CreateSymbolicLinkW",617},{"CreateThread",987},{"CreateToolhelp32Snapshot",787},
  {"CreateWaitableTimerA",840},{"CreateWaitableTimerExA",741},{"CreateWaitableTimerExW",741},{"CreateWaitableTimerW",840},{"CreateWellKnownSid",998},
  {"CreateWindowExA",1005},{"CreateWindowExW",1005},{"CreateWindowStationW",1020},{"CryptAcquireContextA",1028},{"CryptAcquireContextW",1028},
  {"CryptGenRandom",1036},{"CryptReleaseContext",419},{"DebugBreak",525},{"DecodePointer",454},{"DefDlgProcA",5},{"DefDlgProcW",5},{"DefWindowProcA",5},
  {"DefWindowProcW",5},{"DeleteCriticalSection",1042},{"DeleteDC",24},{"DeleteFileA",24},{"DeleteFileW",24},{"DeleteMenu",350},{"DeleteObject",24},
  {"DeleteProcThreadAttributeList",47},{"DestroyAcceleratorTable",24},{"DestroyCaret",411},{"DestroyIcon",24},{"DestroyMenu",24},{"DestroyWindow",24},
  {"DeviceIoControl",1047},{"DialogBoxIndirectParamA",711},{"DialogBoxIndirectParamW",711},{"DialogBoxParamA",711},{"DialogBoxParamW",711},
  {"DisableThreadLibraryCalls",24},{"DiscardVirtualMemory",28},{"DisconnectNamedPipe",24},{"DispatchMessageA",1059},{"DispatchMessageW",1059},
  {"DisplayConfigGetDeviceInfo",24},{"DrawEdge",424},{"DrawFocusRect",28},{"DrawIcon",320},{"DrawIconEx",1064},{"DrawMenuBar",24},{"DrawTextA",1076},
  {"DrawTextExA",1084},{"DrawTextExW",1084},{"DrawTextW",1076},{"DuplicateHandle",1093},{"DuplicateIcon",414},{"DuplicateToken",1103},{"DuplicateTokenEx",1109},
  {"Ellipse",363},{"EmptyClipboard",411},{"EnableMenuItem",350},{"EnableWindow",419},{"EncodePointer",454},{"EndDialog",28},{"EndPaint",1119},
  {"EnterCriticalSection",1042},{"EnumChildWindows",1125},{"EnumDisplayDevicesA",1132},{"EnumDisplayDevicesW",1132},{"EnumDisplayMonitors",1139},
  {"EnumDisplaySettingsA",1036},{"EnumDisplaySettingsExW",1132},{"EnumDisplaySettingsW",1036},{"EnumDynamicTimeZoneInformation",605},{"EnumFontFamiliesA",1147},
  {"EnumFontFamiliesExA",1155},{"EnumFontFamiliesExW",1155},{"EnumFontFamiliesW",1147},{"EnumProcesses",1036},{"EnumSystemLocalesW",1164},
  {"EnumUILanguagesW",1170},{"EqualPrefixSid",28},{"EqualRect",28},{"EqualRgn",28},{"EqualSid",28},{"ExcludeClipRect",363},{"ExitProcess",1177},
  {"ExitThread",1177},{"ExitWindowsEx",431},{"ExpandEnvironmentStringsA",617},{"ExpandEnvironmentStringsW",617},{"ExtCreatePen",1181},{"ExtSelectClipRgn",617},
  {"ExtTextOutA",1190},{"ExtTextOutW",1190},{"ExtractAssociatedIconA",1201},{"ExtractAssociatedIconW",1201},{"ExtractIconA",1207},{"ExtractIconExA",1213},
  {"ExtractIconExW",1213},{"ExtractIconW",1207},{"FileTimeToSystemTime",28},{"FillConsoleOutputAttribute",327},{"FillConsoleOutputCharacterA",327},
  {"FillRect",485},{"FillRgn",485},{"FindClose",24},{"FindFirstFileA",414},{"FindFirstFileExW",1221},{"FindFirstFileW",414},{"FindNextFileA",28},
  {"FindNextFileW",28},{"FindResourceA",1201},{"FindResourceExA",824},{"FindResourceExW",824},{"FindResourceW",1201},{"FindWindowA",414},{"FindWindowExA",676},
  {"FindWindowExW",676},{"FlashWindow",419},{"FlashWindowEx",1230},{"FlsAlloc",1235},{"FlsFree",246},{"FlsGetValue",983},{"FlsSetValue",605},
  {"FlushConsoleInputBuffer",24},{"FlushFileBuffers",24},{"FlushInstructionCache",485},{"FlushViewOfFile",28},{"FormatMessageA",1240},{"FormatMessageW",1240},
  {"FrameRect",485},{"FrameRgn",1250},{"FreeAddrInfoW",1258},{"FreeConsole",411},{"FreeEnvironmentStringsA",24},{"FreeEnvironmentStringsW",24},{"FreeLibrary",24},
  {"FreeLibraryAndExitThread",234},{"FreeMibTable",47},{"FreeSid",454},{"GdiFlush",411},{"GetACP",411},{"GetAce",1103},{"GetAclInformation",424},
  {"GetActiveWindow",837},{"GetAdaptersAddresses",1263},{"GetAddrInfoW",1272},{"GetAncestor",647},{"GetAsyncKeyState",246},
  {"GetAwarenessFromDpiAwarenessContext",24},{"GetBestInterface",605},{"GetBestInterfaceEx",28},{"GetBinaryTypeW",28},{"GetBitmapBits",1036},{"GetBkColor",24},
  {"GetBkMode",24},{"GetCPInfo",605},{"GetCapture",837},{"GetCaretBlinkTime",411},{"GetCharABCWidthsFloatA",320},{"GetCharWidth32A",320},{"GetCharWidth32W",320},
  {"GetCharWidthA",320},{"GetCharWidthW",320},{"GetCharacterPlacementW",1280},{"GetClassInfoA",1290},{"GetClassInfoExA",1297},{"GetClassInfoExW",1304},
  {"GetClassInfoW",1311},{"GetClassLongA",419},{"GetClassLongW",419},{"GetClientRect",28},{"GetClipBox",28},{"GetClipRgn",28},{"GetClipboardData",983},
  {"GetClipboardFormatNameA",1318},{"GetClipboardFormatNameW",1318},{"GetClipboardOwner",837},{"GetCommState",28},{"GetCommandLineA",837},{"GetCommandLineW",837},
  {"GetComputerNameA",28},{"GetComputerNameExW",641},{"GetComputerNameW",28},{"GetConsoleCP",411},{"GetConsoleCursorInfo",28},{"GetConsoleMode",28},
  {"GetConsoleOutputCP",411},{"GetConsoleScreenBufferInfo",28},{"GetConsoleWindow",837},{"GetCurrentDirectoryA",605},{"GetCurrentDirectoryW",605},
  {"GetCurrentObject",647},{"GetCurrentProcess",837},{"GetCurrentProcessExplicitAppUserModelID",536},{"GetCurrentProcessId",411},{"GetCurrentProcessToken",1324},
  {"GetCurrentProcessorNumber",411},{"GetCurrentThread",837},{"GetCurrentThreadId",411},{"GetCurrentThreadStackLimits",1327},{"GetCursorPos",24},{"GetDC",454},
  {"GetDIBits",1332},{"GetDateFormatW",1342},{"GetDesktopWindow",837},{"GetDeviceCaps",419},{"GetDialogBaseUnits",411},{"GetDiskFreeSpaceA",1351},
  {"GetDiskFreeSpaceExA",33},{"GetDiskFreeSpaceExW",33},{"GetDiskFreeSpaceW",1351},{"GetDisplayConfigBufferSizes",641},{"GetDlgCtrlID",24},{"GetDlgItem",647},
  {"GetDlgItemInt",1132},{"GetDlgItemTextA",1132},{"GetDlgItemTextW",1132},{"GetDoubleClickTime",411},{"GetDpiForMonitor",239},{"GetDpiForSystem",411},
  {"GetDpiForWindow",24},{"GetDriveTypeA",24},{"GetDriveTypeW",24},{"GetDynamicTimeZoneInformation",24},{"GetEffectiveRightsFromAclW",1359},
  {"GetEnvironmentStrings",837},{"GetEnvironmentStringsA",837},{"GetEnvironmentStringsW",837},{"GetEnvironmentVariableA",617},{"GetEnvironmentVariableW",617},
  {"GetExitCodeProcess",28},{"GetExitCodeThread",28},{"GetFileAttributesA",24},{"GetFileAttributesExA",1036},{"GetFileAttributesExW",1036},
  {"GetFileAttributesW",24},{"GetFileInformationByHandle",28},{"GetFileInformationByHandleEx",1132},{"GetFileInformationByName",1132},{"GetFileSize",28},
  {"GetFileSizeEx",28},{"GetFileTime",33},{"GetFileType",24},{"GetFinalPathNameByHandleA",424},{"GetFinalPathNameByHandleW",424},{"GetFocus",837},
  {"GetForegroundWindow",837},{"GetFullPathNameA",1366},{"GetFullPathNameW",1366},{"GetHandleInformation",28},{"GetIconInfo",1373},{"GetIfEntry2",24},
  {"GetIpForwardTable2",1379},{"GetIpInterfaceTable",1379},{"GetKernelObjectSecurity",1384},{"GetKeyState",246},{"GetKeyboardLayout",983},
  {"GetKeyboardLayoutList",1379},{"GetKeyboardState",24},{"GetLastError",411},{"GetLayout",24},{"GetLengthSid",24},{"GetLocalTime",47},{"GetLocaleInfoA",1392},
  {"GetLocaleInfoEx",1132},{"GetLocaleInfoW",1392},{"GetLogicalDriveStringsA",605},{"GetLogicalDriveStringsW",605},{"GetLogicalDrives",411},
  {"GetLogicalProcessorInformationEx",1399},{"GetLongPathNameA",617},{"GetLongPathNameW",617},{"GetMenu",454},{"GetMenuItemCount",24},{"GetMenuItemID",419},
  {"GetMenuItemInfoA",1406},{"GetMenuItemInfoW",1414},{"GetMenuItemRect",40},{"GetMenuState",350},{"GetMenuStringA",597},{"GetMenuStringW",597},
  {"GetMessageA",1422},{"GetMessageExtraInfo",837},{"GetMessagePos",411},{"GetMessageTime",411},{"GetMessageW",1422},{"GetModuleBaseNameA",564},
  {"GetModuleBaseNameW",564},{"GetModuleFileNameA",617},{"GetModuleFileNameExA",564},{"GetModuleFileNameExW",564},{"GetModuleFileNameW",617},
  {"GetModuleHandleA",454},{"GetModuleHandleExA",1430},{"GetModuleHandleExW",1430},{"GetModuleHandleW",454},{"GetMonitorInfoA",28},{"GetMonitorInfoW",28},
  {"GetNamedPipeClientProcessId",28},{"GetNamedPipeHandleStateA",1436},{"GetNamedPipeInfo",1351},{"GetNamedPipeServerProcessId",28},
  {"GetNamedSecurityInfoW",1446},{"GetNativeSystemInfo",1457},{"GetNextDlgGroupItem",1207},{"GetNextDlgTabItem",1207},{"GetNumberOfConsoleInputEvents",28},
  {"GetOEMCP",411},{"GetObjectA",1036},{"GetObjectType",24},{"GetObjectW",1036},{"GetOpenFileNameA",1462},{"GetOpenFileNameW",1467},
  {"GetOutlineTextMetricsA",1472},{"GetOverlappedResult",1479},{"GetOverlappedResultEx",1487},{"GetParent",454},{"GetPhysicallyInstalledSystemMemory",24},
  {"GetPixel",350},{"GetPriorityClass",24},{"GetPrivateProfileIntA",40},{"GetPrivateProfileIntW",40},{"GetPrivateProfileStringA",1496},
  {"GetPrivateProfileStringW",1496},{"GetProcAddress",414},{"GetProcessAffinityMask",1505},{"GetProcessHeap",837},{"GetProcessId",24},{"GetProcessIdOfThread",24},
  {"GetProcessMemoryInfo",617},{"GetProcessTimes",1351},{"GetProcessWindowStation",837},{"GetProcessWorkingSetSize",1505},{"GetProcessWorkingSetSizeEx",1511},
  {"GetProductInfo",1518},{"GetProfileIntA",617},{"GetProfileStringA",1526},{"GetPropA",414},{"GetPropW",414},{"GetQueueStatus",246},
  {"GetQueuedCompletionStatus",1534},{"GetQueuedCompletionStatusEx",1542},{"GetROP2",24},{"GetRgnBox",28},{"GetSaveFileNameA",1462},{"GetSaveFileNameW",1467},
  {"GetScrollInfo",1036},{"GetSecurityDescriptorControl",485},{"GetSecurityDescriptorDacl",1552},{"GetSecurityDescriptorGroup",1559},
  {"GetSecurityDescriptorLength",24},{"GetSecurityDescriptorOwner",1559},{"GetSecurityDescriptorSacl",1552},{"GetSecurityInfo",1446},{"GetShortPathNameW",617},
  {"GetSidIdentifierAuthority",454},{"GetSidLengthRequired",246},{"GetSidSubAuthority",647},{"GetSidSubAuthorityCount",454},{"GetStartupInfoA",1565},
  {"GetStartupInfoW",1570},{"GetStdHandle",983},{"GetStockObject",983},{"GetStretchBltMode",24},{"GetStringTypeA",1575},{"GetStringTypeW",1583},
  {"GetSubMenu",647},{"GetSysColor",246},{"GetSysColorBrush",983},{"GetSystemDefaultLCID",411},{"GetSystemDefaultLangID",411},{"GetSystemDirectoryA",419},
  {"GetSystemDirectoryW",419},{"GetSystemFirmwareTable",1392},{"GetSystemInfo",1457},{"GetSystemMenu",647},{"GetSystemMetrics",246},
  {"GetSystemMetricsForDpi",431},{"GetSystemPowerStatus",24},{"GetSystemTime",47},{"GetSystemTimeAsFileTime",47},{"GetSystemTimePreciseAsFileTime",47},
  {"GetSystemTimes",485},{"GetTempFileNameA",40},{"GetTempFileNameW",40},{"GetTempPathA",605},{"GetTempPathW",605},{"GetTextAlign",24},{"GetTextColor",24},
  {"GetTextExtentExPointA",1590},{"GetTextExtentPoint32A",40},{"GetTextExtentPoint32W",40},{"GetTextExtentPointA",40},{"GetTextExtentPointW",40},
  {"GetTextFaceA",1036},{"GetTextFaceW",1036},{"GetTextMetricsA",28},{"GetTextMetricsW",28},{"GetThreadDescription",58},{"GetThreadDesktop",983},
  {"GetThreadDpiAwarenessContext",837},{"GetThreadIOPendingFlag",28},{"GetThreadId",24},{"GetThreadLocale",411},{"GetThreadPriority",24},{"GetThreadTimes",1351},
  {"GetThreadUILanguage",411},{"GetTickCount",411},{"GetTickCount64",1600},{"GetTimeFormatW",1342},{"GetTimeZoneInformation",24},
  {"GetTimeZoneInformationForYear",641},{"GetTokenInformation",1384},{"GetUnicastIpAddressTable",1379},{"GetUserDefaultLCID",411},{"GetUserDefaultLangID",411},
  {"GetUserDefaultLocaleName",419},{"GetUserDefaultUILanguage",411},{"GetUserNameA",28},{"GetUserNameExW",641},{"GetUserNameW",28},
  {"GetUserObjectInformationW",1384},{"GetVersion",411},{"GetVersionExA",24},{"GetVersionExW",24},{"GetViewportOrgEx",28},{"GetVolumeInformationA",1603},
  {"GetVolumeInformationW",1603},{"GetVolumePathNameA",617},{"GetVolumePathNameW",617},{"GetWindow",647},{"GetWindowDC",454},{"GetWindowLongA",419},
  {"GetWindowLongW",419},{"GetWindowOrgEx",28},{"GetWindowPlacement",28},{"GetWindowRect",28},{"GetWindowTextA",617},{"GetWindowTextLengthA",24},
  {"GetWindowTextLengthW",24},{"GetWindowTextW",617},{"GetWindowThreadProcessId",28},{"GetWindowsDirectoryA",419},{"GetWindowsDirectoryW",419},
  {"GlobalAlloc",1614},{"GlobalFree",454},{"GlobalLock",454},{"GlobalMemoryStatus",1619},{"GlobalMemoryStatusEx",24},{"GlobalReAlloc",1207},{"GlobalUnlock",24},
  {"GradientFill",1624},{"HeapAlloc",1633},{"HeapCreate",1639},{"HeapFree",1036},{"HeapQueryInformation",528},{"HeapReAlloc",5},{"HeapSetInformation",239},
  {"HeapSize",1633},{"HeapValidate",1036},{"HideCaret",24},{"HiliteMenuItem",424},{"HttpQueryInfoA",1645},{"IIDFromString",28},{"ILCreateFromPathA",454},
  {"ILCreateFromPathW",454},{"ILFree",47},{"IcmpCloseHandle",24},{"IcmpCreateFile",837},{"IcmpSendEcho",1653},{"ImageList_Add",485},{"ImageList_AddMasked",617},
  {"ImageList_Create",1665},{"ImageList_Destroy",24},{"ImageList_GetImageCount",24},{"ImageList_ReplaceIcon",1036},{"ImageList_SetBkColor",419},
  {"ImmGetCompositionStringW",1132},{"ImmGetContext",454},{"ImmReleaseContext",28},{"ImmSetCompositionFontA",28},{"ImmSetCompositionWindow",28},
  {"ImpersonateSelf",246},{"InetNtopA",1673},{"InetNtopW",1673},{"InetPtonA",641},{"InetPtonW",641},{"InflateRect",350},{"InitCommonControls",525},
  {"InitCommonControlsEx",24},{"InitOnceBeginInitialize",1680},{"InitOnceComplete",1688},{"InitOnceExecuteOnce",1695},{"InitOnceInitialize",1704},
  {"InitSecurityInterfaceA",837},{"InitSecurityInterfaceW",837},{"InitializeAcl",350},{"InitializeConditionVariable",1709},{"InitializeCriticalSection",1042},
  {"InitializeCriticalSectionAndSpinCount",1714},{"InitializeCriticalSectionEx",1720},{"InitializeProcThreadAttributeList",1727},{"InitializeSListHead",47},
  {"InitializeSRWLock",315},{"InitializeSecurityDescriptor",419},{"InitializeSid",617},{"InsertMenuA",1734},{"InsertMenuItemA",1742},{"InsertMenuItemW",1750},
  {"InsertMenuW",1734},{"InterlockedCompareExchange",350},{"InterlockedCompareExchange64",1758},{"InterlockedDecrement",24},{"InterlockedExchange",419},
  {"InterlockedExchangeAdd",419},{"InterlockedFlushSList",454},{"InterlockedIncrement",24},{"InterlockedPopEntrySList",454},{"InterlockedPushEntrySList",1764},
  {"InterlockedPushListSListEx",1770},{"InternetCloseHandle",24},{"InternetGetConnectedState",419},{"InternetOpenA",1779},{"InternetOpenUrlA",1787},
  {"InternetOpenUrlW",1787},{"InternetOpenW",1779},{"InternetQueryDataAvailable",40},{"InternetQueryOptionA",239},{"InternetReadFile",40},
  {"InternetSetOptionA",1132},{"IntersectClipRect",363},{"IntersectRect",485},{"InvalidateRect",617},{"InvalidateRgn",617},{"InvertRect",28},{"IsBadReadPtr",28},
  {"IsBadWritePtr",28},{"IsCharAlphaA",246},{"IsDBCSLeadByteEx",431},{"IsDebuggerPresent",411},{"IsDialogMessageA",1796},{"IsDialogMessageW",1796},
  {"IsDlgButtonChecked",419},{"IsIconic",24},{"IsMenu",24},{"IsOS",246},{"IsProcessInJob",485},{"IsProcessorFeaturePresent",246},{"IsRectEmpty",24},
  {"IsThreadAFiber",411},{"IsThreadDesktopComposited",411},{"IsUserAnAdmin",411},{"IsValidAcl",24},{"IsValidCodePage",246},{"IsValidDpiAwarenessContext",24},
  {"IsValidLocale",431},{"IsValidSecurityDescriptor",24},{"IsValidSid",24},{"IsWindow",24},{"IsWindowEnabled",24},{"IsWindowVisible",24},{"IsWow64Process",28},
  {"IsWow64Process2",485},{"IsZoomed",24},{"K32EnumProcessModules",1802},{"K32EnumProcesses",1036},{"K32GetModuleBaseNameA",564},{"K32GetModuleBaseNameW",564},
  {"K32GetModuleFileNameExA",564},{"K32GetModuleFileNameExW",564},{"K32GetProcessMemoryInfo",1809},{"KillTimer",28},{"LCIDToLocaleName",1816},
  {"LCMapStringA",576},{"LCMapStringEx",585},{"LCMapStringW",576},{"LeaveCriticalSection",1042},{"LineTo",350},{"LoadAcceleratorsA",414},
  {"LoadAcceleratorsW",414},{"LoadBitmapA",414},{"LoadBitmapW",414},{"LoadCursorA",414},{"LoadCursorW",414},{"LoadIconA",414},{"LoadIconW",414},
  {"LoadImageA",1823},{"LoadImageW",1823},{"LoadLibraryA",454},{"LoadLibraryExA",1207},{"LoadLibraryExW",1207},{"LoadLibraryW",454},{"LoadMenuA",414},
  {"LoadMenuIndirectA",454},{"LoadMenuIndirectW",454},{"LoadMenuW",414},{"LoadResource",414},{"LoadStringA",1132},{"LoadStringW",1132},{"LocalAlloc",1614},
  {"LocalFileTimeToFileTime",28},{"LocalFree",454},{"LocalReAlloc",1207},{"LockFile",363},{"LockFileEx",1832},{"LockResource",454},
  {"LookupIconIdFromDirectory",419},{"LookupIconIdFromDirectoryEx",363},{"LookupPrivilegeValueA",485},{"LookupPrivilegeValueW",485},{"LsaFreeMemory",24},
  {"MapDialogRect",28},{"MapViewOfFile",1842},{"MapViewOfFileEx",1850},{"MapVirtualKeyA",431},{"MapVirtualKeyExA",1859},{"MapVirtualKeyExW",1859},
  {"MapVirtualKeyW",431},{"MapWindowPoints",564},{"MessageBeep",246},{"MessageBoxA",564},{"MessageBoxIndirectW",1865},{"MessageBoxW",564},{"ModifyMenuA",1734},
  {"ModifyMenuW",1734},{"MonitorFromPoint",1870},{"MonitorFromRect",647},{"MonitorFromWindow",647},{"MoveFileA",28},{"MoveFileExA",617},{"MoveFileExW",617},
  {"MoveFileW",28},{"MoveFileWithProgressA",1875},{"MoveFileWithProgressW",1875},{"MoveToEx",320},{"MoveWindow",1884},{"MsgWaitForMultipleObjects",1893},
  {"MsgWaitForMultipleObjectsEx",1893},{"MulDiv",1901},{"MultiByteToWideChar",576},{"NotifyIpInterfaceChange",1907},{"NotifyRouteChange2",1907},
  {"NotifyUnicastIpAddressChange",1907},{"NtClose",24},{"NtDelayExecution",605},{"NtQueryInformationProcess",1384},{"NtQueryMultipleValueKey",1916},
  {"NtQueryObject",1384},{"NtQuerySystemInformation",1583},{"NtQueryVolumeInformationFile",1926},{"NtWaitForSingleObject",1036},{"NtYieldExecution",411},
  {"OfferVirtualMemory",617},{"OffsetRect",350},{"OffsetRgn",350},{"OffsetViewportOrgEx",320},{"OffsetWindowOrgEx",320},{"OleInitialize",24},
  {"OleUninitialize",525},{"OpenClipboard",24},{"OpenDesktopW",802},{"OpenEventA",1935},{"OpenEventW",1935},{"OpenFileMappingA",1935},{"OpenFileMappingW",1935},
  {"OpenInputDesktop",859},{"OpenMutexW",1935},{"OpenProcess",859},{"OpenProcessToken",1103},{"OpenSemaphoreW",1935},{"OpenThread",859},{"OpenThreadToken",1727},
  {"OpenWaitableTimerW",1935},{"OpenWindowStationW",670},{"OutputDebugStringA",47},{"OutputDebugStringW",47},{"PaintRgn",28},{"PatBlt",1884},
  {"PathAddBackslashW",454},{"PathAppendA",28},{"PathAppendW",28},{"PathCchAppend",485},{"PathCchCombine",33},{"PathCchCombineEx",1526},
  {"PathCchRemoveFileSpec",28},{"PathCchSkipRoot",58},{"PathCombineA",1201},{"PathCombineW",1201},{"PathFileExistsA",24},{"PathFileExistsW",24},
  {"PathFindExtensionA",454},{"PathFindExtensionW",454},{"PathFindFileNameA",454},{"PathFindFileNameW",454},{"PathIsDirectoryA",24},{"PathIsDirectoryW",24},
  {"PathIsRelativeA",24},{"PathIsRelativeW",24},{"PathRemoveExtensionW",47},{"PathRemoveFileSpecA",24},{"PathRemoveFileSpecW",24},{"PathStripPathA",47},
  {"PathStripPathW",47},{"PeekConsoleInputA",40},{"PeekConsoleInputW",40},{"PeekMessageA",1941},{"PeekMessageW",1941},{"PeekNamedPipe",1950},{"Pie",399},
  {"PlaySound",617},{"PlaySoundA",617},{"PlaySoundW",617},{"PolyBezier",617},{"PolyBezierTo",617},{"PolyPolygon",564},{"Polygon",617},{"Polyline",617},
  {"PolylineTo",617},{"PostMessageA",239},{"PostMessageW",239},{"PostQueuedCompletionStatus",1959},{"PostQuitMessage",1177},{"PostThreadMessageA",1967},
  {"PostThreadMessageW",1967},{"PrefetchVirtualMemory",1974},{"PrivateExtractIconsW",1982},{"Process32First",1993},{"Process32FirstW",1999},
  {"Process32Next",1993},{"Process32NextW",1999},{"ProcessPrng",28},{"PtInRect",2005},{"PtInRegion",350},{"PulseEvent",24},{"QueryDepthSList",24},
  {"QueryDisplayConfig",2010},{"QueryFullProcessImageNameW",239},{"QueryInformationJobObject",1384},{"QueryInterruptTime",47},{"QueryInterruptTimePrecise",47},
  {"QueryPerformanceCounter",24},{"QueryPerformanceFrequency",24},{"QueryUnbiasedInterruptTime",24},{"QueryUnbiasedInterruptTimePrecise",47},
  {"QueueUserAPC",2019},{"RaiseException",2026},{"RaiseFailFastException",2033},{"ReadConsoleA",2040},{"ReadConsoleInputA",40},{"ReadConsoleInputW",40},
  {"ReadConsoleW",2040},{"ReadFile",2048},{"ReadFileEx",2057},{"RealizePalette",24},{"ReclaimVirtualMemory",28},{"RectInRegion",28},{"Rectangle",363},
  {"RedrawWindow",564},{"RegCloseKey",24},{"RegCreateKeyA",2067},{"RegCreateKeyExA",2073},{"RegCreateKeyExW",2073},{"RegCreateKeyW",2067},{"RegDeleteKeyA",28},
  {"RegDeleteKeyExA",424},{"RegDeleteKeyExW",424},{"RegDeleteKeyW",28},{"RegDeleteTreeA",28},{"RegDeleteTreeW",28},{"RegDeleteValueA",28},{"RegDeleteValueW",28},
  {"RegEnumKeyA",1132},{"RegEnumKeyExA",2086},{"RegEnumKeyExW",2086},{"RegEnumKeyW",1132},{"RegEnumValueA",2086},{"RegEnumValueW",2086},{"RegFlushKey",24},
  {"RegGetValueA",2097},{"RegGetValueW",2097},{"RegNotifyChangeKeyValue",2107},{"RegOpenKeyA",2067},{"RegOpenKeyExA",2115},{"RegOpenKeyExW",2115},
  {"RegOpenKeyW",2067},{"RegOverridePredefKey",28},{"RegQueryInfoKeyA",2123},{"RegQueryInfoKeyW",2123},{"RegQueryValueA",33},{"RegQueryValueExA",2138},
  {"RegQueryValueExW",2138},{"RegSetKeyValueA",2147},{"RegSetKeyValueW",2147},{"RegSetValueExA",2156},{"RegSetValueExW",2156},{"RegisterClassA",2165},
  {"RegisterClassExA",2170},{"RegisterClassExW",2175},{"RegisterClassW",2180},{"RegisterClipboardFormatA",24},{"RegisterClipboardFormatW",24},
  {"RegisterWaitForSingleObject",2185},{"RegisterWindowMessageA",24},{"RegisterWindowMessageW",24},{"ReleaseCapture",411},{"ReleaseDC",28},{"ReleaseMutex",24},
  {"ReleaseSRWLockExclusive",315},{"ReleaseSRWLockShared",315},{"ReleaseSemaphore",1036},{"RemoveDirectoryA",24},{"RemoveDirectoryW",24},{"RemoveMenu",350},
  {"RemovePropA",414},{"RemovePropW",414},{"RemoveVectoredContinueHandler",24},{"RemoveVectoredExceptionHandler",24},{"ReplaceFileW",2195},{"ResetEvent",24},
  {"RestoreDC",419},{"ResumeThread",24},{"RevertToSelf",411},{"RoInitialize",246},{"RoUninitialize",525},{"RoundRect",2204},{"RtlCompareMemory",1201},
  {"RtlFreeUnicodeString",2214},{"RtlGetNtVersionNumbers",2219},{"RtlGetVersion",24},{"RtlInitUnicodeString",2225},{"RtlIpv4AddressToStringA",414},
  {"RtlIpv4AddressToStringW",414},{"RtlNtStatusToDosError",246},{"RtlPcToFileHeader",2231},{"RtlUTF8ToUnicodeN",1384},{"RtlUnicodeToUTF8N",1384},
  {"SHAddToRecentDocs",2236},{"SHAppBarMessage",2241},{"SHBrowseForFolderA",2247},{"SHBrowseForFolderW",2252},{"SHChangeNotify",2257},
  {"SHCloneSpecialIDList",670},{"SHCreateDirectoryExA",2264},{"SHCreateDirectoryExW",2264},{"SHCreateItemFromParsingName",2271},{"SHFileOperationA",2278},
  {"SHFileOperationW",2283},{"SHGetFileInfoA",2288},{"SHGetFileInfoW",2297},{"SHGetFolderLocation",2306},{"SHGetFolderPathA",1384},{"SHGetFolderPathW",1384},
  {"SHGetKnownFolderPath",1366},{"SHGetPathFromIDList",28},{"SHGetPathFromIDListA",28},{"SHGetPathFromIDListW",28},{"SHGetPropertyStoreForWindow",2067},
  {"SHGetSpecialFolderLocation",1103},{"SHGetSpecialFolderPathA",424},{"SHGetSpecialFolderPathW",424},{"SHGetStockIconInfo",2314},{"SaveDC",24},
  {"ScreenToClient",28},{"ScrollConsoleScreenBufferA",2321},{"ScrollConsoleScreenBufferW",2321},{"SearchPathW",2329},{"SelectClipRgn",28},{"SelectObject",414},
  {"SelectPalette",1207},{"SendDlgItemMessageA",2338},{"SendDlgItemMessageW",2338},{"SendMessageA",5},{"SendMessageTimeoutA",2346},{"SendMessageTimeoutW",2346},
  {"SendMessageW",5},{"SetActiveWindow",454},{"SetBitmapBits",1036},{"SetBkColor",419},{"SetBkMode",419},{"SetBrushOrgEx",320},{"SetCapture",454},
  {"SetCaretPos",431},{"SetClassLongA",350},{"SetClassLongW",350},{"SetClipboardData",1614},{"SetCommBreak",24},{"SetCommState",28},{"SetCommTimeouts",28},
  {"SetConsoleCP",246},{"SetConsoleCtrlHandler",2356},{"SetConsoleCursorInfo",28},{"SetConsoleCursorPosition",419},{"SetConsoleMode",419},
  {"SetConsoleOutputCP",246},{"SetConsoleScreenBufferSize",419},{"SetConsoleTextAttribute",419},{"SetConsoleTitleA",24},{"SetConsoleWindowInfo",1036},
  {"SetCriticalSectionSpinCount",1714},{"SetCurrentDirectoryA",24},{"SetCurrentDirectoryW",24},{"SetCurrentProcessExplicitAppUserModelID",24},{"SetCursor",454},
  {"SetDIBits",1332},{"SetDIBitsToDevice",2362},{"SetDefaultDllDirectories",246},{"SetDlgItemInt",356},{"SetDlgItemTextA",1036},{"SetDlgItemTextW",1036},
  {"SetEndOfFile",24},{"SetEntriesInAclA",2377},{"SetEntriesInAclW",2385},{"SetEnvironmentVariableA",28},{"SetEnvironmentVariableW",28},{"SetErrorMode",246},
  {"SetEvent",24},{"SetFileAttributesA",419},{"SetFileAttributesW",419},{"SetFileInformationByHandle",1132},{"SetFilePointer",1132},{"SetFilePointerEx",2393},
  {"SetFileTime",33},{"SetFocus",454},{"SetForegroundWindow",24},{"SetGraphicsMode",419},{"SetHandleInformation",350},{"SetInformationJobObject",1132},
  {"SetKernelObjectSecurity",1036},{"SetKeyboardState",24},{"SetLastError",1177},{"SetLayeredWindowAttributes",356},{"SetLayout",419},{"SetMapMode",419},
  {"SetMapperFlags",419},{"SetMenu",28},{"SetMenuDefaultItem",350},{"SetMenuInfo",2400},{"SetMenuItemInfoA",1742},{"SetMenuItemInfoW",1750},
  {"SetNamedPipeHandleState",33},{"SetNamedSecurityInfoW",2406},{"SetPaletteEntries",320},{"SetPixel",356},{"SetPixelV",356},{"SetPolyFillMode",419},
  {"SetPriorityClass",419},{"SetProcessDefaultLayout",246},{"SetProcessDpiAwarenessContext",24},{"SetProcessWindowStation",24},{"SetProcessWorkingSetSize",485},
  {"SetProcessWorkingSetSizeEx",564},{"SetPropA",485},{"SetPropW",485},{"SetROP2",419},{"SetRect",363},{"SetRectEmpty",24},{"SetRectRgn",363},
  {"SetScrollInfo",1132},{"SetSecurityDescriptorControl",350},{"SetSecurityDescriptorDacl",1132},{"SetSecurityDescriptorGroup",617},
  {"SetSecurityDescriptorOwner",617},{"SetSecurityDescriptorSacl",1132},{"SetSecurityInfo",2406},{"SetStdHandle",605},{"SetStretchBltMode",419},
  {"SetTextAlign",419},{"SetTextCharacterExtra",419},{"SetTextColor",419},{"SetThreadAffinityMask",414},{"SetThreadDescription",28},{"SetThreadDesktop",24},
  {"SetThreadDpiAwarenessContext",454},{"SetThreadIdealProcessor",419},{"SetThreadLocale",246},{"SetThreadPriority",419},{"SetThreadPriorityBoost",419},
  {"SetThreadStackGuarantee",24},{"SetThreadUILanguage",246},{"SetTimer",2416},{"SetTokenInformation",1132},{"SetUnhandledExceptionFilter",2424},
  {"SetViewportOrgEx",320},{"SetWaitableTimer",2429},{"SetWaitableTimerEx",2439},{"SetWindowLongA",350},{"SetWindowLongW",350},{"SetWindowOrgEx",320},
  {"SetWindowPlacement",28},{"SetWindowPos",2451},{"SetWindowRgn",617},{"SetWindowTextA",28},{"SetWindowTextW",28},{"SetupDiDestroyDeviceInfoList",24},
  {"SetupDiEnumDeviceInfo",2461},{"SetupDiEnumDeviceInterfaces",2468},{"SetupDiGetClassDevsA",824},{"SetupDiGetClassDevsW",824},{"ShellAboutA",33},
  {"ShellAboutW",33},{"ShellExecuteA",2478},{"ShellExecuteExA",2487},{"ShellExecuteExW",2492},{"ShellExecuteW",2478},{"Shell_NotifyIconA",2497},
  {"Shell_NotifyIconGetRect",2503},{"Shell_NotifyIconW",2509},{"ShowCaret",24},{"ShowCursor",246},{"ShowWindow",419},{"SignalObjectAndWait",424},
  {"SizeofResource",28},{"Sleep",1177},{"SleepConditionVariableCS",2515},{"SleepConditionVariableSRW",2523},{"SleepEx",431},{"StrCmpIW",28},{"StrStrA",414},
  {"StrStrIA",414},{"StrStrIW",414},{"StrStrW",414},{"StretchBlt",385},{"StretchDIBits",2532},{"StringFromCLSID",58},{"StringFromGUID2",617},{"StringFromIID",58},
  {"SubtractRect",485},{"SuspendThread",24},{"SwitchDesktop",24},{"SwitchToThread",411},{"SysAllocString",454},{"SysAllocStringLen",647},{"SysFreeString",47},
  {"SysReAllocString",2548},{"SysStringByteLen",24},{"SysStringLen",24},{"SystemFunction036",419},{"SystemParametersInfoA",1392},
  {"SystemParametersInfoForDpi",2553},{"SystemParametersInfoW",1392},{"SystemTimeToFileTime",28},{"SystemTimeToTzSpecificLocalTime",485},
  {"SystemTimeToTzSpecificLocalTimeEx",485},{"TerminateJobObject",419},{"TerminateProcess",419},{"TerminateThread",419},{"TextOutA",2107},{"TextOutW",2107},
  {"TlsAlloc",411},{"TlsFree",246},{"TlsGetValue",983},{"TlsSetValue",605},{"ToAsciiEx",2561},{"ToUnicode",2570},{"ToUnicodeEx",2579},{"TrackMouseEvent",2589},
  {"TrackPopupMenu",2594},{"TrackPopupMenuEx",2604},{"TranslateAcceleratorA",2613},{"TranslateAcceleratorW",2613},{"TranslateCharsetInfo",617},
  {"TranslateMessage",2620},{"TransparentBlt",385},{"TryAcquireSRWLockExclusive",2625},{"TryAcquireSRWLockShared",2625},{"TryEnterCriticalSection",2630},
  {"TzSpecificLocalTimeToSystemTime",485},{"TzSpecificLocalTimeToSystemTimeEx",485},{"URLDownloadToFileA",2321},{"URLDownloadToFileW",2321},
  {"UnhandledExceptionFilter",0},{"UnionRect",485},{"UnlockFile",363},{"UnlockFileEx",2635},{"UnmapViewOfFile",24},{"UnrealizeObject",24},{"UnregisterClassA",28},
  {"UnregisterClassW",28},{"UnregisterWait",24},{"UnregisterWaitEx",28},{"UpdateColors",24},{"UpdateProcThreadAttribute",2644},{"UpdateWindow",24},
  {"ValidateRgn",28},{"VariantClear",2654},{"VariantInit",2659},{"VerSetConditionMask",2664},{"VerifyVersionInfoA",2670},{"VerifyVersionInfoW",2670},
  {"VirtualAlloc",2676},{"VirtualAlloc2",2683},{"VirtualAllocEx",2694},{"VirtualFree",617},{"VirtualFreeEx",564},{"VirtualLock",28},{"VirtualProtect",40},
  {"VirtualProtectEx",2321},{"VirtualQuery",2702},{"VirtualQueryEx",2709},{"VirtualUnlock",28},{"WSAAsyncSelect",424},{"WSACleanup",411},{"WSAGetLastError",411},
  {"WSAIoctl",2717},{"WSASetLastError",1177},{"WSASocketA",2731},{"WSASocketW",2731},{"WSAStartup",2740},{"WaitForInputIdle",419},{"WaitForMultipleObjects",2746},
  {"WaitForMultipleObjectsEx",1893},{"WaitForSingleObject",419},{"WaitForSingleObjectEx",350},{"WaitNamedPipeA",419},{"WaitNamedPipeW",419},{"WaitOnAddress",564},
  {"WakeAllConditionVariable",1709},{"WakeByAddressAll",47},{"WakeByAddressSingle",47},{"WakeConditionVariable",1709},{"WideCharToMultiByte",2753},
  {"WinHelpA",40},{"WinHelpW",40},{"WindowFromPoint",2764},{"WriteConsoleA",2040},{"WriteConsoleW",2040},{"WriteFile",2048},{"WritePrivateProfileStringA",33},
  {"WritePrivateProfileStringW",33},{"ZwClose",24},{"ZwDelayExecution",605},{"_TrackMouseEvent",2589},{"__WSAFDIsSet",2768},{"___lc_codepage_func",291},
  {"___mb_cur_max_func",291},{"__acrt_iob_func",2774},{"__daylight",1324},{"__doserrno",1324},{"__dstbias",1324},{"__fpe_flt_rounds",291},{"__iob_func",2778},
  {"__iscsym",2781},{"__iscsymf",2781},{"__p___argc",1324},{"__p___argv",2785},{"__p___wargc",1324},{"__p___wargv",2785},{"__p__commode",1324},
  {"__p__environ",2785},{"__p__fmode",1324},{"__p__pgmptr",2785},{"__p__wenviron",2785},{"__p__wpgmptr",2785},{"__pctype_func",1324},{"__set_app_type",311},
  {"__setusermatherr",2788},{"__stdio_common_vfprintf",2793},{"__stdio_common_vfprintf_p",2793},{"__stdio_common_vfprintf_s",2793},
  {"__stdio_common_vfscanf",2793},{"__stdio_common_vfwprintf",2793},{"__stdio_common_vfwprintf_p",2793},{"__stdio_common_vfwprintf_s",2793},
  {"__stdio_common_vfwscanf",2793},{"__stdio_common_vsnprintf_s",2802},{"__stdio_common_vsnwprintf_s",2802},{"__stdio_common_vsprintf",2813},
  {"__stdio_common_vsprintf_p",2813},{"__stdio_common_vsprintf_s",2813},{"__stdio_common_vsscanf",2813},{"__stdio_common_vswprintf",2813},
  {"__stdio_common_vswprintf_p",2813},{"__stdio_common_vswprintf_s",2813},{"__stdio_common_vswscanf",2813},{"__sys_errlist",2785},{"__sys_nerr",1324},
  {"__timezone",1324},{"__tzname",2785},{"_abs64",2823},{"_access",2827},{"_access_s",2827},{"_aligned_free",276},{"_aligned_malloc",2832},
  {"_aligned_msize",2837},{"_aligned_offset_malloc",2837},{"_aligned_realloc",2837},{"_amsg_exit",311},{"_assert",2843},{"_atoi64",2849},{"_beginthread",2853},
  {"_beginthreadex",2860},{"_c_exit",280},{"_callnewh",2870},{"_calloc_base",2832},{"_cexit",280},{"_chdir",2870},{"_chgsign",2874},{"_chmod",2827},
  {"_chsize",2878},{"_chsize_s",2883},{"_clearfp",291},{"_close",2781},{"_commit",2781},{"_configthreadlocale",2781},{"_configure_narrow_argv",2781},
  {"_configure_wide_argv",2781},{"_control87",2878},{"_controlfp",2878},{"_controlfp_s",2888},{"_copysign",2894},{"_copysignf",2899},{"_create_locale",2904},
  {"_crt_atexit",2909},{"_ctime64",2914},{"_dclass",2918},{"_difftime32",2922},{"_difftime64",2927},{"_dsign",2918},{"_dup",2781},{"_dup2",2878},
  {"_dupenv_s",2932},{"_endthread",280},{"_endthreadex",311},{"_eof",2781},{"_errno",1324},{"_execute_onexit_table",2938},{"_exit",311},{"_expand",2832},
  {"_fcloseall",291},{"_fdclass",2943},{"_fdopen",2947},{"_fdsign",2943},{"_fflush_nolock",2952},{"_fgetc_nolock",2952},{"_fgetwc_nolock",2952},
  {"_filelength",2781},{"_filelengthi64",2956},{"_fileno",2952},{"_finite",2918},{"_finitef",2943},{"_flushall",291},{"_fpreset",280},{"_fputc_nolock",2960},
  {"_fputwc_nolock",2960},{"_fread_nolock",2965},{"_free_base",276},{"_free_locale",2972},{"_fseek_nolock",2977},{"_fseeki64",2983},{"_fseeki64_nolock",2983},
  {"_fsopen",2989},{"_fstat64",2995},{"_fstat64i32",2995},{"_ftell_nolock",2952},{"_ftelli64",3000},{"_ftelli64_nolock",3000},{"_ftime64",276},
  {"_ftime64_s",2870},{"_fullpath",2837},{"_fwrite_nolock",2965},{"_get_current_locale",1324},{"_get_daylight",2870},{"_get_dstbias",2870},{"_get_errno",2870},
  {"_get_fmode",2870},{"_get_initial_narrow_environment",2785},{"_get_initial_wide_environment",2785},{"_get_invalid_parameter_handler",1324},
  {"_get_narrow_winmain_command_line",1324},{"_get_osfhandle",3004},{"_get_pgmptr",3008},{"_get_timezone",2870},{"_get_tzname",3012},
  {"_get_wide_winmain_command_line",1324},{"_get_wpgmptr",3008},{"_getc_nolock",2952},{"_getch",291},{"_getcwd",3019},{"_getdcwd",3024},{"_getdrives",291},
  {"_getmaxstdio",291},{"_getpid",291},{"_gmtime32",2914},{"_gmtime32_s",300},{"_gmtime64",2914},{"_gmtime64_s",300},{"_hypot",2894},{"_hypotf",2899},
  {"_i64toa",3030},{"_i64toa_s",3036},{"_i64tow",3030},{"_i64tow_s",3036},{"_initialize_narrow_environment",291},{"_initialize_onexit_table",2938},
  {"_initialize_wide_environment",291},{"_initterm",3043},{"_initterm_e",3048},{"_invalid_parameter_noinfo",280},{"_invalid_parameter_noinfo_noreturn",280},
  {"_isatty",2781},{"_isctype",2878},{"_isctype_l",3053},{"_isnan",2918},{"_isnanf",2943},{"_iswctype_l",3053},{"_itoa",3024},{"_itoa_s",3060},{"_itow",3024},
  {"_itow_s",3060},{"_kbhit",291},{"_localtime64",2914},{"_localtime64_s",300},{"_lock",311},{"_lock_file",3067},{"_locking",3071},{"_logb",2874},{"_lseek",3071},
  {"_lseeki64",3077},{"_ltoa",3024},{"_ltoa_s",3060},{"_ltow",3024},{"_ltow_s",3060},{"_malloc_base",2914},{"_mbclen",2914},{"_mbschr",3019},{"_mbsdec",2832},
  {"_mbsinc",2914},{"_mbslen",2914},{"_mbstowcs_s_l",3083},{"_memicmp",305},{"_mkdir",2870},{"_mktemp",2914},{"_mktemp_s",300},{"_mktime64",2849},{"_msize",2914},
  {"_msize_base",2914},{"_onexit",3093},{"_open",2888},{"_open_osfhandle",2827},{"_pipe",2888},{"_putc_nolock",2960},{"_putenv",2870},{"_putenv_s",300},
  {"_query_new_handler",1324},{"_read",3098},{"_realloc_base",2832},{"_recalloc",2837},{"_register_onexit_function",3104},
  {"_register_thread_local_exe_atexit_callback",3111},{"_rmdir",2870},{"_scalb",3116},{"_seh_filter_dll",2995},{"_seh_filter_exe",2995},
  {"_set_abort_behavior",2878},{"_set_app_type",311},{"_set_errno",2781},{"_set_fmode",2781},{"_set_invalid_parameter_handler",3121},{"_set_new_mode",2781},
  {"_setmaxstdio",2781},{"_setmode",2878},{"_snprintf",3126},{"_snwprintf",3133},{"_sopen",3140},{"_sopen_s",3147},{"_stat64",300},{"_stat64i32",300},
  {"_statusfp",291},{"_strcoll_l",3155},{"_strdate",2914},{"_strdup",2914},{"_stricmp",300},{"_stricoll",300},{"_strlwr",2914},{"_strlwr_s",300},
  {"_strnicmp",305},{"_strrev",2914},{"_strtime",2914},{"_strtod_l",3162},{"_strtoi64",3169},{"_strtoui64",3169},{"_strupr",2914},{"_strupr_s",300},
  {"_tell",2781},{"_telli64",2956},{"_time32",2870},{"_time64",2849},{"_tolower",2781},{"_toupper",2781},{"_towlower_l",3175},{"_towupper_l",3175},{"_tzset",280},
  {"_ui64toa",3030},{"_ui64toa_s",3036},{"_ui64tow",3030},{"_ui64tow_s",3036},{"_ultoa",3024},{"_ultoa_s",3060},{"_ultow",3024},{"_ungetc_nolock",2960},
  {"_ungetwc_nolock",2960},{"_unlink",2870},{"_unlock",311},{"_unlock_file",3067},{"_vscprintf",300},{"_vscwprintf",300},{"_vsnprintf",3181},{"_vsnwprintf",3181},
  {"_waccess",2827},{"_waccess_s",2827},{"_wasctime",2914},{"_wassert",2843},{"_wchdir",2870},{"_wchmod",2827},{"_wcreate_locale",2904},{"_wcsdup",2914},
  {"_wcserror",3004},{"_wcserror_s",3188},{"_wcsicmp",300},{"_wcsicmp_l",3155},{"_wcsicoll",300},{"_wcslwr",2914},{"_wcslwr_s",300},{"_wcsnicmp",305},
  {"_wcsnset",3194},{"_wcsrev",2914},{"_wcsset",3019},{"_wcstod_l",3162},{"_wcstoi64",3169},{"_wcstombs_l",3200},{"_wcstoui64",3169},{"_wcsupr",2914},
  {"_wcsupr_s",300},{"_wctime64",2914},{"_wdupenv_s",2932},{"_wfdopen",2947},{"_wfopen",3208},{"_wfopen_s",3213},{"_wfreopen",3219},{"_wfreopen_s",3225},
  {"_wfsopen",2989},{"_wfullpath",2837},{"_wgetcwd",3019},{"_wgetdcwd",3024},{"_wgetenv",2914},{"_wgetenv_s",3232},{"_wmkdir",2870},{"_wmktemp_s",300},
  {"_wopen",2888},{"_wputenv",2870},{"_wputenv_s",300},{"_wremove",2870},{"_wrename",300},{"_write",3098},{"_wrmdir",2870},{"_wsetlocale",2904},{"_wsopen",3140},
  {"_wsopen_s",3147},{"_wstat64",300},{"_wstat64i32",300},{"_wtof",3239},{"_wtoi",2870},{"_wtoi64",2849},{"_wtol",2870},{"_wtoll",2849},{"_wunlink",2870},
  {"abort",280},{"abs",2781},{"accept",1201},{"acos",2874},{"acosf",3243},{"acosh",2874},{"acoshf",3243},{"asctime",2914},{"asctime_s",305},{"asin",2874},
  {"asinf",3243},{"asinh",2874},{"asinhf",3243},{"atan",2874},{"atan2",2894},{"atan2f",2899},{"atanf",3243},{"atanh",2874},{"atanhf",3243},{"atexit",2909},
  {"atof",3239},{"atoi",2870},{"atol",2870},{"atoll",2849},{"bind",617},{"bsearch",3247},{"btowc",2781},{"calloc",2832},{"cbrt",2874},{"cbrtf",3243},
  {"ceil",2874},{"ceilf",3243},{"clearerr",3067},{"clearerr_s",2952},{"clock",291},{"closesocket",24},{"connect",617},{"copysign",2894},{"copysignf",2899},
  {"cos",2874},{"cosf",3243},{"cosh",2874},{"coshf",3243},{"div",3256},{"erf",2874},{"erfc",2874},{"erfcf",3243},{"erff",3243},{"exit",311},{"exp",2874},
  {"exp2",2874},{"exp2f",3243},{"expf",3243},{"expm1",2874},{"expm1f",3243},{"fabs",2874},{"fabsf",3243},{"fclose",2952},{"fdim",2894},{"feclearexcept",2781},
  {"fegetenv",2870},{"fegetround",291},{"feholdexcept",2870},{"feof",2952},{"ferror",2952},{"fesetenv",2870},{"fesetround",2781},{"fetestexcept",2781},
  {"fflush",2952},{"fgetc",2952},{"fgetpos",3261},{"fgets",3266},{"fgetwc",2952},{"fgetws",3266},{"floor",2874},{"floorf",3243},{"fma",3272},{"fmaf",3278},
  {"fmax",2894},{"fmaxf",2899},{"fmin",2894},{"fminf",2899},{"fmod",2894},{"fmodf",2899},{"fopen",3208},{"fopen_s",3213},{"fprintf",3284},{"fputc",2960},
  {"fputs",3290},{"fputwc",2960},{"fputws",3290},{"fread",2965},{"free",276},{"freeaddrinfo",3295},{"freopen",3219},{"freopen_s",3225},{"frexp",3300},
  {"frexpf",3305},{"fseek",2977},{"fsetpos",3261},{"ftell",2952},{"fwprintf",3310},{"fwrite",2965},{"getaddrinfo",3316},{"getc",2952},{"getchar",291},
  {"getenv",2914},{"getenv_s",3232},{"gethostbyname",454},{"gethostname",419},{"getpeername",485},{"getsockname",485},{"getsockopt",1734},{"getwc",2952},
  {"gmtime",2914},{"htonl",246},{"htons",246},{"hypot",2894},{"hypotf",2899},{"if_indextoname",1614},{"if_nametoindex",24},{"ilogb",2918},{"imaxabs",2823},
  {"inet_addr",24},{"inet_ntoa",983},{"inet_ntop",1673},{"inet_pton",641},{"ioctlsocket",1036},{"isalnum",2781},{"isalpha",2781},{"isblank",2781},
  {"iscntrl",2781},{"isdigit",2781},{"isgraph",2781},{"islower",2781},{"isprint",2781},{"ispunct",2781},{"isspace",2781},{"isupper",2781},{"iswalnum",2781},
  {"iswalpha",2781},{"iswcntrl",2781},{"iswctype",2878},{"iswdigit",2781},{"iswgraph",2781},{"iswlower",2781},{"iswprint",2781},{"iswpunct",2781},
  {"iswspace",2781},{"iswupper",2781},{"iswxdigit",2781},{"isxdigit",2781},{"labs",2781},{"ldexp",3116},{"ldexpf",3324},{"ldiv",3256},{"lgamma",2874},
  {"lgammaf",3243},{"lgammal",2874},{"listen",419},{"llabs",2823},{"llrint",3329},{"llrintf",3333},{"llround",3329},{"llroundf",3333},{"localeconv",1324},
  {"log",2874},{"log10",2874},{"log10f",3243},{"log1p",2874},{"log1pf",3243},{"log2",2874},{"log2f",3243},{"logb",2874},{"logf",3243},{"lrint",2918},
  {"lrintf",2943},{"lround",2918},{"lroundf",2943},{"lstrcatA",414},{"lstrcatW",414},{"lstrcmpA",28},{"lstrcmpW",28},{"lstrcmpiA",28},{"lstrcmpiW",28},
  {"lstrcpyA",414},{"lstrcpyW",414},{"lstrcpynA",1207},{"lstrcpynW",1207},{"lstrlenA",24},{"lstrlenW",24},{"malloc",2914},{"mblen",300},{"mbrlen",2837},
  {"mbrtowc",3337},{"mbsrtowcs",3344},{"mbstowcs",2837},{"mbstowcs_s",3351},{"mbtowc",305},{"memchr",3194},{"memcmp",305},{"memcpy",2837},{"memcpy_s",3181},
  {"memmove",2837},{"memmove_s",3181},{"memset",3194},{"modf",3300},{"modff",3305},{"nearbyint",2874},{"nearbyintf",3243},{"nextafter",2894},{"nextafterf",2899},
  {"nexttoward",2894},{"ntohl",246},{"ntohs",246},{"perror",276},{"pow",2894},{"powf",2899},{"printf",3359},{"putc",2960},{"putchar",2781},{"puts",2870},
  {"putwc",2960},{"qsort",3364},{"qsort_s",3372},{"raise",2781},{"rand",291},{"rand_s",2870},{"realloc",2832},{"recv",424},{"recvfrom",3381},{"remainder",2894},
  {"remainderf",2899},{"remove",2870},{"rename",300},{"rewind",3067},{"rint",2874},{"rintf",3243},{"round",2874},{"roundf",3243},{"scalbln",3116},{"scalbn",3116},
  {"scalbnf",3324},{"select",3390},{"send",424},{"sendto",2156},{"setbuf",3401},{"setlocale",2904},{"setsockopt",2107},{"setvbuf",3406},{"shutdown",419},
  {"signal",3413},{"sin",2874},{"sinf",3243},{"sinh",2874},{"sinhf",3243},{"sndPlaySoundA",419},{"sndPlaySoundW",419},{"snprintf",3126},{"socket",859},
  {"sprintf",3419},{"sprintf_s",3126},{"sqrt",2874},{"sqrtf",3243},{"srand",311},{"sscanf",3419},{"strcat",2832},{"strcat_s",305},{"strchr",3019},{"strcmp",300},
  {"strcoll",300},{"strcpy",2832},{"strcpy_s",305},{"strcspn",2832},{"strdup",2914},{"strerror",3004},{"strerror_s",3188},{"strftime",3337},{"strlen",2914},
  {"strncat",2837},{"strncat_s",3181},{"strncmp",305},{"strncpy",2837},{"strncpy_s",3181},{"strnlen",2832},{"strpbrk",2832},{"strrchr",3019},{"strspn",2832},
  {"strstr",2832},{"strtod",3425},{"strtof",3430},{"strtoimax",3169},{"strtok",2832},{"strtok_s",3435},{"strtol",3441},{"strtold",3425},{"strtoll",3169},
  {"strtoul",3441},{"strtoull",3169},{"strtoumax",3169},{"strxfrm",2837},{"swprintf",3133},{"swprintf_s",3133},{"swscanf",3447},{"system",2870},{"tan",2874},
  {"tanf",3243},{"tanh",2874},{"tanhf",3243},{"terminate",280},{"tgamma",2874},{"tgammaf",3243},{"time",2849},{"timeBeginPeriod",246},{"timeEndPeriod",246},
  {"timeGetDevCaps",419},{"timeGetTime",411},{"tmpfile",2778},{"tmpfile_s",3008},{"tolower",2781},{"toupper",2781},{"towlower",2781},{"towupper",2781},
  {"trunc",2874},{"truncf",3243},{"ungetc",2960},{"ungetwc",2960},{"vfprintf",3453},{"vfwprintf",3453},{"vprintf",300},{"vsnprintf",3181},{"vsprintf",305},
  {"vsscanf",305},{"vswprintf",3181},{"waveOutClose",24},{"waveOutGetDevCapsA",617},{"waveOutGetDevCapsW",617},{"waveOutGetErrorTextA",1318},
  {"waveOutGetErrorTextW",1318},{"waveOutGetID",28},{"waveOutGetNumDevs",411},{"waveOutGetPosition",617},{"waveOutGetVolume",28},{"waveOutMessage",239},
  {"waveOutOpen",3459},{"waveOutPause",24},{"waveOutPrepareHeader",3468},{"waveOutReset",24},{"waveOutRestart",24},{"waveOutSetVolume",419},
  {"waveOutUnprepareHeader",3468},{"waveOutWrite",3468},{"wcrtomb",3194},{"wcscat",2832},{"wcscat_s",305},{"wcschr",3019},{"wcscmp",300},{"wcscoll",300},
  {"wcscpy",2832},{"wcscpy_s",305},{"wcscspn",2832},{"wcsdup",2914},{"wcsftime",3337},{"wcslen",2914},{"wcsncat",2837},{"wcsncat_s",3181},{"wcsncmp",305},
  {"wcsncpy",2837},{"wcsncpy_s",3181},{"wcsnlen",2832},{"wcspbrk",2832},{"wcsrchr",3019},{"wcsrtombs",3344},{"wcsspn",2832},{"wcsstr",2832},{"wcstod",3425},
  {"wcstof",3430},{"wcstok",3435},{"wcstok_s",3435},{"wcstol",3441},{"wcstold",3425},{"wcstoll",3169},{"wcstombs",2837},{"wcstombs_s",3351},{"wcstoul",3441},
  {"wcstoull",3169},{"wcsxfrm",2837},{"wctob",2781},{"wctomb",2827},{"wmemchr",3194},{"wmemcmp",305},{"wmemcpy",2837},{"wmemcpy_s",3181},{"wmemmove",2837},
  {"wmemmove_s",3181},{"wmemset",3194},{"wprintf",3475},{"wsprintfA",3419},{"wsprintfW",3447},{"wvsprintfA",485},{"wvsprintfW",485},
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
  58,    /* 9: long (unsigned long *, struct _SecPkgInfoA **) */
  63,    /* 10: long (struct _SecHandle *, unsigned long, void *) */
  70,    /* 11: void (void *, void *, unsigned long, void **, long *) */
  78,    /* 12: long (char *, char *, unsigned long, void *, void *, void (*)(void *, void *, unsigned long, void **, long *) , void *, struct _SecHandle *, union _LARGE_INTEGER *) */
  92,    /* 13: long (struct _SecHandle *) */
  97,    /* 14: long (struct _SecHandle *, struct _SecHandle *, char *, unsigned long, unsigned long, unsigned long, struct _SecBufferDesc *, unsigned long, struct _SecHandle *, struct _SecBufferDesc *, unsigned long *, union _LARGE_INTEGER *) */
  117,    /* 15: long (struct _SecHandle *, struct _SecHandle *, struct _SecBufferDesc *, unsigned long, unsigned long, struct _SecHandle *, struct _SecBufferDesc *, unsigned long *, union _LARGE_INTEGER *) */
  134,    /* 16: long (struct _SecHandle *, struct _SecBufferDesc *) */
  141,    /* 17: long (struct _SecHandle *, unsigned long, struct _SecBufferDesc *, unsigned long) */
  150,    /* 18: long (struct _SecHandle *, struct _SecBufferDesc *, unsigned long, unsigned long *) */
  159,    /* 19: long (struct _SecHandle *, unsigned long, struct _SecBuffer *, void **) */
  168,    /* 20: long (char *, struct _SecBuffer *, void *, struct _SecHandle *) */
  177,    /* 21: long (struct _SecHandle *, char *, char *, unsigned long, void *, void (*)(void *, void *, unsigned long, void **, long *) , void *, union _LARGE_INTEGER *) */
  190,    /* 22: long (struct _SecHandle *, void **) */
  196,    /* 23: long (struct _SecHandle *, unsigned long, void *, unsigned long) */
  204,    /* 24: long (char *, char *, char *, char *, char *, unsigned char, unsigned long, struct _SecBufferDesc *) */
  216,    /* 25: void (struct tagHELPINFO *) */
  221,    /* 26: void (void *, struct _MIB_IPINTERFACE_ROW *, enum _MIB_NOTIFICATION_TYPE) */
  227,    /* 27: void (unsigned long, unsigned long, struct _OVERLAPPED *) */
  234,    /* 28: void (void *, unsigned char) */
  239,    /* 29: int (struct HWND__ *, unsigned int, long, long) */
  246,    /* 30: int (unsigned long) */
  250,    /* 31: void (struct HWND__ *, unsigned int, unsigned int, unsigned long) */
  257,    /* 32: void (void *, unsigned long, unsigned long) */
  263,    /* 33: void (unsigned long, unsigned long, struct _OVERLAPPED *, unsigned long) */
  271,    /* 34: int (struct _exception *) */
  276,    /* 35: void (void *) */
  280,    /* 36: void (void) */
  283,    /* 37: void (const unsigned short *, const unsigned short *, const unsigned short *, unsigned int, unsigned int) */
  291,    /* 38: int (void) */
  294,    /* 39: void (void *, unsigned long, void *) */
  300,    /* 40: int (const void *, const void *) */
  305,    /* 41: int (void *, const void *, const void *) */
  311,    /* 42: void (int) */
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
  {1,4,8,1},{0,0,0,8},{1,8,8,1},{0,0,0,8},{1,8,8,1},{0,0,0,4},{2,4,8,9},{2,8,16,10},{2,12,24,12},{2,16,32,13},{1,20,40,1},{2,24,48,14},
  {2,28,56,15},{2,32,64,16},{2,36,72,13},{2,40,80,16},{2,44,88,10},{2,48,96,13},{2,52,104,13},{2,56,112,17},{2,60,120,18},{2,64,128,3},{2,68,136,9},{1,72,144,1},
  {1,76,152,1},{2,80,160,19},{2,84,168,20},{2,88,176,21},{1,92,184,1},{2,96,192,22},{2,100,200,17},{2,104,208,18},{2,108,216,23},{2,112,224,23},{2,116,232,24},{2,120,240,23},
  {2,124,248,23},{0,0,0,4},{2,4,8,9},{2,8,16,10},{2,12,24,12},{2,16,32,13},{1,20,40,1},{2,24,48,14},{2,28,56,15},{2,32,64,16},{2,36,72,13},{2,40,80,16},
  {2,44,88,10},{2,48,96,13},{2,52,104,13},{2,56,112,17},{2,60,120,18},{2,64,128,3},{2,68,136,9},{1,72,144,1},{1,76,152,1},{2,80,160,19},{2,84,168,20},{2,88,176,21},
  {1,92,184,1},{2,96,192,22},{2,100,200,17},{2,104,208,18},{2,108,216,23},{2,112,224,23},{2,116,232,24},{2,120,240,23},{2,124,248,23},{1,0,0,1},{1,0,0,1},{3,0,0,4},
  {0,4,4,4},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{1,28,48,1},{1,32,56,1},{1,36,64,1},{3,0,0,4},{0,4,4,8},{1,12,16,1},
  {1,16,24,1},{0,20,32,8},{3,0,0,4},{1,4,8,1},{1,8,16,1},{1,12,24,1},{1,16,32,1},{0,20,40,4},{1,24,48,1},{1,28,56,1},{2,32,64,25},{0,36,72,4},
  {1,0,0,1},{0,4,8,12},{1,0,0,1},{1,4,8,1},{1,0,0,1},{1,4,8,1},{3,0,0,4},{0,4,4,8},{1,12,16,1},{0,16,24,280},{3,0,0,4},{0,4,4,8},
  {1,12,16,1},{0,16,24,540},{0,0,0,8},{1,8,8,1},{1,12,16,1},{0,16,24,4},{1,20,32,15},{0,0,0,4},{1,4,8,1},{3,0,0,4},{1,4,8,1},{0,8,16,24},
  {1,32,40,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,4},{2,20,40,29},{1,24,48,1},{0,28,56,4},{1,0,0,1},{1,4,8,1},{1,8,16,1},
  {1,12,24,1},{0,16,32,4},{2,20,40,29},{1,24,48,1},{0,28,56,4},{1,0,0,1},{0,4,8,4},{1,8,16,1},{1,12,24,1},{0,16,32,2},{0,18,36,4},{1,22,40,1},
  {1,26,48,1},{1,0,0,1},{0,4,8,4},{1,8,16,1},{1,12,24,1},{0,16,32,2},{0,18,36,4},{1,22,40,1},{1,26,48,1},{1,0,0,1},{0,4,8,348},{1,0,0,1},
  {0,4,8,688},{3,0,0,4},{1,4,8,1},{0,8,16,528},{0,0,0,12},{1,12,16,1},{0,16,24,12},{1,28,40,1},{0,0,0,12},{1,12,16,1},{0,16,24,12},{1,28,40,1},
  {3,0,0,4},{0,4,4,12},{1,16,16,1},{0,20,24,4},{1,24,32,1},{0,0,0,8},{1,8,8,1},{0,12,16,8},{1,20,24,1},{3,0,0,4},{0,4,4,20},{1,24,24,1},
  {3,0,0,4},{0,4,4,20},{1,24,24,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},{1,24,40,1},{0,28,48,4},{1,32,56,1},
  {1,36,64,1},{1,40,72,1},{1,44,80,1},{0,48,88,4},{1,52,96,1},{1,56,104,1},{3,0,0,4},{0,4,4,4},{1,8,8,1},{1,12,16,1},{1,16,24,1},{1,20,32,1},
  {1,24,40,1},{0,28,48,4},{1,32,56,1},{1,36,64,1},{1,40,72,1},{1,44,80,1},{0,48,88,4},{1,52,96,1},{1,56,104,1},{3,0,0,4},{1,4,8,1},{0,8,16,12},
  {1,20,32,1},{0,24,40,480},{1,504,520,1},{3,0,0,4},{1,4,8,1},{0,8,16,20},{3,0,0,4},{1,4,8,1},{0,8,16,12},{1,20,32,1},{0,24,40,928},{1,952,968,1},
  {3,0,0,4},{0,4,4,4},{1,8,8,1},{0,12,16,4},{0,0,0,8},{1,8,8,1},{1,12,16,1},{0,0,0,16},{1,0,0,1},{1,4,8,1},{0,8,16,4},{1,12,24,1},
  {0,16,32,12},{0,0,0,4},{0,4,16,386},{0,390,4,4},{1,396,8,1},{0,0,0,4},{1,4,8,64},{0,0,0,4},{1,4,8,1},{0,8,16,24},{1,0,0,1},{1,4,8,1},
  {1,0,0,1},{1,4,8,1},{1,8,16,1},{0,0,0,16},{1,16,16,1},{1,20,24,1},{1,24,32,1},{1,28,40,1},{1,0,0,1},{1,4,8,1},{0,8,16,4},{1,12,24,1},
  {1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{1,16,32,1},{1,20,40,1},{1,24,48,1},{1,28,56,1},{1,32,64,1},{1,36,72,1},{0,40,80,8},{1,48,88,1},
  {1,52,96,1},{1,56,104,1},{1,60,112,1},{1,64,120,1},{1,68,128,1},{1,72,136,1},{1,76,144,1},{1,0,0,1},{0,4,8,8},{1,12,16,1},{0,16,24,8},{1,24,32,1},
  {1,28,40,1},{1,0,0,1},{1,4,8,1},{1,8,16,1},{1,12,24,1},{0,16,32,20},{1,36,56,1},{1,40,64,1},{0,44,72,4},{1,0,0,1},{1,4,8,1},{0,8,16,20},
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
  {8,16,248,2},    /* 38: struct ip_option_information */
  {4,8,250,1},    /* 39: struct _RTL_RUN_ONCE */
  {8,16,251,2},    /* 40: struct _SecHandle */
  {12,16,253,2},    /* 41: struct _SecBufferDesc */
  {12,16,255,2},    /* 42: struct _SecBuffer */
  {128,256,257,32},    /* 43: struct _SECURITY_FUNCTION_TABLE_A */
  {128,256,289,32},    /* 44: struct _SECURITY_FUNCTION_TABLE_W */
  {4,8,321,1},    /* 45: struct _RTL_CONDITION_VARIABLE */
  {4,16,322,1},    /* 46: struct _SINGLE_LIST_ENTRY */
  {40,72,323,10},    /* 47: struct _PROCESS_MEMORY_COUNTERS */
  {28,40,333,5},    /* 48: struct tagHELPINFO */
  {40,80,338,10},    /* 49: struct tagMSGBOXPARAMSW */
  {16,24,348,2},    /* 50: struct _KEY_VALUE_ENTRY */
  {8,16,350,2},    /* 51: struct _IO_STATUS_BLOCK */
  {8,16,352,2},    /* 52: struct _WIN32_MEMORY_RANGE_ENTRY */
  {296,304,354,4},    /* 53: struct tagPROCESSENTRY32 */
  {556,568,358,4},    /* 54: struct tagPROCESSENTRY32W */
  {80,152,362,5},    /* 55: struct _EXCEPTION_RECORD */
  {8,16,367,2},    /* 56: struct _UNICODE_STRING */
  {36,48,369,4},    /* 57: struct _AppBarData */
  {32,64,373,8},    /* 58: struct _browseinfoA */
  {32,64,381,8},    /* 59: struct _browseinfoW */
  {30,56,389,8},    /* 60: struct _SHFILEOPSTRUCTA */
  {30,56,397,8},    /* 61: struct _SHFILEOPSTRUCTW */
  {352,360,405,2},    /* 62: struct _SHFILEINFOA */
  {692,696,407,2},    /* 63: struct _SHFILEINFOW */
  {536,544,409,3},    /* 64: struct _SHSTOCKICONINFO */
  {32,48,412,4},    /* 65: struct _EXPLICIT_ACCESS_A */
  {32,48,416,4},    /* 66: struct _EXPLICIT_ACCESS_W */
  {28,40,420,5},    /* 67: struct tagMENUINFO */
  {24,32,425,4},    /* 68: struct _REASON_CONTEXT */
  {28,32,429,3},    /* 69: struct _SP_DEVINFO_DATA */
  {28,32,432,3},    /* 70: struct _SP_DEVICE_INTERFACE_DATA */
  {60,112,435,15},    /* 71: struct _SHELLEXECUTEINFOA */
  {60,112,450,15},    /* 72: struct _SHELLEXECUTEINFOW */
  {508,528,465,6},    /* 73: struct _NOTIFYICONDATAA */
  {28,40,471,3},    /* 74: struct _NOTIFYICONIDENTIFIER */
  {956,976,474,6},    /* 75: struct _NOTIFYICONDATAW */
  {16,24,480,4},    /* 76: struct tagTRACKMOUSEEVENT */
  {16,24,484,3},    /* 77: struct tagVARIANT */
  {16,16,487,1},    /* 78: struct MEM_EXTENDED_PARAMETER */
  {28,48,488,5},    /* 79: struct _MEMORY_BASIC_INFORMATION */
  {400,408,493,4},    /* 80: struct WSAData */
  {260,520,497,2},    /* 81: struct fd_set */
  {32,40,499,3},    /* 82: struct _exception */
  {8,16,502,2},    /* 83: struct localeinfo_struct */
  {12,24,504,3},    /* 84: struct _onexit_table_t */
  {32,48,507,5},    /* 85: struct addrinfo */
  {16,32,512,4},    /* 86: struct hostent */
  {80,152,516,19},    /* 87: struct lconv */
  {32,48,535,6},    /* 88: struct wavehdr_tag */
  {48,80,541,8},    /* 89: struct tagCREATESTRUCTW */
  {28,40,549,3},    /* 90: struct tagWINDOWPOS */
  {52,56,552,2},    /* 91: struct tagNCCALCSIZE_PARAMS */
  {48,64,554,5},    /* 92: struct tagDRAWITEMSTRUCT */
  {24,32,559,2},    /* 93: struct tagMEASUREITEMSTRUCT */
  {20,32,561,3},    /* 94: struct tagDELETEITEMSTRUCT */
  {32,56,564,7},    /* 95: struct tagCOMPAREITEMSTRUCT */
  {12,24,571,3},    /* 96: struct tagCOPYDATASTRUCT */
  {12,24,574,3},    /* 97: struct tagNMHDR */
  {36,56,577,5},    /* 98: struct tagMDICREATESTRUCTW */
};
enum {WS_RTL_SRWLOCK=0,WS_EXCEPTION_POINTERS=1,WS_tagPAINTSTRUCT=2,WS_TRUSTEE_W=3,WS_TRUSTEE_A=4,WS_OVERLAPPED=5,WS_tagCHOOSECOLORA=6,WS_tagCHOOSEFONTA=7,WS_COSERVERINFO=8,WS_tagMULTI_QI=9,WS_tagSOLE_AUTHENTICATION_SERVICE=10,WS_tagBITMAP=11,WS_tagLOGBRUSH=12,WS_SECURITY_ATTRIBUTES=13,WS_ICONINFO=14,WS_STARTUPINFOA=15,WS_PROCESS_INFORMATION=16,WS_STARTUPINFOW=17,WS_SID_AND_ATTRIBUTES=18,WS_RTL_CRITICAL_SECTION=19,WS_tagMSG=20,WS_FLASHWINFO=21,WS_addrinfoW=22,WS_IP_ADAPTER_ADDRESSES_LH=23,WS_tagGCP_RESULTSW=24,WS_tagWNDCLASSA=25,WS_tagWNDCLASSEXA=26,WS_tagWNDCLASSEXW=27,WS_tagWNDCLASSW=28,WS_SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX=29,WS_tagMENUITEMINFOA=30,WS_tagMENUITEMINFOW=31,WS_SYSTEM_INFO=32,WS_tagOFNA=33,WS_tagOFNW=34,WS_OUTLINETEXTMETRICA=35,WS_OVERLAPPED_ENTRY=36,WS_MEMORYSTATUS=37,WS_ip_option_information=38,WS_RTL_RUN_ONCE=39,WS_SecHandle=40,WS_SecBufferDesc=41,WS_SecBuffer=42,WS_SECURITY_FUNCTION_TABLE_A=43,WS_SECURITY_FUNCTION_TABLE_W=44,WS_RTL_CONDITION_VARIABLE=45,WS_SINGLE_LIST_ENTRY=46,WS_PROCESS_MEMORY_COUNTERS=47,WS_tagHELPINFO=48,WS_tagMSGBOXPARAMSW=49,WS_KEY_VALUE_ENTRY=50,WS_IO_STATUS_BLOCK=51,WS_WIN32_MEMORY_RANGE_ENTRY=52,WS_tagPROCESSENTRY32=53,WS_tagPROCESSENTRY32W=54,WS_EXCEPTION_RECORD=55,WS_UNICODE_STRING=56,WS_AppBarData=57,WS_browseinfoA=58,WS_browseinfoW=59,WS_SHFILEOPSTRUCTA=60,WS_SHFILEOPSTRUCTW=61,WS_SHFILEINFOA=62,WS_SHFILEINFOW=63,WS_SHSTOCKICONINFO=64,WS_EXPLICIT_ACCESS_A=65,WS_EXPLICIT_ACCESS_W=66,WS_tagMENUINFO=67,WS_REASON_CONTEXT=68,WS_SP_DEVINFO_DATA=69,WS_SP_DEVICE_INTERFACE_DATA=70,WS_SHELLEXECUTEINFOA=71,WS_SHELLEXECUTEINFOW=72,WS_NOTIFYICONDATAA=73,WS_NOTIFYICONIDENTIFIER=74,WS_NOTIFYICONDATAW=75,WS_tagTRACKMOUSEEVENT=76,WS_tagVARIANT=77,WS_MEM_EXTENDED_PARAMETER=78,WS_MEMORY_BASIC_INFORMATION=79,WS_WSAData=80,WS_fd_set=81,WS_exception=82,WS_localeinfo_struct=83,WS_onexit_table_t=84,WS_addrinfo=85,WS_hostent=86,WS_lconv=87,WS_wavehdr_tag=88,WS_tagCREATESTRUCTW=89,WS_tagWINDOWPOS=90,WS_tagNCCALCSIZE_PARAMS=91,WS_tagDRAWITEMSTRUCT=92,WS_tagMEASUREITEMSTRUCT=93,WS_tagDELETEITEMSTRUCT=94,WS_tagCOMPAREITEMSTRUCT=95,WS_tagCOPYDATASTRUCT=96,WS_tagNMHDR=97,WS_tagMDICREATESTRUCTW=98};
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
   "ImageList_EndDrag ImmCreateContext InSendMessage InitDManipHook InitNetworkAddressControl InternetClearAllPerSiteCookieDecisions IsAppThemed IsCompositionActive "
   "IsInternetESCEnabled IsMouseInPointerEnabled IsOneCoreTransformMode IsProcess16Bit IsProcessDPIAware IsProcessRestricted IsProfilesEnabled IsPwrHibernateAllowed "
   "IsPwrShutdownAllowed IsPwrSuspendAllowed IsQueueAttached IsSETEnabled IsSystemResumeAutomatic IsThemeActive IsTimeZoneRedirectionEnabled IsUserAdmin IsWow64Message "
   "LoadAppInitDlls LoadLocalFonts LoadRemoteFonts LoadUrlCacheContent LockWorkStation LpkGetEditControl LpkPresent LsaConfigureAutoLogonCredentials MITGetCursorUpdateHandle "
   "MLFreeLibrary ModerncoreGdiInit MyFree NetpDbgPrint NetpLocalTimeZoneOffset NetpReleasePrivilege NetpUpgradePreNT5JoinInfo NlsGetCacheUpdateCount OACleanup OaBuildVersion "
   "OaEnablePerUserTLibRegistration OleBuildVersion OleFlushClipboard OpenProfileUserMapping OpenState PerfClose PowerApplyPowerRequestOverride PowerCleanupOverrides "
   "PowerCustomizePlatformPowerSettings PowerDeterminePlatformRole PowerInternalRestoreDefaultPowerSchemes PowerReapplyActiveScheme PowerReplaceDefaultPowerSchemes "
   "PowerRestoreDefaultPowerSchemes ProcessIdleTasks QueryBSDRWindow QueryFontAssocStatus RegDisablePredefinedCache RegDisablePredefinedCacheEx RegisterDManipHook "
   "ReleaseDwmHitTestWaiters ResetUrlmonLanguageData RsopLoggingEnabled SHFlushSFCache SHGetCurColorRes SHLoadNonloadedIconOverlayIdentifiers SHReleaseThreadRef "
   "SHUpdateRecycleBinIcon ScriptApplyDigitSubstitution ScriptBreak ScriptCPtoX ScriptGetCMap ScriptGetFontProperties ScriptGetLogicalWidths ScriptGetProperties ScriptItemize "
   "ScriptShape ScriptTextOut ScriptXtoCP SeciFreeCallContext SetFileApisToANSI SetFileApisToOEM SetLastConsoleEventActive SetProcessDPIAware SetupCancelTemporarySourceList "
   "SetupCloseLog SetupDiApplyPowerScheme SetupGetNonInteractiveMode SetupGetThreadLogToken SetupOpenFileQueue SetupOpenMasterInf SetupWriteTextLog SetupWriteTextLogError "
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
   "WSACloseEvent WSAInstallServiceClassA WSAInstallServiceClassW WSALookupServiceEnd WSARemoveServiceClass WSAResetEvent WSASetBlockingHook WSASetEvent "
   "WSAUnadvertiseProvider WSApSetPostRoutine WSCUnInstallNameSpace WTSCloseServer WTSFreeMemory WTSOpenServerA WTSOpenServerW WTSStopRemoteControlSession "
   "WTSUnRegisterSessionNotification WTSVirtualChannelClose WTSVirtualChannelPurgeInput WTSVirtualChannelPurgeOutput WahCloseApcHelper WahCloseHandleHelper "
   "WahCloseNotificationHandleHelper WahCreateHandleContextTable WahDestroyHandleContextTable WahNotifyAllProcesses WahOpenApcHelper WahOpenHandleHelper "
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
   "waveInUnprepareHeader "},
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
   "ImageList_Copy ImmCallImeConsoleIME ImmProcessKey InitializeEnclave InitializePointerDeviceInjection InitiateShutdownA InitiateShutdownW InitiateSystemShutdownA "
   "InitiateSystemShutdownW InputSpaceRegionFromPoint InstallPrinterDriverFromPackageA InstallPrinterDriverFromPackageW InternetCombineUrlA InternetCombineUrlW InternetDial "
   "InternetDialA InternetDialW InternetErrorDlg InternetGetCookieEx2 InternetSetCookieEx2 InternetSetCookieExA InternetSetCookieExW InternetSetFilePointer "
   "InternetSetOptionExA InternetSetOptionExW IsCalendarLeapDay IsNLSDefinedString K32EnumProcessModulesEx LoadIconWithScaleDown LoadRegTypeLib LoadStringBaseExW "
   "LookupPrivilegeDisplayNameA LookupPrivilegeDisplayNameW LpkUseGDIWidthCache LsaCreateTrustedDomainEx LsaEnumerateAccounts LsaEnumeratePrivileges "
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

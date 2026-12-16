Lib kernel32.dll,\
	QueryPerformanceCounter,\
	QueryPerformanceFrequency,\
	ExitProcess,\
	Sleep

declare BOOL,\
QueryPerformanceCounter,\
  	[out],ptr(LARGE_INTEGER),lpPerformanceCount

declare BOOL,\
QueryPerformanceFrequency,\
  	[out],ptr(LARGE_INTEGER),lpFrequency

declare VOID,\
Sleep,\
  	[in],DWORD,dwMilliseconds

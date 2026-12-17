Lib kernel32.dll,\
	QueryPerformanceCounter,\
	QueryPerformanceFrequency,\
	ExitProcess,\
	Sleep,\
	VirtualAlloc

declare BOOL,\
QueryPerformanceCounter,\
  	[out],ptr(LARGE_INTEGER),lpPerformanceCount

declare BOOL,\
QueryPerformanceFrequency,\
  	[out],ptr(LARGE_INTEGER),lpFrequency

declare VOID,\
Sleep,\
  	[in],DWORD,dwMilliseconds

aliases UINT32,\
	SIZE_T

declare LPVOID,\
VirtualAlloc,\
  	[in  optional],LPVOID, lpAddress,\
  	[in]          ,SIZE_T, dwSize,\
  	[in]          ,DWORD,  flAllocationType,\
  	[in]          ,DWORD,  flProtect

%define  PAGE_NOACCESS           0x01    
%define  PAGE_READONLY           0x02    
%define  PAGE_READWRITE          0x04    
%define  PAGE_WRITECOPY          0x08    
%define  PAGE_EXECUTE            0x10    
%define  PAGE_EXECUTE_READ       0x20    
%define  PAGE_EXECUTE_READWRITE  0x40    
%define  PAGE_EXECUTE_WRITECOPY  0x80    
%define  PAGE_GUARD             0x100    
%define  PAGE_NOCACHE           0x200    
%define  PAGE_WRITECOMBINE      0x400    
%define  PAGE_GRAPHICS_NOACCESS           0x0800    
%define  PAGE_GRAPHICS_READONLY           0x1000    
%define  PAGE_GRAPHICS_READWRITE          0x2000    
%define  PAGE_GRAPHICS_EXECUTE            0x4000    
%define  PAGE_GRAPHICS_EXECUTE_READ       0x8000    
%define  PAGE_GRAPHICS_EXECUTE_READWRITE 0x10000    
%define  PAGE_GRAPHICS_COHERENT          0x20000    
%define  PAGE_GRAPHICS_NOCACHE           0x40000    
%define  PAGE_ENCLAVE_THREAD_CONTROL 0x80000000  
%define  PAGE_REVERT_TO_FILE_MAP     0x80000000  
%define  PAGE_TARGETS_NO_UPDATE      0x40000000  
%define  PAGE_TARGETS_INVALID        0x40000000  
%define  PAGE_ENCLAVE_UNVALIDATED    0x20000000  
%define  PAGE_ENCLAVE_MASK           0x10000000  
%define  PAGE_ENCLAVE_DECOMMIT       (PAGE_ENCLAVE_MASK | 0) 
%define  PAGE_ENCLAVE_SS_FIRST       (PAGE_ENCLAVE_MASK | 1) 
%define  PAGE_ENCLAVE_SS_REST        (PAGE_ENCLAVE_MASK | 2) 
%define  MEM_COMMIT                      0x00001000  
%define  MEM_RESERVE                     0x00002000  
%define  MEM_REPLACE_PLACEHOLDER         0x00004000  
%define  MEM_RESERVE_PLACEHOLDER         0x00040000  
%define  MEM_RESET                       0x00080000  
%define  MEM_TOP_DOWN                    0x00100000  
%define  MEM_WRITE_WATCH                 0x00200000  
%define  MEM_PHYSICAL                    0x00400000  
%define  MEM_ROTATE                      0x00800000  
%define  MEM_DIFFERENT_IMAGE_BASE_OK     0x00800000  
%define  MEM_RESET_UNDO                  0x01000000  
%define  MEM_LARGE_PAGES                 0x20000000  
%define  MEM_4MB_PAGES                   0x80000000  
%define  MEM_64K_PAGES                   (MEM_LARGE_PAGES | MEM_PHYSICAL)  
%define  MEM_UNMAP_WITH_TRANSIENT_BOOST  0x00000001  
%define  MEM_COALESCE_PLACEHOLDERS       0x00000001  
%define  MEM_PRESERVE_PLACEHOLDER        0x00000002  
%define  MEM_DECOMMIT                    0x00004000  
%define  MEM_RELEASE                     0x00008000  
%define  MEM_FREE                        0x00010000  
%define  MEM_EXTENDED_PARAMETER_GRAPHICS                 0x00000001  
%define  MEM_EXTENDED_PARAMETER_NONPAGED                 0x00000002  
%define  MEM_EXTENDED_PARAMETER_ZERO_PAGES_OPTIONAL      0x00000004  
%define  MEM_EXTENDED_PARAMETER_NONPAGED_LARGE           0x00000008  
%define  MEM_EXTENDED_PARAMETER_NONPAGED_HUGE            0x00000010  
%define  MEM_EXTENDED_PARAMETER_SOFT_FAULT_PAGES         0x00000020  
%define  MEM_EXTENDED_PARAMETER_EC_CODE                  0x00000040  

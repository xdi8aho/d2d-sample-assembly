%macro aliases 1-*
    %xdefine %%var %1
    %rep %0-1
        %rotate 1
        %xdefine %1 %%var
    %endrep
%endmacro

%macro UINT8 0-1
	%if %0=0
		%00:
	%else
		%1:
	%endif
    RESB 1
%endmacro

%macro UINT16 0-1
		alignb 2
	%if %0=0
		%00:
	%else
		%1:
	%endif
    RESB 2
%endmacro

%macro UINT32 0-1
		alignb 4
	%if %0=0
		%00:
	%else
		%1:
	%endif
    RESB 4
%endmacro

%macro UINT64 0-1
		alignb 8
	%if %0=0
		%00:
	%else
		%1:
	%endif
    RESB 8
%endmacro

%macro POINTER 0-1
		alignb 8
	%if %0=0
		%00:
	%else
		%1:
	%endif
    RESB 8
%endmacro

aliases POINTER,\
	ptr(x)

aliases UINT8,\
	INT8,CHAR8,BYTE

aliases UINT16,\
	INT16,CHAR16,WORD

aliases UINT32,\
	INT,UINT,INT32,int,uint,FLOAT,DWORD,float

aliases UINT64,\
	INTN,UINTN,INT64,DOUBLE,QWORD,BOOL,LRESULT,dptr(x),double

%define LPCSTR 	ptr(const char)
%define LPSTR  	ptr(char)
%define LPCWSTR ptr(const wchar_t)
%define LPWSTR 	ptr(wchar_t)
%define LPCTSTR ptr(const TCHAR)
%define LPTSTR 	ptr(TCHAR)
%define LPVOID	ptr(void)
%define LPCVOID ptr(const void)
%define LPBOOL	ptr(BOOL)
%define LPWORD  ptr(WORD)
%define LPINT 	ptr(INT)
%define LPUINT	ptr(UINT)
%define LPDWORD	ptr(DWORD)

%define align(x,a) (x+a-1)/a*a

%macro enum 0-*
	%assign %%i 0
	%rep %0
		%ifidn %1,0
		%else
			%ifnum %1
				%assign %%i %1
				%xdefine %{-1:-1} %%i
			%else
				%xdefine %1 %%i
			%endif
		%endif
		%assign %%i %%i+1
		%rotate 1
	%endrep
%endmacro

%macro EFI_GUID 12
%1:
dd %2
dw %3,%4
db %5,%6,%7,%8,%9,%10,%11,%12
%endmacro


%macro clr 1
	%define %%is64reg %find(%1,rax,rcx,rdx,rbx,rsp,rbp,rsi,rdi)
	%if %find(%1,	rax,	rcx,	rdx,	rbx,	rsp,	rbp,	rsi,	rdi,\
					r8, 	r9, 	r10,	r11,	r12,	r13,	r14,	r15,\
					eax,	ecx,	edx,	ebx,	esp,	ebp,	esi,	edi,\
					r8d,	r9d,	r10d,	r11d,	r12d,	r13d,	r14d,	r15d,\
					ax, 	cx, 	dx, 	bx, 	sp,		bp,		si,		di,\
					r8w,	r9w,	r10w,	r11w,	r12w,	r13w,	r14w,	r15w)=0
		%define %%isymmreg %find(%1,ymm0,	ymm1,	ymm2,	ymm3,	ymm4,	ymm5,	ymm6,	ymm7,\
									ymm8,	ymm9,	ymm10,	ymm11,	ymm12,	ymm13,	ymm14,	ymm15,\
									ymm16,	ymm17,	ymm18,	ymm19,	ymm20,	ymm21,	ymm22,	ymm23,\
									ymm24,	ymm25,	ymm26,	ymm27,	ymm28,	ymm29,	ymm30,	ymm31)
		%define %%isxmmreg %find(%1,xmm0,	xmm1,	xmm2,	xmm3,	xmm4,	xmm5,	xmm6,	xmm7,\
									xmm8,	xmm9,	xmm10,	xmm11,	xmm12,	xmm13,	xmm14,	xmm15,\
									xmm16,	xmm17,	xmm18,	xmm19,	xmm20,	xmm21,	xmm22,	xmm23,\
									xmm24,	xmm25,	xmm26,	xmm27,	xmm28,	xmm29,	xmm30,	xmm31)
		%if %%isymmreg=0
			%if %%isxmmreg=0
				%ifdef nought
					mov %1,nought
				%else
					mov %1,0
				%endif
			%else
				vpxor %1,%1
			%endif
		%else
			vpxor %sel(%%isymmreg,	xmm0,	xmm1,	xmm2,	xmm3,	xmm4,	xmm5,	xmm6,	xmm7,\
									xmm8,	xmm9,	xmm10,	xmm11,	xmm12,	xmm13,	xmm14,	xmm15,\
									xmm16,	xmm17,	xmm18,	xmm19,	xmm20,	xmm21,	xmm22,	xmm23,\
									xmm24,	xmm25,	xmm26,	xmm27,	xmm28,	xmm29,	xmm30,	xmm31),\
				%sel(%%isymmreg,	xmm0,	xmm1,	xmm2,	xmm3,	xmm4,	xmm5,	xmm6,	xmm7,\
									xmm8,	xmm9,	xmm10,	xmm11,	xmm12,	xmm13,	xmm14,	xmm15,\
									xmm16,	xmm17,	xmm18,	xmm19,	xmm20,	xmm21,	xmm22,	xmm23,\
									xmm24,	xmm25,	xmm26,	xmm27,	xmm28,	xmm29,	xmm30,	xmm31)
		%endif
	%elif %%is64reg=0
		xor %1,%1
	%else
		xor %sel(%%is64reg,eax,ecx,edx,ebx,esp,ebp,esi,edi),%sel(%%is64reg,eax,ecx,edx,ebx,esp,ebp,esi,edi)
	%endif
	%xdefine nought %1
%endmacro

%macro enter 0
push rbp
mov rbp,rsp
%endmacro

%macro alignsp 0
and rsp,-0x10
%endmacro

%macro reserve 1
sub rsp,8*(%1)
%endmacro

%macro release 1
add rsp,8*(%1)
%endmacro

%macro pushmulti 0-*
%push
%xdefine pushed_registers_number %0
%assign %%i 1
%rep %0
  push %1
  %xdefine pushed_register%[%%i] %1
  %assign %%i %%i+1
  %rotate 1
%endrep
%endmacro

%macro popall 0
%assign %%i pushed_registers_number
%rep pushed_registers_number
  pop pushed_register%[%%i]
  %assign %%i %%i-1
%endrep
%pop
%endmacro
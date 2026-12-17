%include "fund-of-mental/PEStruc.inc"
%include "system/basicinteraction.inc"
%include "system/com.inc"
%include "shell/user32.inc"
%include "directx/d2d.inc"
%include "audiodev/xaudio.inc"

dos_stub
PEStruct_header IMAGE_SUBSYSTEM_WINDOWS_GUI,\
2026,1,13,5,20,20,\
13,15,\
13,15,\
6,0

struc window_position
	int .width
	int .height
	int .x
	int .y
endstruc

struc runtime_data_base
	POINTER .windproc
	int 	.maxmessage
	int		.runtime_attributes
	POINTER .ID2D1Factory
	POINTER .ID2D1RenderTarget
	POINTER .hwnd
	.window_position resb window_position_size
	POINTER .pBrush
	POINTER .ppXAudio2
	POINTER .IXAudio2MasteringVoice
	POINTER .ppSourceVoice
	.XAUDIO2_BUFFER resb XAUDIO2_BUFFER_size
endstruc

enter

lea rsi,[data_section+runtime_data_base.window_position]
%xdefine runtime_data rsi-runtime_data_base.window_position+runtime_data_base.%+

invoke CoInitializeEx,\
	pvReserved,NULL,\
	dwCoInit,COINIT_MULTITHREADED,\
	shadow

%define XAUDIO2_BUFFER runtime_data XAUDIO2_BUFFER+XAUDIO2_BUFFER.%+

invoke VirtualAlloc,\
	lpAddress,NULL,\
	dwSize,0x100000,\
	flAllocationType,MEM_COMMIT | MEM_RESERVE,\
	flProtect,PAGE_READWRITE

mov [XAUDIO2_BUFFER pAudioData],VirtualAlloc.rv

mov [rsi+window_position.x],dword 256
mov [rsi+window_position.y],dword 256
mov [rsi+window_position.width],dword 1024
mov [rsi+window_position.height],dword 1024

;invoke GetSystemMetrics,\
;	nIndex,SM_CXSCREEN,\
;	shadow
;mov [rsi+window_position.width],GetSystemMetrics.rv

;invoke GetSystemMetrics,\
;	nIndex,SM_CYSCREEN,shadow
;mov [rsi+window_position.height],GetSystemMetrics.rv

lea rax,[rel jumptable_default]

mov [runtime_data windproc],rax
mov [runtime_data maxmessage],3
lea rcx,[rel window_class_name]
call create_window_primary
%define runtime_data rsi-runtime_data_base.pBrush+runtime_data_base.%+
mov [runtime_data hwnd],CreateWindowExA.rv


clr xmm0
vmovdqu [rbp-0x20],ymm0
mov eax,__float32__(96.0)
mov [rbp-0x20+D2D1_RENDER_TARGET_PROPERTIES.dpiX],eax
mov [rbp-0x20+D2D1_RENDER_TARGET_PROPERTIES.dpiY],eax


invoke D2D1CreateFactory,\
	factoryType,D2D1_FACTORY_TYPE_SINGLE_THREADED,\
	riid,[rel IID_ID2D1Factory],\
	pFactoryOptions,NULL,\
	ppIFactory,[runtime_data ID2D1Factory],\
	shadow


mov [runtime_data window_position+window_position.x],dword D2D1_PRESENT_OPTIONS_IMMEDIATELY
comcall [runtime_data ID2D1Factory],\
	ID2D1Factory,CreateHwndRenderTarget,\
	hwndRenderTarget,[runtime_data ID2D1RenderTarget],\
	hwndRenderTargetProperties,[runtime_data hwnd],\
	renderTargetProperties,[rbp-0x20]


comcall [runtime_data ID2D1RenderTarget],\
	ID2D1RenderTarget,CreateSolidColorBrush,\
	solidColorBrush,[runtime_data pBrush],\
	color,[rel clearColor],\
	brushProperties,NULL

invoke XAudio2Create,\
	ppXAudio2,[runtime_data ppXAudio2],\
	Flags,0,\
	XAudio2Processor,XAUDIO2_DEFAULT_PROCESSOR

clr CreateMasteringVoice.InputChannels; XAUDIO2_DEFAULT_CHANNELS
clr CreateMasteringVoice.InputSampleRate; XAUDIO2_DEFAULT_SAMPLERATE
mov CreateMasteringVoice.szDeviceId,rax
mov CreateMasteringVoice.pEffectChain,rax


comcall [runtime_data ppXAudio2],\
	IXAudio2,CreateMasteringVoice,\
	ppMasteringVoice,[runtime_data IXAudio2MasteringVoice],\
	StreamCategory,AudioCategory_GameEffects

mov CreateSourceVoice.pEffectChain,rax

comcall [runtime_data ppXAudio2],\
	IXAudio2,CreateSourceVoice,\
	ppSourceVoice,[runtime_data ppSourceVoice],\
	pSourceFormat,[rel wave_format],\
	Flags,0,\
	MaxFrequencyRatio,__float32__(1.0)


%define channel_number 2
%define sample_rate 48000
%define sample_depth 16
%define byte_per_second channel_number*sample_rate*sample_depth/8
%define buffer_size 0x2000

mov [XAUDIO2_BUFFER Flags],dword XAUDIO2_END_OF_STREAM
mov [XAUDIO2_BUFFER AudioBytes],dword buffer_size
clr xmm0
vmovdqu [XAUDIO2_BUFFER PlayBegin],ymm0
mov [XAUDIO2_BUFFER LoopCount],XAUDIO2_LOOP_INFINITE


comcall [runtime_data ppSourceVoice],\
	IXAudio2SourceVoice,SubmitSourceBuffer,\
	pBuffer,[XAUDIO2_BUFFER Flags],\
	pBufferWMA,NULL




invoke SendMessageA,\
	hWnd,[runtime_data hwnd],\
	Msg,WM_KEYDOWN,\
	wParam,VK_SPACE,\
	lParam,NULL

msg_loop:
	invoke GetMessageA,\
		lpMsg,[rbp-8],\
		hWnd,0,\
		wMsgFilterMin,0,\
		wMsgFilterMax,0

	test eax,eax
	jz quit
	invoke TranslateMessage,\
		lpMsg,[rbp-8]
	invoke DispatchMessageA,\
		lpMsg,[rbp-8]
	jmp msg_loop
quit:

invoke UnregisterClassA,\
	hInstance,instance_handle,\
	lpClassName,[rel window_class_name]
exit

presskey:
endbr64
	cmp DefWindowProcA.wParam,VK_SPACE
	jnz presskey_quit
	pushmulti rdi,rsi,rbx
	lea rsi,[data_section+runtime_data_base.ppSourceVoice]
%xdefine runtime_data rsi-runtime_data_base.ppSourceVoice+runtime_data_base.%+
	comcall [runtime_data ppSourceVoice],\
	IXAudio2SourceVoice,Start,\
	Flags,0,\
	OperationSet,0,\
	shadow

	mov rbx,[XAUDIO2_BUFFER pAudioData]
	add rbx,buffer_size*2
	mov rdi,rbx
	mov ecx,1024
randomize_memory:
	rdrand rax
	stosq
	call display_list
	loop randomize_memory

	;insert your sorting code
	;[rbx]:1024 qwords
	%include "quicksort.asm"



	comcall [data_section+runtime_data_base.ppSourceVoice],\
	IXAudio2SourceVoice,Stop,\
	Flags,0,\
	OperationSet,0

	release 4
	popall
presskey_quit:
clr SendMessageA.rv
ret

display_list:
;list=[rsi]
;number=1024
pushmulti rax,rcx,rdx,rsi,r8,r9,r10,r11,rbx,rdi
enter
	alignsp
	reserve 8
	%define D2D_RECT_F rbp-D2D_RECT_F_size

	lea rbx,[data_section+runtime_data_base.XAUDIO2_BUFFER+XAUDIO2_BUFFER.pAudioData]
%xdefine runtime_data rbx-runtime_data_base.XAUDIO2_BUFFER-XAUDIO2_BUFFER.pAudioData+runtime_data_base.%+

	mov rsi,[XAUDIO2_BUFFER pAudioData]
	add rsi,buffer_size*2
	clr eax
	mov [D2D_RECT_F+D2D_RECT_F.top],eax
	mov [D2D_RECT_F-4],dword 1024

	comcall [runtime_data ID2D1RenderTarget],\
		ID2D1RenderTarget,BeginDraw

	comcall [runtime_data ID2D1RenderTarget],\
		ID2D1RenderTarget,Clear,\
		clearColor,[rel backgroundColor]

display_single_value:
	vcvtsi2ss xmm0,dword [D2D_RECT_F-4]
	vmovss [D2D_RECT_F+D2D_RECT_F.right],xmm0
	vsubss xmm0,[rel value1]
	vmovss [D2D_RECT_F+D2D_RECT_F.left],xmm0
	lodsq
	shr rax,54
	test eax,(1<<7)-1
	jnz no_sonification
	test eax,eax
	jz no_sonification


	vpbroadcastw ymm1,[rel amplitude]
	vpcmpeqq ymm2,ymm2
	mov rdx,buffer_size/32
	mov rdi,[XAUDIO2_BUFFER pAudioData]
	mov ecx,eax
	shr ecx,7
	push rcx
fill_square_wave:
	vmovdqu [rdi],ymm1
	add rdi,0x20
	loop fill_square_wave
	mov rcx,[rsp]
	vpxor ymm1,ymm2
	sub edx,ecx
	jnb fill_square_wave
	release 1

no_sonification:
	vcvtsi2ss xmm0,eax
	vmovss [D2D_RECT_F+D2D_RECT_F.bottom],xmm0
	comcall [runtime_data ID2D1RenderTarget],\
		ID2D1RenderTarget,FillRectangle,\
		brush,[runtime_data pBrush],\
		rect,[D2D_RECT_F]
	dec dword [D2D_RECT_F-4]
	jnz display_single_value

	comcall [runtime_data ID2D1RenderTarget],\
		ID2D1RenderTarget,EndDraw,\
		tag1,NULL,\
		tag2,NULL
leave
popall
ret


alignb 16

EFI_GUID IID_ID2D1Factory,\
	0x6152247, 0x6F50, 0x465A, 0x92, 0x45, 0x11, 0x8B, 0xFD, 0x3B, 0x60, 0x07


%macro jumptable_ 0-*
	%%start:
	%rep %0/2
	    dd %2-%%start
	    %rotate 2
	%endrep
	%rep %0/2
	    dw %1
	    %rotate 2
	%endrep
%endmacro

jumptable_default:
jumptable_ \
	WM_CLOSE,closewindow,\
	WM_KEYDOWN,presskey,\
	WM_LBUTTONDOWN,click



backgroundColor:dd 	0,		1.0,	0.5,	1.0

clearColor:dd 		0,		0,		0,		1.0

finish_color:dd 	1.0,	0.2,	0.4,	1.0

value1:dd 1.0


wave_format:

dw WAVE_FORMAT_PCM,channel_number
dd sample_rate,sample_depth*channel_number*sample_rate/8
dw sample_depth*channel_number/8,sample_depth,0

amplitude:dw 0x4000

window_class_name:
db 'Q',0



click:
endbr64
	push rcx
	invoke ReleaseCapture,shadow
	invoke SendMessageA,\
		hWnd,[rsp+0x20],\
		Msg,WM_NCLBUTTONDOWN,\
		wParam,HTCAPTION,\
		lParam,NULL
	release 5
clr SendMessageA.rv
ret




closewindow:
endbr64
	pushmulti rsi,DestroyWindow.hWnd
	reserve 1
	lea rsi,[data_section+runtime_data_base.pBrush]
%xdefine runtime_data rsi-runtime_data_base.pBrush+runtime_data_base.%+
	comcall [runtime_data pBrush],\
	IUnknown,Release,\
	shadow
	comcall [runtime_data ID2D1RenderTarget],\
	IUnknown,Release
	comcall [runtime_data ID2D1Factory],\
	IUnknown,Release
	comcall [runtime_data ppSourceVoice],\
	IXAudio2Voice,DestroyVoice
	comcall [runtime_data IXAudio2MasteringVoice],\
	IXAudio2Voice,DestroyVoice
	comcall [runtime_data ppXAudio2],\
	IUnknown,Release
	invoke DestroyWindow,\
		hWnd,[rsp+0x30]
	invoke PostQuitMessage,\
		nExitCode,0
	release 6
	pop rsi
clr SendMessageA.rv
ret

	WndProc:
		pushmulti rcx,rdx,rsi,rbx,rdi
		lea rsi,[data_section]
		mov ecx,[rsi+runtime_data_base.maxmessage]
		mov rbx,[rsi+runtime_data_base.windproc]
		lea rdi,[rbx+rcx*4]
		mov eax,DefWindowProcA.Msg
		repnz scasw
		jnz message_handler_default
		sub ecx,[rsi+runtime_data_base.maxmessage]
		neg ecx
		movsxd rax,[rbx+rcx*4-4]
		add rax,rbx
		popall
		jmp rax

	message_handler_default:
		pop rdi
		pop rbx
		pop rsi
		pop rdx
		pop rcx
		reserve 5
		invoke DefWindowProcA
		release 5
	ret
	create_window_primary:
		enter
		clr rax
		pushmulti rcx,nought,nought
	;tagWNDCLASSEXA.lpszClassName\lpszMenuName\hbrBackground
		reserve 1
	;hCursor
		push nought
	;hIcon
		lea rcx,instance_handle
		pushmulti rcx,nought
		lea rcx,[rel WndProc]
		pushmulti rcx,CS_VREDRAW | CS_HREDRAW
	;hInstance\cbWndExtra|cbClsExtra\lpfnWndProc\style
		%define tagWNDCLASSA rbp-tagWNDCLASSA_size
		alignsp

		invoke LoadCursorA,\
			hInstance,NULL,\
			lpCursorName,IDC_ARROW,\
			shadow

		mov [tagWNDCLASSA+tagWNDCLASSA.hCursor],LoadCursorA.rv

		invoke RegisterClassA,\
			lpWndClass,[tagWNDCLASSA]

		mov rax,[tagWNDCLASSA+tagWNDCLASSA.hInstance]
		clr CreateWindowExA.lpWindowName
		pushmulti nought,rax,nought,nought
	;CreateWindowExA.lpParam\hInstance\hMenu\hWndParent
		mov eax,[rsi+window_position.height]
		push rax
		lodsq
		push rax;CreateWindowExA.nWidth
		mov eax,[rsi+window_position.height]
		push rax;CreateWindowExA.y
		lodsq
		push rax;CreateWindowExA.x
		mov CreateWindowExA.lpClassName,[tagWNDCLASSA+tagWNDCLASSA.lpszClassName]
		invoke CreateWindowExA,\
			dwExStyle,WS_EX_ACCEPTFILES,\
			dwStyle,WS_POPUP | WS_VISIBLE,\
			shadow
	leave
	ret

PEStruct_data_section "dxtest.xml",256,"v2-1eac72"
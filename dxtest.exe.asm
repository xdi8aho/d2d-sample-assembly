%include "fund-of-mental/PEStruc.inc"
%include "system/basicinteraction.inc"
%include "system/com.inc"
%include "shell/user32.inc"
%include "directx/d2d.inc"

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
	POINTER .stackspace
endstruc

enter

lea rsi,[data_section+runtime_data_base.window_position]
%xdefine runtime_data_base rsi-runtime_data_base.window_position


mov [rsi+window_position.x],		dword 256
mov [rsi+window_position.y],		dword 256
mov [rsi+window_position.width],	dword 1024
mov [rsi+window_position.height],	dword 1024

;invoke GetSystemMetrics,\
;	nIndex,SM_CXSCREEN,\
;	shadow
;mov [rsi+window_position.width],GetSystemMetrics.rv

;invoke GetSystemMetrics,\
;	nIndex,SM_CYSCREEN,shadow
;mov [rsi+window_position.height],GetSystemMetrics.rv

lea rax,[rel jumptable_default]

mov [runtime_data_base+runtime_data_base.windproc],rax
mov [runtime_data_base+runtime_data_base.maxmessage],word WM_LBUTTONDOWN
lea rcx,[rel window_class_name]
call create_window_primary
%xdefine runtime_data_base rsi-runtime_data_base.pBrush
mov [runtime_data_base+runtime_data_base.hwnd],CreateWindowExA.rv


reserve 8
clr xmm0
vmovdqu [rbp-0x20],ymm0
mov eax,__float32__(96.0)
mov [rbp-0x20+D2D1_RENDER_TARGET_PROPERTIES.dpiX],eax
mov [rbp-0x20+D2D1_RENDER_TARGET_PROPERTIES.dpiY],eax


invoke D2D1CreateFactory,\
	factoryType,D2D1_FACTORY_TYPE_SINGLE_THREADED,\
	riid,[rel IID_ID2D1Factory],\
	pFactoryOptions,NULL,\
	ppIFactory,[runtime_data_base+runtime_data_base.ID2D1Factory]


mov [runtime_data_base+runtime_data_base.window_position+window_position.x],dword D2D1_PRESENT_OPTIONS_IMMEDIATELY
comcall [runtime_data_base+runtime_data_base.ID2D1Factory],\
	ID2D1Factory,CreateHwndRenderTarget,\
	hwndRenderTarget,[runtime_data_base+runtime_data_base.ID2D1RenderTarget],\
	hwndRenderTargetProperties,[runtime_data_base+runtime_data_base.hwnd],\
	renderTargetProperties,[rbp-0x20]


comcall [runtime_data_base+runtime_data_base.ID2D1RenderTarget],\
	ID2D1RenderTarget,CreateSolidColorBrush,\
	solidColorBrush,[runtime_data_base+runtime_data_base.pBrush],\
	color,[rel clearColor],\
	brushProperties,NULL

and rsp,-page_size
add rsp,-page_size
mov eax,[rsp]
add rsp,-page_size
mov [runtime_data_base+runtime_data_base.stackspace],rsp


invoke SendMessageA,\
	hWnd,[runtime_data_base+runtime_data_base.hwnd],\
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
	cmp DefWindowProcA.wParam,VK_SPACE
	jnz presskey_quit
	pushmulti rdi,rsi,rbx
	mov rbx,[data_section+runtime_data_base.stackspace]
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

	popall
presskey_quit:
clr SendMessageA.rv
ret

display_list:
;list=[rsi]
;number=1024
pushmulti rax,rcx,rdx,rsi,r8,r9,r10,r11
enter
	alignsp
	reserve 8
	%define D2D_RECT_F rbp-D2D_RECT_F_size
	mov rsi,[data_section+runtime_data_base.stackspace]
	clr eax
	mov [D2D_RECT_F+D2D_RECT_F.top],eax
	mov [D2D_RECT_F-4],dword 1024

	comcall [data_section+runtime_data_base.ID2D1RenderTarget],\
		ID2D1RenderTarget,BeginDraw

	comcall [data_section+runtime_data_base.ID2D1RenderTarget],\
		ID2D1RenderTarget,Clear,\
		clearColor,[rel backgroundColor]

display_single_value:
	vcvtsi2ss xmm0,dword [D2D_RECT_F-4]
	vmovss [D2D_RECT_F+D2D_RECT_F.right],xmm0
	vsubss xmm0,[rel value1]
	vmovss [D2D_RECT_F+D2D_RECT_F.left],xmm0
	lodsq
	shr rax,54
	vcvtsi2ss xmm0,eax
	vmovss [D2D_RECT_F+D2D_RECT_F.bottom],xmm0
	comcall [data_section+runtime_data_base.ID2D1RenderTarget],\
		ID2D1RenderTarget,FillRectangle,\
		brush,[data_section+runtime_data_base.pBrush],\
		rect,[D2D_RECT_F]
	dec dword [D2D_RECT_F-4]
	jnz display_single_value

	comcall [data_section+runtime_data_base.ID2D1RenderTarget],\
		ID2D1RenderTarget,EndDraw,\
		tag1,NULL,\
		tag2,NULL
leave
popall
ret


alignb 16
EFI_GUID IID_ID2D1Factory,\
	0x6152247, 0x6F50, 0x465A, 0x92, 0x45, 0x11, 0x8B, 0xFD, 0x3B, 0x60, 0x07

jumptable_default:
jumptable DefWindowProc,\
	WM_CLOSE,closewindow,\
	WM_KEYDOWN,presskey,\
	WM_LBUTTONDOWN,click

clearColor:dd 0,0,0,1.0

backgroundColor:dd 0,1.0,0.5,1.0

value1:dd 1.0


window_class_name:
db 'fullscreen',0

sleepms:
pushmulti rax,rdx,r8,r9,r10,r11
enter
alignsp
invoke Sleep,shadow
leave
popall
ret

click:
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
	push DestroyWindow.hWnd
	comcall [data_section+runtime_data_base.pBrush],\
	IUnknown,Release,\
	shadow
	comcall [data_section+runtime_data_base.ID2D1RenderTarget],\
	IUnknown,Release
	comcall [data_section+runtime_data_base.ID2D1Factory],\
	IUnknown,Release
	invoke DestroyWindow,\
		hWnd,[rsp+0x20]
	invoke PostQuitMessage,\
		nExitCode,0
	release 5
clr SendMessageA.rv
ret

	WndProc:
		cmp DefWindowProcA.Msg,[data_section+runtime_data_base.maxmessage]
		ja DefWindowProc
		mov rax,[data_section+runtime_data_base.windproc]
		push rdx
		movsxd rdx,[rax+rdx*4]
		add rax,rdx
		pop rdx
		jmp rax
	DefWindowProc:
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
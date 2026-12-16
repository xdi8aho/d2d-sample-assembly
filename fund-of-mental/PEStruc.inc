%include "fund-of-mental/callingconventions.inc"
%include "fund-of-mental/miscellaneous.inc"
%macro dos_stub 0
	db 'MZ'
		dw (PEStruct_actual_start-PEStruct_start)&0x1ff,(PEStruct_actual_start-PEStruct_start)>>9
		dw 0                      ;for relocation table use
		dw 4                        ;header size
		dw 0    					;min allocation
		dw 0xffff    	            ;max allocation
		dw 0     						;init ss
		dw 0     				;init sp
		dw 0   						;checksum
		dw 0             			;init ip
		dw 0           			;init cs
		times 36 db 0     		;reserved
	dd PEStruct_actual_start
%endmacro

%define page_size 0x1000
%define sector_size 0x200

%define rva_section_1(x) x-PEStruct_entry+align(PEStruct_entry-PEStruct_start,page_size)
%define rva_section_2(x) x-PEStruct_data+align(PEStruct_entry-PEStruct_start,page_size)+align(PEStruct_data-PEStruct_entry,page_size)
%macro PEStruct_header 13
	PEStruct_actual_start:
		dd 'PE'
%define IMAGE_FILE_MACHINE_UNKNOWN           0
%define IMAGE_FILE_MACHINE_TARGET_HOST       0x0001  ; Useful for indicating we want to interact with the host and not a WoW guest.
%define IMAGE_FILE_MACHINE_I386              0x014c  ; Intel 386.
%define IMAGE_FILE_MACHINE_R3000             0x0162  ; MIPS little-endian, 0x160 big-endian
%define IMAGE_FILE_MACHINE_R4000             0x0166  ; MIPS little-endian
%define IMAGE_FILE_MACHINE_R10000            0x0168  ; MIPS little-endian
%define IMAGE_FILE_MACHINE_WCEMIPSV2         0x0169  ; MIPS little-endian WCE v2
%define IMAGE_FILE_MACHINE_ALPHA             0x0184  ; Alpha_AXP
%define IMAGE_FILE_MACHINE_SH3               0x01a2  ; SH3 little-endian
%define IMAGE_FILE_MACHINE_SH3DSP            0x01a3
%define IMAGE_FILE_MACHINE_SH3E              0x01a4  ; SH3E little-endian
%define IMAGE_FILE_MACHINE_SH4               0x01a6  ; SH4 little-endian
%define IMAGE_FILE_MACHINE_SH5               0x01a8  ; SH5
%define IMAGE_FILE_MACHINE_ARM               0x01c0  ; ARM Little-Endian
%define IMAGE_FILE_MACHINE_THUMB             0x01c2  ; ARM Thumb/Thumb-2 Little-Endian
%define IMAGE_FILE_MACHINE_ARMNT             0x01c4  ; ARM Thumb-2 Little-Endian
%define IMAGE_FILE_MACHINE_AM33              0x01d3
%define IMAGE_FILE_MACHINE_POWERPC           0x01F0  ; IBM PowerPC Little-Endian
%define IMAGE_FILE_MACHINE_POWERPCFP         0x01f1
%define IMAGE_FILE_MACHINE_IA64              0x0200  ; Intel 64
%define IMAGE_FILE_MACHINE_MIPS16            0x0266  ; MIPS
%define IMAGE_FILE_MACHINE_ALPHA64           0x0284  ; ALPHA64
%define IMAGE_FILE_MACHINE_MIPSFPU           0x0366  ; MIPS
%define IMAGE_FILE_MACHINE_MIPSFPU16         0x0466  ; MIPS
%define IMAGE_FILE_MACHINE_AXP64             IMAGE_FILE_MACHINE_ALPHA64
%define IMAGE_FILE_MACHINE_TRICORE           0x0520  ; Infineon
%define IMAGE_FILE_MACHINE_CEF               0x0CEF
%define IMAGE_FILE_MACHINE_EBC               0x0EBC  ; EFI Byte Code
%define IMAGE_FILE_MACHINE_AMD64             0x8664  ; AMD64 (K8)
%define IMAGE_FILE_MACHINE_M32R              0x9041  ; M32R little-endian
%define IMAGE_FILE_MACHINE_ARM64             0xAA64  ; ARM64 Little-Endian
%define IMAGE_FILE_MACHINE_CEE               0xC0EE
		dw IMAGE_FILE_MACHINE_AMD64
		dw 2
		unix_time %2,%3,%4,%5,%6,%7
		dd 0
		dd 0
		dw %%section_table-%%optional_header
%define IMAGE_FILE_RELOCS_STRIPPED           0x0001  ; Relocation info stripped from file.
%define IMAGE_FILE_EXECUTABLE_IMAGE          0x0002  ; File is executable  (i.e. no unresolved external references).
%define IMAGE_FILE_LINE_NUMS_STRIPPED        0x0004  ; Line nunbers stripped from file.
%define IMAGE_FILE_LOCAL_SYMS_STRIPPED       0x0008  ; Local symbols stripped from file.
%define IMAGE_FILE_AGGRESIVE_WS_TRIM         0x0010  ; Aggressively trim working set
%define IMAGE_FILE_LARGE_ADDRESS_AWARE       0x0020  ; App can handle >2gb addresses
%define IMAGE_FILE_BYTES_REVERSED_LO         0x0080  ; Bytes of machine word are reversed.
%define IMAGE_FILE_32BIT_MACHINE             0x0100  ; 32 bit word machine.
%define IMAGE_FILE_DEBUG_STRIPPED            0x0200  ; Debugging info stripped from file in .DBG file
%define IMAGE_FILE_REMOVABLE_RUN_FROM_SWAP   0x0400  ; If Image is on removable media, copy and run from the swap file.
%define IMAGE_FILE_NET_RUN_FROM_SWAP         0x0800  ; If Image is on Net, copy and run from the swap file.
%define IMAGE_FILE_SYSTEM                    0x1000  ; System File.
%define IMAGE_FILE_DLL                       0x2000  ; File is a DLL.
%define IMAGE_FILE_UP_SYSTEM_ONLY            0x4000  ; File should only be run on a UP machine
%define IMAGE_FILE_BYTES_REVERSED_HI         0x8000  ; Bytes of machine word are reversed.
		dw (IMAGE_FILE_EXECUTABLE_IMAGE|IMAGE_FILE_LARGE_ADDRESS_AWARE)

	%%optional_header:
%define IMAGE_NT_OPTIONAL_HDR32_MAGIC      0x10b
%define IMAGE_NT_OPTIONAL_HDR64_MAGIC      0x20b
%define IMAGE_ROM_OPTIONAL_HDR_MAGIC       0x107
		dw IMAGE_NT_OPTIONAL_HDR64_MAGIC
		db %8
		db %9
		dd PEStruct_code_end-PEStruct_entry
		dd 0
		dd 0
		dd rva_section_1(PEStruct_entry)
		dd rva_section_1(PEStruct_entry)
		dq 0x140000000
		dd page_size
		dd sector_size
		dw %12
		dw %13
		dw %10
		dw %11
		dw %12
		dw %13
		dd 0
		dd rva_section_2(PEStruct_data)+align(PEStruct_end-PEStruct_data,page_size)
		dd PEStruct_entry
		dd 0
enum IMAGE_SUBSYSTEM_UNKNOWN,\
	IMAGE_SUBSYSTEM_NATIVE,\
	IMAGE_SUBSYSTEM_WINDOWS_GUI,\
	IMAGE_SUBSYSTEM_WINDOWS_console,\
	0,\
	IMAGE_SUBSYSTEM_OS2_console,\
	0,\
	IMAGE_SUBSYSTEM_POSIX_console,\
	IMAGE_SUBSYSTEM_NATIVE_Win9x_driver,\
	IMAGE_SUBSYSTEM_WINDOWS_CE_GUI,\
	IMAGE_SUBSYSTEM_EFI_APPLICATION,\
	IMAGE_SUBSYSTEM_EFI_BOOT_SERVICE_DRIVER,\
	IMAGE_SUBSYSTEM_EFI_RUNTIME_ DRIVER,\
	IMAGE_SUBSYSTEM_EFI_ROM,\
	IMAGE_SUBSYSTEM_XBOX,\
	0,\
	IMAGE_SUBSYSTEM_WINDOWS_BOOT_APPLICATION
		dw %1
%define IMAGE_DLLCHARACTERISTICS_HIGH_ENTROPY_VA    0x0020  ; Image can handle a high entropy 64-bit virtual address space.
%define IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE 0x0040     ; DLL can move.
%define IMAGE_DLLCHARACTERISTICS_FORCE_INTEGRITY    0x0080     ; Code Integrity Image
%define IMAGE_DLLCHARACTERISTICS_NX_COMPAT    0x0100     ; Image is NX compatible
%define IMAGE_DLLCHARACTERISTICS_NO_ISOLATION 0x0200     ; Image understands isolation and doesn't want it
%define IMAGE_DLLCHARACTERISTICS_NO_SEH       0x0400     ; Image does not use SEH.  No SE handler may reside in this image
%define IMAGE_DLLCHARACTERISTICS_NO_BIND      0x0800     ; Do not bind this image.
%define IMAGE_DLLCHARACTERISTICS_APPCONTAINER 0x1000     ; Image should execute in an AppContainer
%define IMAGE_DLLCHARACTERISTICS_WDM_DRIVER   0x2000     ; Driver uses WDM model
%define IMAGE_DLLCHARACTERISTICS_GUARD_CF     0x4000     ; Image supports Control Flow Guard.
%define IMAGE_DLLCHARACTERISTICS_TERMINAL_SERVER_AWARE     0x8000
		dw (IMAGE_DLLCHARACTERISTICS_TERMINAL_SERVER_AWARE|IMAGE_DLLCHARACTERISTICS_NX_COMPAT|IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE|IMAGE_DLLCHARACTERISTICS_HIGH_ENTROPY_VA)
		dq 0x100000             ; SizeOfStackReserve
		dq 0x1000               ; SizeOfStackCommit
		dq 0x100000             ; SizeOfHeapReserve
		dq 0x1000               ; SizeOfHeapCommit
		dd 0
		dd 3
		dd 0
		dd 0 ;no export
		dd rva_section_2(PEStruct_import_table)
		dd PEStruct_import_table_end-PEStruct_import_table
		dd rva_section_2(PEStruct_data)
		dd PEStruct_resources_table_end-PEStruct_resources_table
; Section characteristics.
;
;      IMAGE_SCN_TYPE_REG                   0x00000000  ; Reserved.
;      IMAGE_SCN_TYPE_DSECT                 0x00000001  ; Reserved.
;      IMAGE_SCN_TYPE_NOLOAD                0x00000002  ; Reserved.
;      IMAGE_SCN_TYPE_GROUP                 0x00000004  ; Reserved.
%define IMAGE_SCN_TYPE_NO_PAD                0x00000008  ; Reserved.
;      IMAGE_SCN_TYPE_COPY                  0x00000010  ; Reserved.

%define IMAGE_SCN_CNT_CODE                   0x00000020  ; Section contains code.
%define IMAGE_SCN_CNT_INITIALIZED_DATA       0x00000040  ; Section contains initialized data.
%define IMAGE_SCN_CNT_UNINITIALIZED_DATA     0x00000080  ; Section contains uninitialized data.

%define IMAGE_SCN_LNK_OTHER                  0x00000100  ; Reserved.
%define IMAGE_SCN_LNK_INFO                   0x00000200  ; Section contains comments or some other type of information.
;      IMAGE_SCN_TYPE_OVER                  0x00000400  ; Reserved.
%define IMAGE_SCN_LNK_REMOVE                 0x00000800  ; Section contents will not become part of image.
%define IMAGE_SCN_LNK_COMDAT                 0x00001000  ; Section contents comdat.
;                                           0x00002000  ; Reserved.
;      IMAGE_SCN_MEM_PROTECTED - Obsolete   0x00004000
%define IMAGE_SCN_NO_DEFER_SPEC_EXC          0x00004000  ; Reset speculative exceptions handling bits in the TLB entries for this section.
%define IMAGE_SCN_GPREL                      0x00008000  ; Section content can be accessed relative to GP
%define IMAGE_SCN_MEM_FARDATA                0x00008000
;      IMAGE_SCN_MEM_SYSHEAP  - Obsolete    0x00010000
%define IMAGE_SCN_MEM_PURGEABLE              0x00020000
%define IMAGE_SCN_MEM_16BIT                  0x00020000
%define IMAGE_SCN_MEM_LOCKED                 0x00040000
%define IMAGE_SCN_MEM_PRELOAD                0x00080000

%define IMAGE_SCN_ALIGN_1BYTES               0x00100000  ;
%define IMAGE_SCN_ALIGN_2BYTES               0x00200000  ;
%define IMAGE_SCN_ALIGN_4BYTES               0x00300000  ;
%define IMAGE_SCN_ALIGN_8BYTES               0x00400000  ;
%define IMAGE_SCN_ALIGN_16BYTES              0x00500000  ; Default alignment if no others are specified.
%define IMAGE_SCN_ALIGN_32BYTES              0x00600000  ;
%define IMAGE_SCN_ALIGN_64BYTES              0x00700000  ;
%define IMAGE_SCN_ALIGN_128BYTES             0x00800000  ;
%define IMAGE_SCN_ALIGN_256BYTES             0x00900000  ;
%define IMAGE_SCN_ALIGN_512BYTES             0x00A00000  ;
%define IMAGE_SCN_ALIGN_1024BYTES            0x00B00000  ;
%define IMAGE_SCN_ALIGN_2048BYTES            0x00C00000  ;
%define IMAGE_SCN_ALIGN_4096BYTES            0x00D00000  ;
%define IMAGE_SCN_ALIGN_8192BYTES            0x00E00000  ;
; Unused                                    0x00F00000
%define IMAGE_SCN_ALIGN_MASK                 0x00F00000

%define IMAGE_SCN_LNK_NRELOC_OVFL            0x01000000  ; Section contains extended relocations.
%define IMAGE_SCN_MEM_DISCARDABLE            0x02000000  ; Section can be discarded.
%define IMAGE_SCN_MEM_NOT_CACHED             0x04000000  ; Section is not cachable.
%define IMAGE_SCN_MEM_NOT_PAGED              0x08000000  ; Section is not pageable.
%define IMAGE_SCN_MEM_SHARED                 0x10000000  ; Section is shareable.
%define IMAGE_SCN_MEM_EXECUTE                0x20000000  ; Section is executable.
%define IMAGE_SCN_MEM_READ                   0x40000000  ; Section is readable.
%define IMAGE_SCN_MEM_WRITE                  0x80000000  ; Section is writeable.

	%%section_table:
		db ".text",0,0,0
		dd PEStruct_code_end-PEStruct_entry
		dd rva_section_1(PEStruct_entry)
		dd PEStruct_data-PEStruct_entry
		dd PEStruct_entry
		dd 0,0,0,(IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_EXECUTE|IMAGE_SCN_CNT_CODE|IMAGE_SCN_CNT_INITIALIZED_DATA)

		db ".data",0,0,0
		dd PEStruct_end-PEStruct_data
		dd rva_section_2(PEStruct_data)
		dd PEStruct_end-PEStruct_data
		dd PEStruct_data
		dd 0,0,0,(IMAGE_SCN_MEM_WRITE|IMAGE_SCN_MEM_READ|IMAGE_SCN_CNT_UNINITIALIZED_DATA|IMAGE_SCN_CNT_INITIALIZED_DATA)

		alignb sector_size
	PEStruct_entry:
		bits 64
		endbr64
%endmacro


%macro PEStruct_data_section 0-*
	PEStruct_code_end:
		alignb sector_size
	PEStruct_data:
	PEStruct_resources_table:
	%if %0=1
		dd 0,0
		dw 0,0,0,1
		dd 24,%%manifest_id1-PEStruct_resources_table+0x80000000
		%%manifest_id1:
			dd 0,0
			dw 0,0,0,1
			dd 1,%%manifest_language1-PEStruct_resources_table+0x80000000
			%%manifest_language1:
				dd 0,0
				dw 0,0,0,1
				dd 0x409,%%manifest_entry1-PEStruct_resources_table
					%%manifest_entry1:
						dd rva_section_2(%%manifest1),%%manifest_end1-%%manifest1,0,0
							%%manifest1:
								incbin %1
							%%manifest_end1:

	%elif %0>1
		dd 0,0
		dw 0,0,0,3
		dd 3,%%icon_ids-PEStruct_resources_table+0x80000000
		dd 0xe,%%icon_group_id-PEStruct_resources_table+0x80000000
		dd 0x18,%%manifest_id-PEStruct_resources_table+0x80000000

		%%icon_ids:
			dd 0,0
			dw 0,0,0,(%0-1)/2
			%assign %%i 1
			%rep (%0-1)/2
				dd %%i,%%icon_language%[%%i]-PEStruct_resources_table+0x80000000
				%assign %%i %%i+1
			%endrep
		%%icon_group_id:
			dd 0,0
			dw 0,0,0,1
			dd 1,%%icon_group_language-PEStruct_resources_table+0x80000000
		%%manifest_id:
			dd 0,0
			dw 0,0,0,1
			dd 1,%%manifest_language-PEStruct_resources_table+0x80000000
			%assign %%i 1
			%rep (%0-1)/2

			%%icon_language%[%%i]:
				dd 0,0
				dw 0,0,0,1
				dd 0x409,%%icon_entry%[%%i]-PEStruct_resources_table
				%assign %%i %%i+1
			%endrep
			%%icon_group_language:
				dd 0,0
				dw 0,0,0,1
				dd 0x409,%%icon_group_entry-PEStruct_resources_table
			%%manifest_language:
				dd 0,0
				dw 0,0,0,1
				dd 0x409,%%manifest_entry-PEStruct_resources_table
				%assign %%i 1
				%rep (%0-1)/2
					%%icon_entry%[%%i]:
					dd rva_section_2(%%icon%[%%i]),%%icon_end%[%%i]-%%icon%[%%i],0,0
					%assign %%i %%i+1
				%endrep

				%%icon_group_entry:
					dd rva_section_2(%%icon_group),%%icon_group_end-%%icon_group,0,0
				%%manifest_entry:
					dd rva_section_2(%%manifest),%%manifest_end-%%manifest,0,0
					%assign %%i 1
					%rotate 1
					%rep (%0-1)/2
						%%icon%[%%i]:
							incbin %2
						%%icon_end%[%%i]:
						%rotate 2
						%assign %%i %%i+1
					%endrep
				%%icon_group:
					dw 0,1,(%0-1)/2
					%assign %%i 1
					%rotate 1
					%rep (%0-1)/2
						db %1,%1,0,0
						dw 1,0x20
						dd %%icon_end%[%%i]-%%icon%[%%i]
						dw %%i
						%rotate 2
						%assign %%i %%i+1
					%endrep
				%%icon_group_end:
				%%manifest:
					incbin %1
				%%manifest_end:
	%endif
	PEStruct_resources_table_end:
	alignb 4
	PEStruct_import_table:
		%assign %%lib_count 0
		%assign %%symbol 1
		%rep invoked_symbols
			%assign %%current_lib 1
			%define %%new_lib
			%rep %%lib_count
				%ifidn %%dll_name%[%%current_lib],dll_%[invoked_symbol%[%%symbol]]
					%undef %%new_lib
					%exitrep
				%endif
				%assign %%current_lib %%current_lib+1
			%endrep
			%ifdef %%new_lib
				%xdefine %%dll_name%[%%current_lib] dll_%[invoked_symbol%[%%symbol]]
				%assign %%lib_count %%current_lib
				%assign %%functions%[%%current_lib] 0
			%endif
			%assign %%functions%[%%current_lib] %%functions%[%%current_lib]+1
			%xdefine %%function_name%[%%functions%[%%current_lib]]%[lib]%[%%current_lib] invoked_symbol%[%%symbol]
			%assign %%symbol %%symbol+1
		%endrep

	PEStruct_import_table:
		%assign %%current_lib 1
		%rep %%lib_count
			dd rva_section_2(%%jump_table%[%%current_lib])
			dd 0
			dd 0
			dd rva_section_2(%%dll_name_addr%[%%current_lib])
			dd rva_section_2(%%jump_table%[%%current_lib])
			%assign %%current_lib %%current_lib+1
		%endrep
		times 5 dd 0
	PEStruct_import_table_end:

		%assign %%current_lib 1
		%rep %%lib_count
			%%dll_name_addr%[%%current_lib]:
				db %str(%%dll_name%[%%current_lib]),0
				alignb 2
			%assign %%current_lib %%current_lib+1
		%endrep

		%assign %%current_lib 1
		%rep %%lib_count
			%assign %%current_func 1
			%rep %%functions%[%%current_lib]
				%%function_name_addr%[%%current_func]%[lib]%[%%current_lib]:
					dw 0
					db %str(%%function_name%[%%current_func]%[lib]%[%%current_lib]),0
					alignb 2
				%assign %%current_func %%current_func+1
			%endrep
			%assign %%current_lib %%current_lib+1
		%endrep
	times sector_size-(($-PEStruct_start+PEStruct_end-PEStruct_IAT) % sector_size) db 0

	PEStruct_IAT:
		%assign %%current_lib 1
		%rep %%lib_count
			%%jump_table%[%%current_lib]:
				%assign %%current_func 1
				%rep %%functions%[%%current_lib]
					%xdefine %%b %%function_name%[%%current_func]%[lib]%[%%current_lib]
					%%b:
						dq rva_section_2(%%function_name_addr%[%%current_func]%[lib]%[%%current_lib])
						%assign %%current_func %%current_func+1
				%endrep
				dq 0
			%assign %%current_lib %%current_lib+1
		%endrep
	PEStruct_end:
%endmacro

PEStruct_start:
%define data_section rel PEStruct_entry+align(PEStruct_data-PEStruct_entry,page_size)

%assign invoked_symbols 0
%macro invoke 1-*
	%define %%func %1
	%assign %%shadow 0
	%ifidn %{-1:-1},shadow
		%assign %%shadow 1
		reserve 4
	%endif
	%rotate 1
	%rep (%0-%%shadow-1)/2
		%xdefine %%param %[%%func]%[.]%[%1]
		%ifidn type_%[%%func]%[.]%[%1],POINTER
			%ifidn %2,NULL
				clr %%param
			%else
				lea %%param,%2
			%endif
		%else
			%ifidn %2,0
				clr %%param
			%else
				mov %%param,%2
			%endif
		%endif
		%rotate 2
	%endrep
	call [data_section-PEStruct_data+%%func]

	%assign %%symbol 1
	%define %%new_symbol
	%rep invoked_symbols
		%ifidn invoked_symbol%[%%symbol],%%func
			%undef %%new_symbol
			%exitrep
		%endif
		%assign %%symbol %%symbol+1
	%endrep
	%ifdef %%new_symbol
		%assign invoked_symbols %%symbol
		%define invoked_symbol%[%%symbol] %%func
	%endif

	%undef nought
%endmacro

%macro exit 0
leave
jmp [data_section-PEStruct_data+ExitProcess]
%assign invoked_symbols invoked_symbols+1
%define invoked_symbol%[invoked_symbols] ExitProcess
%endmacro

%define instance_handle [rel PEStruct_entry-align(PEStruct_entry-PEStruct_start,page_size)]
%include "fund-of-mental/candies.inc"
%macro declare 1-*
    %assign %%postpose 0
    %xdefine %%rvsize %find(%1,UINT64,UINT32,UINT16,UINT8)
    %if %%rvsize=0
        %ifidni %1,VOID
            %xdefine %2%[.rv]
        %elifidn %1,POINTER
            %xdefine %2%[.rv] rax
        %else
            %xdefine %2%[.rv] rcx
            %assign %%postpose 1 
        %endif
    %else
        %xdefine %2%[.rv] %sel(%%rvsize,rax,eax,ax,al)
    %endif
    %assign %%i 0
    %rep (%0-2)/3
        %rotate %%i+2
        %xdefine %%type %2
        %xdefine %%param %3
        %rotate -%%i-2
        %define %%paramsize %find(%%type,UINT64,UINT32,UINT16,UINT8)
        %if %%i=0-3*%%postpose
            %if %%paramsize=0
                %ifidn %%type,POINTER
                    %xdefine type_%[%2]%[.]%[%%param] POINTER
                    %xdefine %2%[.]%[%%param] rcx
                %endif
            %else
                %xdefine %2%[.]%[%%param] %sel(%%paramsize,rcx,ecx,cx,cl)
            %endif
        %elif %%i=3-3*%%postpose
            %if %%paramsize=0
                %ifidn %%type,POINTER
                    %xdefine type_%[%2]%[.]%[%%param] POINTER
                    %xdefine %2%[.]%[%%param] rdx
                %endif
            %else
                %xdefine %2%[.]%[%%param] %sel(%%paramsize,rdx,edx,dx,dl)
            %endif
        %elif %%i=6-3*%%postpose
            %if %%paramsize=0
                %ifidn %%type,POINTER
                    %xdefine type_%[%2]%[.]%[%%param] POINTER
                    %xdefine %2%[.]%[%%param] r8
                %endif
            %else
                %xdefine %2%[.]%[%%param] %sel(%%paramsize,r8,r8d,r8w,r8b)
            %endif
        %elif %%i=9-3*%%postpose
            %if %%paramsize=0
                %ifidn %%type,POINTER
                    %xdefine type_%[%2]%[.]%[%%param] POINTER
                    %xdefine %2%[.]%[%%param] r9
                %endif
            %else
                %xdefine %2%[.]%[%%param] %sel(%%paramsize,r9,r9d,r9w,r9b)
            %endif
        %elif %%i>9-3*%%postpose
            %if %%paramsize=0
                %ifidn %%type,POINTER
                    %xdefine type_%[%2]%[.]%[%%param] POINTER
                    %xdefine %2%[.]%[%%param] qword [rsp+((%%i/3)+%%postpose)*8]
                %endif
            %else
                %xdefine %2%[.]%[%%param] %sel(%%paramsize,qword,dword,word,byte) [rsp+((%%i/3)+%%postpose)*8]
            %endif
        %endif
        %assign %%i %%i+3
    %endrep
%endmacro

%macro Lib 1-*
    %xdefine %%dll %1
    %rep %0-1
        %rotate 1
        %xdefine dll_%[%1] %%dll
    %endrep
%endmacro
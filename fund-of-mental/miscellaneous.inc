%macro unix_time 6
	%assign %%year %1
	%assign %%doysum 0
	%rep %1-1969
		%if %%year % 400=0
			%define %%leap 1
		%elif %%year % 100=0
			%define %%leap 0
		%elif %%year % 4=0
			%define %%leap 1
		%else
			%define %%leap 0
		%endif
		%if %%year=%1
			%assign %%M1 0
			%assign %%M2 31
			%assign %%M3 31+28+%%leap
			%assign %%M4 31+28+%%leap+30
			%assign %%M5 31+28+%%leap+30+31
			%assign %%M6 31+28+%%leap+30+31+30
			%assign %%M7 31+28+%%leap+30+31+30+31
			%assign %%M8 31+28+%%leap+30+31+30+31+31
			%assign %%M9 31+28+%%leap+30+31+30+31+31+30
			%assign %%M10 31+28+%%leap+30+31+30+31+31+30+31
			%assign %%M11 31+28+%%leap+30+31+30+31+31+30+31+30
			%assign %%M12 31+28+%%leap+30+31+30+31+31+30+31+30+31
		%else
			%assign %%doysum %%doysum+365+%%leap
		%endif
		%assign %%year %%year-1
	%endrep
dd %6+60*%5+3600*%4+86400*((%3-1)+%%doysum+(%%M%+%2))
%endmacro

%macro jumptable 0-*
	%%start:
	%assign %%max_value 0
	%rotate 1
	%rep (%0-1)/2
	    %xdefine %%address%[%1] %2-%%start
	    %if %1>%%max_value
	        %assign %%max_value %1
	    %endif
	    %rotate 2
	%endrep
	%assign %%i 0
	%rep %%max_value+1
	    %ifdef %%address%[%%i]
	        dd %%address%[%%i]
	    %else
	        dd %1-%%start
	    %endif
	    %assign %%i %%i+1
	%endrep
%endmacro
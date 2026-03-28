@echo off
rem Simple batch script to compile the AppleCatcher game
set GBDK_HOME=..\GBDK

echo Compiling catch_apple.c...
%GBDK_HOME%\bin\lcc -Wa-l -Wl-m -Wl-j -o catch_apple.gb catch_apple.c

if errorlevel 1 goto error
echo Compilation successful. Run catch_apple.gb in your emulator!
goto end

:error
echo Compilation failed!

:end
pause

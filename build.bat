@echo off
setlocal

set SDL_INCLUDE=C:\Stuff\Dev\SharedLib\SDL\SDL3-3.2.24\include
set SDL_LIB=C:\Stuff\Dev\SharedLib\SDL\SDL3-3.2.24\lib\x64

set GLAD_PATH=C:\Stuff\Dev\SharedLib\glad

if not exist bin (
    mkdir bin
)

pushd bin

@REM 4081?
set CL_CMD=cl ..\src\main.cpp ^
    ..\src\common\common.cpp ^
    ..\src\renderer\renderer.cpp ^
    %GLAD_PATH%\src\glad.c ^
    /nologo ^
    /MDd ^
    /EHsc ^
    /Zi ^
    /Od ^
    /W4 /WX /wd4505 /wd4201 /wd4081 /wd4267 ^
    /Fe:main.exe ^
    /I"%SDL_INCLUDE%" ^
    /I"%GLAD_PATH%\include" ^
    /link ^
    /LIBPATH:"%SDL_LIB%" ^
    SDL3.lib ^
    opengl32.lib

echo %CL_CMD%
%CL_CMD%

copy "%SDL_LIB%\SDL3.dll" .

popd

endlocal

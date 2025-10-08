@echo off
setlocal

set SDL_INCLUDE=C:\Stuff\Dev\SharedLib\SDL\SDL3-3.2.24\include
set SDL_LIB=C:\Stuff\Dev\SharedLib\SDL\SDL3-3.2.24\lib\x64

if not exist bin (
    mkdir bin
)

pushd bin

cl ..\src\main.cpp ^
    /nologo ^
    /MDd ^
    /EHsc ^
    /Zi ^
    /Od ^
    /Fe:main.exe ^
    /I"%SDL_INCLUDE%" ^
    /link ^
    /LIBPATH:"%SDL_LIB%" ^
    SDL3.lib

copy "%SDL_LIB%\SDL3.dll" .

popd

endlocal

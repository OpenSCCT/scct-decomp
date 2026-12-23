// function_pointer_globals.h -- unnamed function pointers beside those of the window library.
#ifndef CAMPAIGN_WINDOW_FUNCTION_POINTER_GLOBALS_H
#define CAMPAIGN_WINDOW_FUNCTION_POINTER_GLOBALS_H

// The stdcall function pointer at VA 0x110b7404. Name and type invented from its uses.

typedef int (__stdcall* UnkFunc_110b7404)(int, unsigned int, unsigned int, long);
extern UnkFunc_110b7404 GUnk_110b7404;

// The stdcall function pointer at VA 0x110b7408. Name and type invented from its uses.

typedef int (__stdcall* UnkFunc_110b7408)(int, unsigned int, unsigned int, long);
extern UnkFunc_110b7408 GUnk_110b7408;

#endif

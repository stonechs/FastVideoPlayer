#define COBJMACROS
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <mmreg.h>
#include <mfapi.h>

/* WinLibs headers predate this Media Foundation subtype declaration. */
DEFINE_MEDIATYPE_GUID(MFAudioFormat_FLAC, WAVE_FORMAT_FLAC);

int __cdecl mp4_snwprintf_s(wchar_t *buffer, size_t capacity, size_t maxCount,
                            const wchar_t *format, ...);
#define _snwprintf_s mp4_snwprintf_s

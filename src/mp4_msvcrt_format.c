#include <windows.h>
#include <stdarg.h>
#include <wchar.h>

typedef int (__cdecl *MsvcrtVsnwprintf)(wchar_t *, size_t, const wchar_t *, va_list);

int __cdecl mp4_snwprintf_s(wchar_t *buffer, size_t capacity, size_t maxCount,
                            const wchar_t *format, ...) {
    HMODULE module = GetModuleHandleW(L"msvcrt.dll");
    MsvcrtVsnwprintf formatter = module
        ? (MsvcrtVsnwprintf)GetProcAddress(module, "_vsnwprintf") : NULL;
    va_list args;
    int result;
    (void)maxCount; /* The player passes _TRUNCATE at every call site. */
    if (!formatter || !buffer || !capacity || !format) {
        if (buffer && capacity) buffer[0] = L'\0';
        return -1;
    }
    va_start(args, format);
    result = formatter(buffer, capacity, format, args);
    va_end(args);
    buffer[capacity - 1] = L'\0';
    return result;
}

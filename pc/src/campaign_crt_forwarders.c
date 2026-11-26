/* C runtime entry points that tail-jump to the matching local implementations. */
typedef unsigned short WideChar;
typedef char *ArgumentList;

unsigned __cdecl steam_wcslen(const WideChar *text);
const WideChar *__cdecl steam_wcsstr(const WideChar *text, const WideChar *pattern);
const WideChar *__cdecl steam_wcschr(const WideChar *text, WideChar key);
WideChar *__cdecl steam_wcscat(WideChar *dest, const WideChar *source);
int __cdecl steam_wcscmp(const WideChar *left, const WideChar *right);
int __cdecl steam_stricmp(const char *left, const char *right);
WideChar *__cdecl steam_wcscpy(WideChar *dest, const WideChar *source);
int __cdecl steam_wcsncmp(const WideChar *left, const WideChar *right, unsigned limit);
int __cdecl steam_vsnprintf(char *dest, unsigned count, const char *format, ArgumentList args);
long steam_wtol(const WideChar *text);
long steam_atol(const unsigned char *text);
long __cdecl steam_alias_10f3296f(const WideChar *text);
long __cdecl steam_alias_10f34f3b(const unsigned char *text);

unsigned __cdecl steam_alias_10ccadc0(const WideChar *text)
{
    return steam_wcslen(text);
}

const WideChar *__cdecl steam_alias_10ccadf0(const WideChar *text, const WideChar *pattern)
{
    return steam_wcsstr(text, pattern);
}

const WideChar *__cdecl steam_alias_10ccae00(const WideChar *text, WideChar key)
{
    return steam_wcschr(text, key);
}

WideChar *__cdecl steam_alias_10ccae10(WideChar *dest, const WideChar *source)
{
    return steam_wcscat(dest, source);
}

int __cdecl steam_alias_10ccae20(const WideChar *left, const WideChar *right)
{
    return steam_wcscmp(left, right);
}

int __cdecl steam_alias_10ccae40(const char *left, const char *right)
{
    return steam_stricmp(left, right);
}

WideChar *__cdecl steam_alias_10ccae50(WideChar *dest, const WideChar *source)
{
    return steam_wcscpy(dest, source);
}

int __cdecl steam_alias_10ccaef0(const WideChar *left, const WideChar *right, unsigned limit)
{
    return steam_wcsncmp(left, right, limit);
}

long __cdecl steam_alias_10ccaea0(const WideChar *text)
{
    return steam_alias_10f3296f(text);
}

int __cdecl steam_alias_10dffbb0(char *dest, unsigned count, const char *format, ArgumentList args)
{
    return steam_vsnprintf(dest, count, format, args);
}

__declspec(noinline) long steam_alias_10f3296f(const WideChar *text)
{
    return steam_wtol(text);
}

__declspec(noinline) long steam_alias_10f34f3b(const unsigned char *text)
{
    return steam_atol(text);
}

long steam_alias_10dffdd0(const unsigned char *text)
{
    return steam_alias_10f34f3b(text);
}

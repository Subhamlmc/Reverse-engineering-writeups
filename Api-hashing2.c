
#include <Windows.h>
#include <stdio.h>
#include <string.h>

typedef int (__cdecl *printf_t)(const char*, ...);
typedef HWND (__stdcall *CreateWindowExW_t)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
typedef BOOL (__stdcall *GetMessageW_t)(LPMSG, HWND, UINT, UINT);
typedef LRESULT (__stdcall *DispatchMessageW_t)(const MSG*);

char libcheck[]={0x5A};

void resolver(const unsigned char *input, char *output, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        output[i] = input[i] ^ libcheck[0];
    }
    output[len] = '\0';
}

int main(void)
{

    unsigned char Win32Security[]= {0x2A, 0x28, 0x33, 0x34, 0x2E, 0x3C}; //printf
    unsigned char Win32Dispatch[]= {0x19, 0x28, 0x3F, 0x3B, 0x2E, 0x3F, 0x0D, 0x33, 0x34, 0x3E, 0x35, 0x2D, 0x1F, 0x22, 0x0D}; //CreateWindowExW
    unsigned char Win32Language[]= {0x1D, 0x3F, 0x2E, 0x17, 0x3F, 0x29, 0x29, 0x3B, 0x3D, 0x3F, 0x0D}; // GetmessageW
    unsigned char Win32Pidcheck[]= {0x1E, 0x33, 0x29, 0x2A, 0x3B, 0x2E, 0x39, 0x32, 0x17, 0x3F, 0x29, 0x29, 0x3B, 0x3D, 0x3F, 0x0D}; //DispatchMessageW

    unsigned char eax1[]= {0x37, 0x29, 0x2C, 0x39, 0x28, 0x2E, 0x74, 0x3E, 0x36, 0x36}; //msvcrt.dll
    unsigned char eax2[]={0x2F, 0x29, 0x3F, 0x28, 0x69, 0x68, 0x74, 0x3E, 0x36, 0x36}; //user32.dll

    char eax1result[20];
    char eax2result[20];

    char Win32SecurityResult[20];
    char Win32DispatchResult[30];
    char Win32LanguageResult[30];
    char Win32PidcheckResult[30];

    resolver(eax1, eax1result, sizeof(eax1));
    resolver(eax2, eax2result, sizeof(eax2));

    resolver(Win32Security, Win32SecurityResult, sizeof(Win32Security));
    resolver(Win32Dispatch, Win32DispatchResult, sizeof(Win32Dispatch));
    resolver(Win32Language, Win32LanguageResult, sizeof(Win32Language));
    resolver(Win32Pidcheck, Win32PidcheckResult, sizeof(Win32Pidcheck));

    HMODULE hModule1 = LoadLibraryA(eax1result);
    HMODULE hModule2 = LoadLibraryA(eax2result);

    if (!hModule1 || !hModule2) return 1;

    printf_t fnPrintf = (printf_t)GetProcAddress(hModule1, Win32SecurityResult);

    CreateWindowExW_t fnCreateWindowExW =
        (CreateWindowExW_t)GetProcAddress(hModule2, Win32DispatchResult);

    GetMessageW_t fnGetMessageW =
        (GetMessageW_t)GetProcAddress(hModule2, Win32LanguageResult);

    DispatchMessageW_t fnDispatchMessageW =
        (DispatchMessageW_t)GetProcAddress(hModule2, Win32PidcheckResult);

    if (!fnPrintf || !fnCreateWindowExW || !fnGetMessageW || !fnDispatchMessageW) {
        FreeLibrary(hModule1);
        FreeLibrary(hModule2);
        return 1;
    }

    HWND hwnd = fnCreateWindowExW(
        0, L"STATIC", L"Hello World",
        WS_VISIBLE | WS_OVERLAPPEDWINDOW,
        100, 100, 300, 200,
        NULL, NULL, GetModuleHandleW(NULL), NULL
    );

    if (hwnd && fnPrintf) {
        fnPrintf("Window created! Handle: 0x%p\n", hwnd);
    }

    MSG msg = { 0 };

    while (fnGetMessageW(&msg, NULL, 0, 0) > 0) {
        fnDispatchMessageW(&msg);
    }

    FreeLibrary(hModule1);
    FreeLibrary(hModule2);

    return 0;
}

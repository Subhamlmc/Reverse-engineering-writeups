
#include <stdio.h>
#include <windows.h>
#include <stdint.h>

typedef int (__cdecl *winlibterm)(const char*, ...);
typedef int (__cdecl *winlibget)(const char*, ...);

uint32_t fmgd(const char* str)
{
    uint32_t hash = 5381;

    while (*str)
    {
        hash = hash * 33 + (unsigned char)*str;
        str++;
    }

    return hash;
}

int main(void)
{
    HMODULE hDll = LoadLibraryA("msvcrt.dll");

    if (!hDll)
    {
        printf("Error loading msvcrt.dll: %lu\n", GetLastError());
        return 1;
    }

    winlibterm pprintf =
        (winlibterm)GetProcAddress(hDll, "printf");

    winlibget pscanf =
        (winlibget)GetProcAddress(hDll, "scanf");

    if (!pprintf || !pscanf)
    {
        printf("GetProcAddress failed: %lu\n", GetLastError());

        if (!pprintf)
            printf("printf export not found\n");

        if (!pscanf)
            printf("scanf export not found\n");

        FreeLibrary(hDll);
        return 1;
    }

    uint32_t printfHash = fmgd("printf");
    uint32_t scanfHash = fmgd("scanf");

    int a, b;

    pprintf("Enter first number: ");
    if (pscanf("%d", &a) != 1)
    {
        pprintf("Invalid input\n");
        FreeLibrary(hDll);
        return 1;
    }

    pprintf("Enter second number: ");
    if (pscanf("%d", &b) != 1)
    {
        pprintf("Invalid input\n");
        FreeLibrary(hDll);
        return 1;
    }

    int result = a + b;

    pprintf("Sum: %d\n", result);

    FreeLibrary(hDll);
    return 0;
}

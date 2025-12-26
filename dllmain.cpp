// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"


DWORD APIENTRY LateInit(LPVOID) {
    while (!AreAllBoundariesNonZero())
        Sleep(500);
    LateInitPatches();
    Logging("Late Patch Successful!\n");
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    {
        ClearLog();
        Logging("NoBoundaryLimitsEnhanced v1.0 -- Chiheb-Bacha\n");

        SetIsEnhanced();
        InitPointers();
        InitGlobals();

        HookGetSpeedVFuncs();
        InitializeGame();

        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, LateInit, nullptr, 0, nullptr);
        
        break;
    }
    }
    return TRUE;
}


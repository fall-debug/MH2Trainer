#include <Windows.h>
#include <cstdio>
#include <cstdlib>

int bEnableMod = 1;
int bGodMode = 1;
int bInfiniteStamina = 1;
int bInfiniteAmmo = 1;
int bOneHitKill = 1;
int bAlwaysHiddenInShadow = 1;
int iToggleKey = 0x76;

void LoadConfig()
{
    const char* iniPath = ".\\MH2Trainer.ini";

    bEnableMod = GetPrivateProfileIntA("General", "bEnableMod", 1, iniPath);
    bGodMode = GetPrivateProfileIntA("Cheats", "bGodMode", 1, iniPath);
    bInfiniteStamina = GetPrivateProfileIntA("Cheats", "bInfiniteStamina", 1, iniPath);
    bInfiniteAmmo = GetPrivateProfileIntA("Cheats", "bInfiniteAmmo", 1, iniPath);
    bOneHitKill = GetPrivateProfileIntA("Cheats", "bOneHitKill", 1, iniPath);
    bAlwaysHiddenInShadow = GetPrivateProfileIntA("Cheats", "bAlwaysHiddenInShadow", 1, iniPath);

    char keyBuffer[16];
    GetPrivateProfileStringA("Controls", "iToggleKey", "0x76", keyBuffer, sizeof(keyBuffer), iniPath);
    iToggleKey = static_cast<int>(strtol(keyBuffer, nullptr, 0));
}

void Init()
{
    LoadConfig();

    if (bEnableMod == 0)
        return;

    Sleep(2000);

    bool isTrainerActive = true;

    while (true)
    {
        if (GetAsyncKeyState(iToggleKey) & 1)
        {
            isTrainerActive = !isTrainerActive;
            Sleep(200);
        }

        if (isTrainerActive)
        {
            if (bGodMode == 1)
            {
                // Area Memory Patching God Mode (Ganti 0x00000000 dengan alamat memori darah Manhunt2.exe)
            }
            if (bInfiniteStamina == 1)
            {
                // Area Memory Patching Stamina
            }
            if (bInfiniteAmmo == 1)
            {
                // Area Memory Patching Ammo
            }
            if (bOneHitKill == 1)
            {
                // Area Memory Patching One-Hit Kill
            }
            if (bAlwaysHiddenInShadow == 1)
            {
                // Area Memory Patching Shadow Stealth
            }
        }

        Sleep(10);
    }
}

BOOL WINAPI DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)Init, nullptr, 0, nullptr);
    }
    return TRUE;
}

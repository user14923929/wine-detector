#include <windows.h>
#include <stdio.h>

static int is_wine_or_proton(char *info, size_t infolen) {
    HMODULE ntdll = GetModuleHandleA("ntdll.dll");
    if (ntdll) {
        FARPROC wine_get_version = GetProcAddress(ntdll, "wine_get_version");
        if (wine_get_version) {
            typedef const char *(*wine_get_version_t)(void);
            const char *ver = ((wine_get_version_t)wine_get_version)();

            char proton_ver[256] = {0};
            char steam_appid[256] = {0};
            int has_proton = GetEnvironmentVariableA("PROTON_VERSION", proton_ver, sizeof(proton_ver)) > 0;
            int has_steam  = GetEnvironmentVariableA("SteamGameId", steam_appid, sizeof(steam_appid)) > 0;

            if (has_proton || has_steam) {
                snprintf(info, infolen,
                         "Proton detected (Wine %s)\n\n"
                         "SteamGameId: %s\n"
                         "PROTON_VERSION: %s",
                         ver,
                         has_steam ? steam_appid : "n/a",
                         has_proton ? proton_ver : "n/a");
            } else {
                snprintf(info, infolen, "Wine detected\n\nWine version: %s", ver);
            }
            return 1;
        }
    }

    /* Fallback: registry check */
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Wine", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegCloseKey(hKey);
        snprintf(info, infolen, "Wine detected\n\n(via HKCU\\Software\\Wine registry key)");
        return 1;
    }
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software\\Wine", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegCloseKey(hKey);
        snprintf(info, infolen, "Wine detected\n\n(via HKLM\\Software\\Wine registry key)");
        return 1;
    }

    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hInstance; (void)hPrevInstance; (void)lpCmdLine; (void)nCmdShow;

    char info[1024];
    if (is_wine_or_proton(info, sizeof(info))) {
        MessageBoxA(NULL, info, "Wine/Proton Detector", MB_OK | MB_ICONINFORMATION);
    } else {
        MessageBoxA(NULL,
                    "No Wine or Proton detected.\n\nThis appears to be genuine Windows.",
                    "Wine/Proton Detector", MB_OK | MB_ICONINFORMATION);
    }
    return 0;
}
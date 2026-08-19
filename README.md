# Wine/Proton Detector

A tiny standalone Windows GUI application that detects whether it is running
under Wine or Proton, and shows the result in a message box.

## How detection works

1. Looks up the `wine_get_version` export in `ntdll.dll`. Genuine Windows
   never exports this symbol; Wine always does.
2. If Wine is detected, checks the `PROTON_VERSION` and `SteamGameId`
   environment variables to distinguish plain Wine from a Proton prefix.
3. Fallback: checks for the `HKCU\Software\Wine` / `HKLM\Software\Wine`
   registry key, in case the export lookup fails on some exotic build.

## Requirements

- A C compiler targeting Windows (MinGW-w64 or MSVC)
- Win32 API headers (included with both toolchains above)

No external dependencies, no runtime DLLs beyond the standard Windows ones.

## Building on Linux (cross-compile with MinGW-w64)

```bash
# For Debian-based distributions:
sudo apt install mingw-w64

# For Arch Linux-based distributions:
sudo pacman -S mingw-w64-gcc

x86_64-w64-mingw32-gcc -O2 -mwindows -o wine_detect.exe wine_detect.c \
    -static -static-libgcc
```

- `-mwindows` builds a GUI subsystem executable (no console window).
- `-static -static-libgcc` statically links the MinGW runtime, so the
  resulting `.exe` has no external DLL dependencies.

For a 32-bit build, use `i686-w64-mingw32-gcc` instead.

## Building on Windows

### With MinGW-w64 (MSYS2)

```bash
gcc -O2 -mwindows -o wine_detect.exe wine_detect.c -static -static-libgcc
```

### With MSVC (Developer Command Prompt)

```cmd
cl /O2 wine_detect.c /link /SUBSYSTEM:WINDOWS user32.lib advapi32.lib
```

- `/SUBSYSTEM:WINDOWS` builds a GUI executable.
- `user32.lib` provides `MessageBoxA`; `advapi32.lib` provides the
  registry functions (`RegOpenKeyExA`, `RegCloseKey`).

## Running

Just double-click `wine_detect.exe`, or run it from a terminal. A message
box appears immediately with the detection result — no console output.

## License

See `LICENSE`.

# Building MicVault from source

This is the complete source of MicVault (VST3 and standalone app, Windows),
under the GNU AGPLv3 (see `LICENSE`).

## What you need

- Visual Studio 2022 or its Build Tools (C++ desktop workload), CMake 3.22+
- **JUCE 9.0.1** in `_tools/JUCE`:
  `git clone --branch 9.0.1 --depth 1 https://github.com/juce-framework/JUCE _tools/JUCE`
  (or pass `-DMICVAULT_JUCE_DIR=<path>`)
- The Microsoft WebView2 SDK NuGet package (JUCE finds it in the NuGet cache):
  `nuget install Microsoft.Web.WebView2 -Version 1.0.3485.44 -OutputDirectory "$env:LOCALAPPDATA\PackageManagement\NuGet\Packages"`

## Build and test

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --target MicVault_All MicVaultTests
build/plugins/MicVault/MicVaultTests_artefacts/Release/MicVaultTests.exe
node plugins/MicVault/Tests/ui_page_test.mjs build/plugins/MicVault/MicVault_artefacts/Release/Standalone/MicVault.exe
```

`MicVaultTests` measures the curve and the harmonics of every microphone and
checks every control. `ui_page_test.mjs` (Node 22+) works the real page.

## Page and microphones

The microphones are in `plugins/MicVault/Source/CatalogData.h`. After changing
them or `Source/ui/index.template.html`, run
`node plugins/MicVault/Source/ui/assemble.js` (it reads JUCE from `_tools/JUCE`).

The installer is `plugins/MicVault/Installer/MicVault.iss` (Inno Setup 6).

# Stellarium Dynamic Plugin Template

This repository is a minimal, visible example for building a standalone
dynamic plug-in with the companion Stellarium Qt 6/MSVC Windows SDK. It does
not require the Stellarium source tree or a local Stellarium build.

The example implements the SDK's supported `StelModule` and
`StelPluginInterface` surface. Its **Configure** button opens a normal Qt
dialog, so it does not depend on private Stellarium rendering or GUI headers.

## Binary compatibility

A plug-in binary works only with the exact Stellarium package and SDK for
which it was built. These must all match:

- Stellarium release and package build
- Windows architecture
- MSVC compiler toolset
- exact Qt version
- Release configuration
- dynamic MSVC runtime (`/MD`)

The first SDK prototype targets Qt 6.9.3, MSVC 2022 toolset v143, and Windows
x64. The official Stellarium 26.2 installer did not contain this SDK. Read the
extracted SDK's `README.md` and
`share/stellarium/plugin-sdk/StellariumPluginBuildInfo.json` for the exact
Stellarium and toolchain requirements of the package you use. Rebuild the
plug-in for every supported Stellarium package.

## Requirements

Install the following before opening the project:

1. The official Stellarium Windows package that matches the SDK.
2. Its companion plug-in SDK ZIP. Move or rename the ZIP's top-level folder
   to a short path such as `C:\StellariumSDK`. That SDK root must directly
   contain `README.md` and the `bin`, `include`, `lib`, and `share` folders.
   Before extracting, compare `certutil -hashfile <SDK ZIP> SHA256` with the
   published `.sha256` file. This detects corruption or modification, but an
   unsigned checksum does not authenticate the publisher.
3. Visual Studio 2022 or Build Tools 2022 with **Desktop development with
   C++**, including the v143 toolset and a Windows SDK.
4. The exact Qt version named by the SDK, built for MSVC and the same
   architecture. For the current x64 proof of concept, select
   `Qt 6.9.3 > MSVC 2022 64-bit` and Qt Creator in the Qt Online Installer.
5. CMake 3.21 or newer.

Do not use a MinGW, clang-cl, Qt 5, or differently versioned Qt kit. Select
Release, not Debug or RelWithDebInfo.

## Build with Qt Creator

1. Start Qt Creator and choose **File > Open File or Project**.
2. Open this repository's top-level `CMakeLists.txt`.
3. On **Configure Project**, select only the matching kit, currently
   **Desktop Qt 6.9.3 MSVC2022 64bit**, and select **Release**.
4. Choose **Configure Project**. The first configure may report that it could
   not find Stellarium; that is expected until the SDK location is added.
5. Open **Projects > Build Settings**. Under **CMake > Initial
   Configuration**, choose **Add > Directory** and enter:

   ```text
   Key:   Stellarium_DIR
   Value: C:\StellariumSDK\lib\cmake\Stellarium
   ```

   If you kept the SDK's original folder name or location, use its actual
   `<SDK root>\lib\cmake\Stellarium` path instead.

6. Choose **Run CMake**, then **Build > Build Project
   "DynamicPluginTemplate"**.

The result is:

```text
<Qt Creator build directory>\bin\libDynamicPluginTemplate.dll
```

If Qt Creator previously configured the project as Debug or with another kit,
delete that build directory or choose **Build > Clear CMake Configuration**
and configure a fresh Release build.

## Command-line alternative

Run these commands from an **x64 Native Tools Command Prompt for VS 2022**,
adjusting the Qt and SDK paths:

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 ^
  -DCMAKE_CONFIGURATION_TYPES=Release ^
  -DCMAKE_PREFIX_PATH=C:\Qt\6.9.3\msvc2022_64 ^
  -DStellarium_DIR=C:\StellariumSDK\lib\cmake\Stellarium
cmake --build build --config Release
```

The SDK deliberately stops configuration when the compiler, architecture,
Qt version, MSVC runtime, or build configuration does not match.

## Install and use the example

Close Stellarium before replacing a plug-in DLL. Create this directory:

```text
%APPDATA%\Stellarium\modules\DynamicPluginTemplate
```

For a Qt Creator build, open the build directory shown under **Projects >
Build Settings** and copy only
`bin\libDynamicPluginTemplate.dll` to that module directory.

For the command-line build described above, run either:

```bat
copy build\bin\libDynamicPluginTemplate.dll ^
  "%APPDATA%\Stellarium\modules\DynamicPluginTemplate\"
```

or the equivalent CMake install command:

```bat
cmake --install build --config Release --prefix "%APPDATA%\Stellarium"
```

Do **not** copy the SDK's `stelMain.dll`, Qt DLLs, or `stelMain.lib` into the
module directory. Stellarium must use the runtime files supplied by its
matching official installation.

Start that Stellarium package, open **Configuration [F2] > Plugins**, select
**Dynamic Plugin Template**, enable **Load at startup**, and restart
Stellarium. Return to the plug-in page and choose **Configure** to open the
example dialog.

If the plug-in is missing or cannot load, verify the directory and DLL name,
then open **Help [F1] > Log**. A loader error usually means that the Stellarium
package, SDK, Qt version, architecture, toolset, or build configuration does
not match.

## License

This example is distributed under GNU GPL version 2 or later. See `LICENSE`.

# CopyLevelInfo Reborn — Android

First development build / source prototype for Geometry Dash Android.

## Target

- Geode Android launcher: 1.9.1 (Geode v6.0.0)
- Geometry Dash: 2.2091
- ABI: Android arm64 (`android64`)
- Desktop targets are intentionally not configured in `mod.json`.

## What this prototype does

When an online level information page opens, it adds a `COPY INFO` button.
Pressing it copies these fields together:

- Level name
- Level ID
- Creator name

The code reads the fields from `GJGameLevel` and uses Geode's clipboard helper.

## Important status

This is **source code, not a compiled `.geode` mod yet**. It has not been compiled or tested on a device. The first build is intended to reveal any SDK/API mismatches before installation.

## Build requirements

The official Geode Android build flow requires:

1. Geode CLI and the Geode SDK.
2. Android NDK configured as `ANDROID_NDK_ROOT`.
3. Android Geode binaries installed for `android64`.
4. Run `geode build -p android64`.

Official instructions:
https://docs.geode-sdk.org/#/getting-started/create-mod

For a phone-only workflow, compiling directly in Termux is possible but resource-heavy and requires several GB of free storage. This project includes `.github/workflows/android-build.yml`, which uses the official `geode-sdk/build-geode-mod` GitHub Action to build only Android64 in the cloud. After uploading the project to a GitHub repository, open the Actions tab and download the `CopyLevelInfo-Reborn-Android64` artifact from the successful run.

## Project files

- `mod.json` — Android-only target and mod metadata.
- `CMakeLists.txt` — Geode CMake project.
- `src/main.cpp` — level-info hook, button, and clipboard action.

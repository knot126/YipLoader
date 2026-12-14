<img src="logo/yiploader_powered.png" style="width: 100%"/>

# YipLoader

YipLoader is a mod loader for Android games. It loads before the game's native library and uses a custom ELF loader and hooking library, Leaf, to provide the minimum needed tools to modify games at runtime on even the newest versions of Android (as of Android 16).

## Supported Games

YipLoader is a very early fork of KnShim, so it should support those games to a very limited extent (keep in mind YipLoader doesn't provide anything by default, unlike KnShim).

## Building

Install the Android NDK version r10d or later, then build using:

```
ndk-build
```

You can download old versions of the Android NDK from [the Internet Archive](https://web.archive.org/web/*/dl.google.com/android/ndk/*).

## PC

YipLoader can load the x86 version of a given game on x86 Linux. Windows support is coming soon hopefully.

### Dependencies

Arch Linux:

```sh
sudo pacman -Syu lib32-libpulse
```

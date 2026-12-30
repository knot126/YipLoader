<img src="logo/yiploader_powered.png" style="width: 100%"/>

# YipLoader

YipLoader is a (semi-)generic mod loader for older Android games, on both Android itself and PC. It loads before the game's native library and uses a custom ELF loader and hooking library, Leaf, to provide the minimum needed tools to modify games at runtime on even the newest versions of Android (as of Android 16).

Given the nature of the porting and modding scene right now, I should point out that YipLoader is 100% ~~foxxo~~ human-made work.

## Building

### Android

Install the Android NDK version r10d or later, then build using:

```
ndk-build
```

You can download old versions of the Android NDK from [the Internet Archive](https://web.archive.org/web/*/dl.google.com/android/ndk/*).

### PC

On PC, YipLoader allows special, game-specific mods called *compatibility modules* to be created, which let Android games run near-natively on Linux and Windows by emulating only the APIs they need.

Currently the build process for PC is quite arcane (see `build-pc.py`), mainly because I hate every build system.

#### GLFW

If you really want to build from source right now, copy a 32-bit GLFW3 static library to a new folder called `pc-static-libraries` along with the GLFW3 headers into `pc-static-libraries/include`. As long as you have a supported compiler installed it should "just build" on Linux.

## Dependencies on PC

### Arch Linux

```sh
sudo pacman -Syu lib32-libpulse
```

## The Asterisks

- YipLoader contains no emulation code, and most likely never will as it's meant to be native, so you
  need an x86 binary to run on an x86 PC. Thankfully, there are many Android games that ship or have
  shipped with x86 (and even x86_64!) binaries.
- Please note we don't recommend creating compatibility modules right now - they're a new feature,
  the API is unstable, and we might change how things work while we figure out the best way to do things.
  The Smash Hit (2014) module that currently ships with this repo should be considered the "test bed"
  module.

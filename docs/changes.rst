=========
Changelog
=========

Release 0.2.0
=============

*23 December 2026*

.. warning::
   
   This release breaks compatibility with mods built for prior versions of
   YipLoader.

- Added the ability to load games on PC (Windows and Linux) by way of
  `Compatibility Modules <csm.html>`__.
- Mods can now be loaded on PC as well. Please note that mods are always native
  libraries, so they will have to be rebuilt to work with PC.
- Added Detours as a new hooking method: :func:`YipDetourFunction`,
  :func:`YipDetourFunctionAt`, :func:`YipDetourFunctionPointer` and
  :func:`YipDetourSwap`
- Added support for PLT hooks: :func:`YipHookPLT`
- On Android, YipLoader can now be built against NDK r10d's default compilers
  instead of NDK r18c's.
- Mods should no longer link against YipLoader directly. They should now instead
  include a header which declares function pointers to all exposed YipLoader
  functionality, which YipLoader will fill with the correct function addresses
  automatically.
- Removed ``YipGetAndroidAppStruct()``, ``YipGetLeafInstance()``,
  ``YipGetGameName()`` and ``YipGetModList()``. For the former two, you
  can now use the YipModInfo struct that's passed to ``mod_init``. As for the
  others, we are not confident about publishing an interface to those things
  right now.

Release 0.1.3
=============

*21 September 2026*

- Fixed a bug causing YipLoader to crash instead of produce sane debug output
  when a game's main library is not present.

Release 0.1.1
=============

*22 July 2026*

- Added :func:`YipAllocate`

Release 0.1.0
=============

*8 June 2026*

- First release

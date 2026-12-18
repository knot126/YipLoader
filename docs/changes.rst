=========
Changelog
=========

Release 0.2.0
=============

*Upcoming*

.. warning::
   
   This release breaks compatibility with mods built for prior versions of
   YipLoader.

- Added the ability to load games on PC (Windows and Linux) by way of
  `Compatibility Modules <csm.html>`__.
- Mods can now be loaded on PC as well. Please note that mods are always native
  libraries, so they will have to be rebuilt to work with PC.
- Removed ``YipGetGameName()``, ``YipGetAndroidAppStruct()``,
  ``YipGetLeafInstance()``, and ``YipGetModList()``. For the former three, you
  can now use the YipModInfo struct that's passed to ``mod_init``. As for the
  mod list, the format of the mod list has changed internally from a linked
  list to an array and we are not confident about publishing an interface to it
  as it might change more.
- On Android, YipLoader is now built against NDK r10d's default compilers
  instead of NDK r18c.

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

# Android Definitions

This folder contains header files that define Android's native data types, which
are sometimes needed in order to translate between them and the native types of
the system (e.g. in the case that the ABIs are not compatible).

The most notable exmaple for us is pthreads, which passes around structs that
are not entirely opaque since the size must be known, and they are smaller on
Android. This leads to profound memory corruption if not handled carefully.

## Notes

- The `android.h` header should include all of the other headers.
- Some structures that are meant to be opaque are also defined here for our
  own use, though they should probably be moved out since they're meant to be
  opaque in the first place.
- EGL is special in that we don't actually use it (it's only here as a stub)
  and it's a big library, so we just always include the android `egl.h` and
  `eglplatform.h`; these depend on `khrplatform.h` which has the potential to
  be in conflict with the version used for OpenGL loading, so we have chosen to
  require that GLAD's `khrplatform.h` is included before any of the EGL headers.

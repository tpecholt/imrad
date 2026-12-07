# ghc::filesystem (vendored for the Android port)

Single-header drop-in replacement for `std::filesystem`.

* Upstream: https://github.com/gulrak/filesystem
* Commit: `3812f8a6f31ed67d32272ac33fe2b85c6b2c947e` (2026-09-14)
* Header version: `GHC_FILESYSTEM_VERSION 10517L`
* License: MIT (see `LICENSE`)

## Why it is here

The Android build must stay buildable with old NDKs (r17 as requested for the
port). libc++ only ships `std::filesystem` starting with **NDK r22**, so all
`fs::` uses in ImRAD would fail to link on r17.

`src/utils.h` therefore does this:

```cpp
#if defined(ANDROID) || !defined(__cpp_lib_filesystem)
  #include <ghc/filesystem.hpp>
  namespace fs = ghc::filesystem;
#else
  #include <filesystem>
  namespace fs = std::filesystem;
#endif
```

This header is a single file and is only compiled on platforms that need it.

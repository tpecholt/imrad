// Describes what gets unpacked into the app's writable root directory on
// first start (see src/app/platform_android.cpp).
//
// Kept in its own header because both the Gradle build (to decide whether to
// re-unpack after an update) and the C++ asset unpacker use it.
#pragma once

// Bumped whenever style/ or template/ change in a way that should refresh the
// copy on an already installed device.
#define IMRAD_ASSETS_VERSION "1"

// Version string baked into the app, mirrors CMAKE_PROJECT_VERSION in the
// desktop build. The Gradle build passes -DIMRAD_VERSION=... to avoid
// depending on the CMake configure_file step.
#ifndef IMRAD_VERSION_STR
#define IMRAD_VERSION_STR "0.10-WIP"
#endif

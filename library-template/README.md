[LibraryName][repo-home] is a \<native/Qt> library allowing to \<brief description>.

> [!TIP]
> Latest development/pull requests will be committed into `main` branch.  
> Each stable release have their dedicated branch:
> - `1.0.x`: branch `dev/1.0`
> - `1.1.x`: branch `dev/1.1`
> - etc...

**Table of contents :**
- [1. Library details](#1-library-details)
  - [1.1. Features](#11-features)
  - [1.2. Supported platforms](#12-supported-platforms)
    - [1.2.1. Status](#121-status)
    - [1.2.2. Specific behaviours](#122-specific-behaviours)
- [2. Requirements](#2-requirements)
  - [2.1. C++ Standards](#21-c-standards)
  - [2.2. Dependencies](#22-dependencies)
- [3. How to build](#3-how-to-build)
  - [3.1. CMake Usage](#31-cmake-usage)
    - [3.1.1. Find library](#311-find-library)
    - [3.1.2. Link library](#312-link-library)
    - [3.1.3. Install library](#313-install-library)
  - [3.2. CMake options](#32-cmake-options)
  - [3.3. Run tests](#33-run-tests)
- [4. How to use](#4-how-to-use)
  - [4.1. Usage](#41-usage)
  - [4.2. Library version](#42-library-version)
    - [4.2.1. Compatibility](#421-compatibility)
    - [4.2.2. Compilation time](#422-compilation-time)
    - [4.2.3. Runtime](#423-runtime)
- [5. Documentation](#5-documentation)
- [6. License](#6-license)

# 1. Library details
## 1.1. Features

- _Provide library details here_
- _Provide informations about available and unavailable features (what can be do, what can't)_

## 1.2. Supported platforms
### 1.2.1. Status

- _Useful if cross-platform to track current implementation status or the supported/planned/rejected backend_

### 1.2.2. Specific behaviours

- _Because sometimes you can't escape some specific platforms/versions quirks_

# 2. Requirements
## 2.1. C++ Standards

This library requires at least **C++ 17** standard

## 2.2. Dependencies

_A "dependencies" section example_

Below, list of required dependencies:

| Dependencies | VCPKG package | Comments |
|:-:|:-:|:-:|
| [Qt][qt-official] | / | Compatible with **Qt6.x**<br>Compatible with **Qt5.15.x** |
| Native APIs | / | Please refer to section [supported platform][anchor-platforms] for more details |

> [!NOTE]
> Dependency manager [VCPKG][vcpkg-tutorial] is not mandatory, this is only a note to be able to list needed packages

# 3. How to build
## 3.1. CMake Usage
### 3.1.1. Find library

This library can be retrieved by two ways:
- **As an embedded library**: library is put in a subdirectory of your project (like a _git submodule_ for example). In the **root** CMakeLists, add instructions :
```cmake
add_subdirectory(mylibraryid) # Or if library is put in a folder "dependencies" : add_subdirectory(dependencies/mylibraryid)
```

- **As an installed library**: library has been installed (see [install library][anchor-cmake-install] section). In the **application/library** CMakeLists, add instructions (`<install-dir>` must be part of `CMAKE_PREFIX_PATH`) :
```cmake
find_package(mylibraryid REQUIRED)
```

### 3.1.2. Link library

Whatever the way used to retrieve the library, its target is named `mylibraryid::mylibraryid`. In the **application/library** CMakeLists, add instructions :
```cmake
# Link needed libraries
target_link_libraries(${PROJECT_NAME} PRIVATE mylibraryid::mylibraryid)
```

### 3.1.3. Install library

Installation is only performed on explicit call (see option `LIBRARYNAME_INSTALL` in [CMake options][anchor-cmake-opts]) :
```shell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cmake --install build --config Release --prefix <install-dir>
```

> [!NOTE]
> `--config` is needed by multi-configuration generators (like _Visual Studio_), `CMAKE_BUILD_TYPE` is used by others (like _Ninja_ or _Makefiles_). Using both allow to have commands working with all generators.

Installed files are:
- `<install-dir>/bin/`: Shared library (Windows `.dll`)
- `<install-dir>/lib/`: Shared library (Linux `.so`, macOS `.dylib`), import library (Windows `.lib`) or static library (`.a`, Windows `.lib`)
- `<install-dir>/include/mylibraryid/`: Public headers
- `<install-dir>/lib/cmake/mylibraryid/`: CMake package files, used by `find_package()`

> [!NOTE]
> _Debug_ binaries use a `d` suffix (example: `mylibraryidd.dll`), so _Debug_ and _Release_ versions can be installed in the same directory (same convention than _Qt_).

## 3.2. CMake options

This library provide some **CMake** build options:
- `LIBRARYNAME_INSTALL`: Enable install rules (`cmake --install`). Default to `ON` when library is the main project, `OFF` when used via `add_subdirectory()` (avoid to install library headers/binaries along with parent project).
- `LIBRARYNAME_BUILD_TESTS`: Enable build of unit tests (require [GoogleTest][gtest-repo]). Default to `ON`.
- `LIBRARYNAME_BUILD_SHARED`: Build as shared library. Default to value of `BUILD_SHARED_LIBS` if set, `ON` otherwise.
- _add here your custom CMake library options, for each, add: the name, the default value, when to use and what consequences_

## 3.3. Run tests

```shell
cmake -B build -DCMAKE_BUILD_TYPE=Release -DLIBRARYNAME_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build --build-config Release --output-on-failure
```

# 4. How to use
## 4.1. Usage

_An "usage" section example_

Please refer to `myns::MyClass` class documentation for more details.

## 4.2. Library version
### 4.2.1. Compatibility

This library use the [PImpl Idiom][pimpl-doc-cpp] in order to preserve _ABI compatibility_ (_Qt wiki_ also have a [great tutorial on the PImpl idiom][pimpl-doc-qt]).  
So only **major** release (this project use the [semantic versioning][semver-home]) _should_ break the ABI.

### 4.2.2. Compilation time

In order to easily check at compilation time library version (to manage compatibility between multiple versions for example), macro `LIBRARYNAME_VERSION_ENCODE` (defined inside _library_global.h_ file) can be used:
```cpp
#if LIBRARYNAME_VERSION >= LIBRARYNAME_VERSION_ENCODE(2,0,0)
    // Do stuff for version 2.0.0 or higher
#else
    // Do stuff for earlier versions
#endif
```

### 4.2.3. Runtime

Since library header used during final application build could differ from the actual library version, it is recommended to use the method:
```cpp
#include "mylibraryid/libnametypes.h"

const auto libSemver = myns::getLibraryVersion(); // Example: "QVersionNumber" for Qt-based library, "std::string" for native one
```

# 5. Documentation

All classes/methods has been documented with [Doxygen][doxygen-official] utility and automatically generated at [online website documentation][repo-doc-web].

> [!NOTE]
> This repository contains two kinds of documentation:
> - **Public API:** Available via [online website documentation][repo-doc-web] or locally via Doxyfile `docs/fragments/Doxyfile-public-api.in`
> - **Internal:** Available locally only via `docs/fragments/Doxyfile-internal.in`

To generate documentation locally, we can use:
```shell
doxygen ./docs/fragments/Doxyfile-name
```
> [!TIP]
> You can also load the _Doxyfile_ into _Doxywizard_ (Doxygen GUI) and run generation.

# 6. License

This library is licensed under [MIT license][repo-license-url].

<!-- Anchor of this page -->
[anchor-platforms]: #12-supported-platforms
[anchor-cmake-opts]: #32-cmake-options
[anchor-cmake-install]: #313-install-library

<!-- Links of this repository -->
[repo-home]: https://github.com/username/projectname
[repo-doc-web]: https://username.github.io/projectname/
[repo-license]: LICENSE.md
[repo-license-url]: https://github.com/username/projectname/LICENSE.md

<!-- External links -->
[doxygen-official]: https://www.doxygen.nl/index.html

[gtest-repo]: https://github.com/google/googletest

[qt-official]: https://www.qt.io/

[vcpkg-tutorial]: https://github.com/legerch/develop-memo/tree/master/Toolchains/Build%20systems/VCPKG

[semver-home]: https://semver.org
[pimpl-doc-cpp]: https://en.cppreference.com/w/cpp/language/pimpl
[pimpl-doc-qt]: https://wiki.qt.io/D-Pointer
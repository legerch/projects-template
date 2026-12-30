[AppName][repo-home] is a _Qt application_ allowing to \<brief description>.

> [!TIP]
> Latest development/pull requests will be committed into `main` branch.  
> Each stable release have their dedicated branch:
> - `1.0.x`: branch `dev/1.0`
> - `1.1.x`: branch `dev/1.1`
> - etc...

**Table of contents :**
- [1. Application details](#1-application-details)
  - [1.1. Features](#11-features)
  - [1.2. Supported platforms](#12-supported-platforms)
    - [1.2.1. Status](#121-status)
    - [1.2.2. Specific behaviours](#122-specific-behaviours)
- [2. Requirements](#2-requirements)
  - [2.1. C++ Standards](#21-c-standards)
  - [2.2. Dependencies](#22-dependencies)
- [3. How to build](#3-how-to-build)
  - [3.1. CMake Usage](#31-cmake-usage)
  - [3.2. CMake options](#32-cmake-options)
  - [3.3. Translations](#33-translations)
- [4. How to use](#4-how-to-use)
  - [4.1. Usage](#41-usage)
  - [4.2. Application data](#42-application-data)
  - [4.3. Application version](#43-application-version)
    - [4.3.1. Compilation time](#431-compilation-time)
- [5. License](#5-license)

# 1. Application details
## 1.1. Features

- _Provide application details here_
- _Provide informations about available and unavailable features (what can be do, what can't)_

## 1.2. Supported platforms
### 1.2.1. Status

- _Useful if cross-platform to track current implementation status or the supported/planned/rejected backend_

### 1.2.2. Specific behaviours

- _Because sometimes you can't escape some specific platforms/versions quirks_

# 2. Requirements
## 2.1. C++ Standards

This application requires at least **C++ 17** standard

## 2.2. Dependencies

_A "dependencies" section example_

Below, list of required dependencies:

| Dependencies | VCPKG package | Comments |
|:-:|:-:|:-:|
| [Qt][qt-official] | / | Compatible with **Qt6.8** or higher<br>Compatible with **Qt5.15.x** |

> [!NOTE]
> Dependency manager [VCPKG][vcpkg-tutorial] is not mandatory, this is only a note to be able to list needed packages

# 3. How to build
## 3.1. CMake Usage

This application use **CMake** as build-system, build it from repository root folder:
```shell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
Application executable (and its dependencies) will be available in `build/bin/` folder.

## 3.2. CMake options

This application provide some **CMake** build options:
- _add here your custom CMake applicaion options, for each, add: the name, the default value, when to use and what consequences_

## 3.3. Translations

Application translations source files (`.ts`, named `<PRJ_ID>_<language>.ts`) are available in `appname/i18n/` folder, they are compiled during build (only when modified) and embedded into application. Application language is chosen at startup according to system language (english is used if language isn't supported).

To update translations files with new strings from sources (existing translations are kept):
```shell
cmake --build build --target myappid_lupdate
```

> [!TIP]
> From **Qt Creator**, no need to know the build folder: open the _Locator_ (`Ctrl+K`), type `cm myappid_lupdate` (or simply `cm lupdate`) then press `Enter`.  
> _Qt Linguist_ is available in Qt installation folder: `<qt-install>/<qt-version>/<compiler>/bin/linguist` (no shortcut is created by Qt installer).

Then open updated `.ts` files with _Qt Linguist_ to translate new strings.

To add a new language, add it to `PROJECT_TRANSLATIONS_LANGUAGES` list in `appname/CMakeLists.txt`, then run command above: associated `.ts` file will be created.

> [!NOTE]
> With **Qt5**, this command must be run before building the application: build fails otherwise (`.ts` file missing).  
> With **Qt6**, `.ts` file is automatically created during build if missing.

# 4. How to use
## 4.1. Usage

_An "usage" section example_

## 4.2. Application data

| Data | Windows | MacOS | Linux | Notes |
|:-:|:-:|:-:|:-:|:-|
| User data: `logs/` folder | `%LOCALAPPDATA%/mycompanyid/myappid` | `~/Library/Application Support/mycompanyid/myappid` | `~/.local/share/mycompanyid/myappid` | Specific to each user and always writable |
| Shared data: writable by all users | `%ProgramData%/mycompanyid/myappid` | `/Library/Application Support/mycompanyid/myappid` | `/var/lib/mycompanyid/myappid` | Not created by the application: installer must create it and set its write permissions |
| Application data: files of `appname/data/` | `<app-dir>/data` | `<bundle>/Contents/Resources` | `<app-dir>/../share/mycompanyid/myappid` | Deployed during build, must be distributed with the application and never modified by it: replace them when updating the application |
| Cache: files that can be created or downloaded again | `%LOCALAPPDATA%/mycompanyid/myappid/cache` | `~/Library/Caches/mycompanyid/myappid` | `~/.cache/mycompanyid/myappid` | Can be removed at any time when application is closed |
| Temporary: working files | `%TEMP%/mycompanyid/myappid` | `$TMPDIR/mycompanyid/myappid` | `/tmp/mycompanyid/myappid` | Can be removed at any time when application is closed |

> [!NOTE]
> Files removed or renamed in `appname/data/` are not removed from build folder: clean it to remove old ones.

> [!TIP]
> User data, shared data and logs folders can be opened from application menu _Open_.

## 4.3. Application version
### 4.3.1. Compilation time

In order to easily check at compilation time application version (to manage compatibility between multiple versions for example), macro `APPNAME_VERSION_ENCODE` (defined inside _appname_global.h_ file) can be used:
```cpp
#if APPNAME_VERSION >= APPNAME_VERSION_ENCODE(2,0,0)
    // Do stuff for version 2.0.0 or higher
#else
    // Do stuff for earlier versions
#endif
```

# 5. License

This application is licensed under [MIT license][repo-license-url].

<!-- Anchor of this page -->
[anchor-platforms]: #12-supported-platforms
[anchor-cmake-opts]: #32-cmake-options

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
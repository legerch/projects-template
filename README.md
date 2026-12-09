This repository is a project templates example useful when creating C++ _libraries_ (native or Qt-based) or _applications_.

**Table of contents:**
- [1. Library template](#1-library-template)
  - [1.1. What to set](#11-what-to-set)
  - [1.2. Library helpers](#12-library-helpers)
- [2. Application template](#2-application-template)
  - [2.1. What to set](#21-what-to-set)
  - [2.2. Application helpers](#22-application-helpers)

# 1. Library template

Library template is available at [library template][template-lib] folder and provide support for both _C++ native_ or _C++ Qt based_ libraries.  
It use the [_Pitchfork convention_][pitchfork-web] (see [associated repository][pitchfork-repo]) to keep separated **public API** and **private sources**

## 1.1. What to set

This is just a template folder, multiple files will have to be adjusted to the library:
- Informations files:
  - `README.md`: Complete it with library name and details
  - `CHANGELOG.md`: Set it with library details and provide proper repository links
  - `LICENSE.md`: An _MIT License_ example is available in it
  - `.gitignore`: Contains minimal files/folder to ignore, should be ready to go.
  - `AGENTS.md`: Copy [`_AGENTS_TEMPLATE.md`][template-agents] at project root and rename it to `AGENTS.md`, it contains reference rules for AI agents (dry-run before any change, coding style, etc...)
  - `metadata/`: Contains metadata files that can be used by OSes to determine libraries properties (note that for libraries, only _Windows OS_ have those metadata files)
    - `windows/infos.rc.in`:
      - All fields will be generated automatically by _CMake_ in `windows/infos.rc` file.
- Build files:
  - `CMakeLists.txt`: Allow to build the library with **CMake** build system
    - Set project properties/informations
    - If not using _Qt framework_, simply remove all _Qt_ related lines
    - Set files and dependencies to use
  - `cmake/Config.cmake.in`: Package configuration file used by `find_package()` when library is installed
    - Qt dependencies are managed automatically
    - Other **public** dependencies (set in `PROJECT_LINKING_LIB_PUB`) must be added **manually** via `find_dependency()`
    - **Private** dependencies (set in `PROJECT_LINKING_LIB_PRIV`) must be added **manually** in the _static library_ block (only imported targets, system libraries names don't need anything)
- Library files:
  - `include/libname/`:
    - Rename it to the exact value of `PRJ_ID` (set in `CMakeLists.txt`, used by **CMake** to find public headers), this is the name that will be used when someone will include one of the headers (example: `#include "mylibraryid/libnametypes.h"`)
    - All **public APIs** files (only headers of public classes) will go inside this repository
    - `library_global.h.in`: Contains common libraries macros (version, export management, abstract compiler differences, etc...)
      - Choose the version for _C++ native_ or _C++ Qt based_ and rename it to `library_global.h.in`. The final header `library_global.h` will be generated automatically by **CMake** buildsystem.
    - `libnametypes_qt.h` / `libnametypes_native.h`: Contains library public enums and methods (like `getLibraryVersion()`). Choose the version for _C++ native_ or _C++ Qt based_ and rename it.
  - `src/`: Contains all sources files (`.cpp`, `.mm`, etc...) and private headers library (`.hpp`, `.h`).
    - `libnametypes_qt.cpp` / `libnametypes_native.cpp`: Implementation of the types header, choose the same version and rename it the same way
- Documentation files:
  - `themes/`: Contains current Doxygen theme (current one is based on _[Doxygen Awesome CSS theme][repo-doxy-theme-awesome]_, more informations can be found in [this tutorial][tuto-doxygen])
  - `fragments`: Contains _Doxygen_ configuration to generate documentation
    - `Doxyfile-common.in`: Set properties that **public-api** and **private-api** documentations have in common.
    - `Doxyfile-internal.in`: Set files to include or exclude to build _private-api_ documentation.
    - `Doxyfile-public-api.in`: Set files to include or exclude to build _public-api_ documentation (so generally `include/` folder and source files of public classes).
- Test files:
  - `CMakeLists.txt`:
    - Set test application needed files
    - By default, _[Google Tests][repo-gtest]_ main function is used (`GTest::gtest_main`): enough when tested classes don't need a Qt application instance
    - If a Qt application instance is needed (`QTimer`, `QNetworkAccessManager`, signals waited with [_QSignalSpy_][qt-class-qsignalspy], etc...), use the custom main function instead:
      - Add `main.cpp` file to the tests sources
      - Use `GTest::gtest` instead of `GTest::gtest_main`
      - Tests waiting for a signal must use `QSignalSpy::wait()` or `QTest::qWait()` (events are processed while waiting)
    - If library doesn't use _Qt framework_: simply remove all _Qt_ related lines and delete `main.cpp` file
  - `helpers/`: Contains classes that can be helpful during test execution
    - Class `TestsRsc` is useful to manage external files: to compare an input and output files instead of hardcoding those in test sources
  - `external-ressources`: Contains input/output test files, don't put headers or sources file in it, this is a ressource directory

## 1.2. Library helpers

Those _helpers_ can also be useful when creating new C++ library:
- [AbstractLogger][repo-helper-abstract-logger]: Abstract logger implementation example that allow to have a logging behaviour inside of a library without being tied to a specific logging library API, allowing application developers to use **their** logging behaviour/dependencies.
- [Doxygen tutorial][tuto-doxygen]

# 2. Application template

Application template is available at [application template][template-app] folder and is designed for _C++ Qt based_ applications (_C++ native_ applications are also possible by removing _Qt_ related parts).  

## 2.1. What to set

- Informations files:
  - `README.md`: Complete it with application name and details
  - `CHANGELOG.md`: Set it with application details and provide proper repository links
  - `LICENSE.md`: An _MIT License_ example is available in it
  - `.gitignore`: Contains minimal files/folder to ignore, should be ready to go.
  - `AGENTS.md`: Copy [`_AGENTS_TEMPLATE.md`][template-agents] at project root and rename it to `AGENTS.md`, it contains reference rules for AI agents (dry-run before any change, coding style, etc...)
- Assets files (in folder [`assets/`][app-assets]):
  - `assets/icons/`: Add all used icons for this application.
  - `assets/logos/`: Application main logo to use.
  - `ressources.qrc`: This file will contains all assets ressources needed by the application
- Metadata files (`metadata/`): Contains metadata files that can be used by OSes to determine application properties
  - **Windows:** (`windows/infos.rc.in`)
    - All fields will be generated automatically by _CMake_ in `windows/infos.rc` file.
    - Add application icon at `.ico` format in `assets/logos/`
  - **Mac OS:** (`macos/Info.plist.in`)
    - All fields should be generated automatically.
    - Some additional keys can be necessary depending on your application required features, refer to [official documentation][macos-metadata-doc] for more infos. Often used can be:
      - [NSLocalNetworkUsageDescription][macos-perm-network]
      - [NSBonjourServices][macos-perm-bonjour]
      - [NSLocationUsageDescription][macos-perm-location]
    - Add application icon at `.icns` format in `assets/logos/`
- Root files:
  - `CMakeLists.txt`: Root **CMake** file of the application project, it manages settings shared by the application and all its dependencies and adds them via `add_subdirectory()`
- Build files:
  - `appname/CMakeLists.txt`: Allow to build the application with **CMake** build system
    - Set project properties/informations (`PRJ_ID` is also used as **QML module URI** and **macOS bundle identifier**: only letters and digits are allowed, no `-` or `_`)
    - Specific to _Qt framework_:
      - If not using it, simply remove all _Qt_ related lines
      - QML support is also available, enable it via option `APPNAME_USE_QML` (disabled by default)
    - Set files and dependencies to use
- Application files:
  - `base/appname_global.h.in`: Contains common application macros (version, name, abstract compiler differences, etc...)
    - Choose the version for _C++ native_ or _C++ Qt based_ and rename it to `appname_global.h.in`. The final header `appname_global.h` will be generated automatically by **CMake** buildsystem.
  - `main.cpp`:
    - This file contains code for a **Qt Widget** and a **Qt QML** based application, choose the one to use and remove unnecessary (if _QML_ is used, remember to enable option `APPNAME_USE_QML` in the **CMake** file).
  - `i18n/`: Contains translations source files (`<PRJ_ID>_<language>.ts`, one per language), to edit with _Qt Linguist_
    - Translated languages are set in `appname/CMakeLists.txt` (`PROJECT_TRANSLATIONS_LANGUAGES`), source language is english (all displayed strings must use `tr()` in C++ and `qsTr()` in QML)
    - `.ts` files are only updated on explicit call (target `<PRJ_ID>_lupdate`), compiled translations (`.qm`) are generated during build (only when `.ts` files are modified) and embedded into application ressources
    - Application and _Qt_ translations are loaded in `main.cpp` according to system language

## 2.2. Application helpers

Those _helpers_ can also be useful when creating new Qt/C++ application:
- [QLogger][repo-qlogger]: QLogger is made to be compatible with Qt framework logs management, this library provide an easy (and thread-safe) way to use multiple sinks behaviour.
- [ToolBoxQt][repo-toolboxqt]: Custom toolbox containing multiple classes that can be useful when using Qt framework
- [Qt tutorial][tuto-qt]

<!-- Links of this repository -->
[template-app]: app-template/
[template-lib]: library-template/

[template-agents]: _AGENTS_TEMPLATE.md

[app-assets]: app-template/appname/assets/

<!-- External links -->
[macos-metadata-doc]: https://developer.apple.com/documentation/bundleresources/information-property-list?language=objc
[macos-perm-network]: https://developer.apple.com/documentation/bundleresources/information-property-list/nslocalnetworkusagedescription/
[macos-perm-bonjour]: https://developer.apple.com/documentation/bundleresources/information-property-list/nsbonjourservices
[macos-perm-location]: https://developer.apple.com/documentation/bundleresources/information-property-list/nslocationusagedescription?language=objc

[pitchfork-repo]: https://github.com/vector-of-bool/pitchfork
[pitchfork-web]: https://web.archive.org/web/20231210061404/https://api.csswg.org/bikeshed/?force=1&url=https://raw.githubusercontent.com/vector-of-bool/pitchfork/develop/data/spec.bs

[qt-class-qsignalspy]: https://doc.qt.io/qt-6/qsignalspy.html

[repo-doxy-theme-awesome]: https://github.com/jothepro/doxygen-awesome-css
[repo-gtest]: https://github.com/google/googletest
[repo-helper-abstract-logger]: https://github.com/legerch/AbstractLogger
[repo-qlogger]: https://github.com/legerch/QLogger
[repo-toolboxqt]: https://github.com/legerch/ToolBoxQt

[tuto-doxygen]: https://github.com/legerch/develop-memo/tree/master/Documentation
[tuto-qt]: https://github.com/legerch/develop-memo/tree/master/Qt

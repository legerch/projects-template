# Agent rules

This repository contains CMake/Qt project templates (`library-template/`, `app-template/`)
used as a base for many cross-platform projects (Windows, Linux, macOS).

## 1. Dry-run before any modification

- Before modifying anything (creating, editing, moving or deleting files, changing
  build configuration, running commands with side effects, etc.), present a **dry-run**
  describing exactly what will be done:
  - the list of files impacted,
  - for each file, the intended changes (code excerpts or diffs when relevant),
  - any command that will be run.
- **Always ask for explicit confirmation** and wait for it. Silence, an ambiguous answer
  or an approval given for a previous dry-run is not a confirmation.
- **Only execute what was confirmed.** If the user approves only part of the dry-run,
  execute only that part.
- Any change that is **new or different** from the approved dry-run (extra file, different
  approach, fix discovered along the way, follow-up refactor, etc.) requires a **new dry-run
  and a new explicit confirmation** before being applied.
- Read-only actions (reading files, searching, building or running tests without
  modifying tracked files) do not require a dry-run.
- Handle **one point at a time**. Once a point is applied, report and stop: do not
  prepare the next dry-run until the user has reviewed the change.

## 2. Never commit

- **Never create commits**. The user reviews and commits all changes themselves.
- This also applies to any command that rewrites or publishes history: `git commit`,
  `git commit --amend`, `git rebase`, `git merge`, `git cherry-pick`, `git revert`,
  `git stash`, `git reset`, `git push`, tags, etc.
- Do not stage files (`git add`) unless explicitly asked.
- A commit message can be proposed (in English), using the repository format:
  `[scope] Short summary` followed by a body explaining why. Scopes in use:
  `[cmake]`, `[cmake:lib]`, `[cmake:app]`, `[global]`, `[tests]`, `[meta:win]`,
  `[meta:mac]`, `[app:main]`, `[doc]`.

## 3. Templates rules

- **Keep templates consistent**: a change that applies to several templates
  (library, library tests, application) must be applied to all of them. Any
  intended difference must be stated and justified in the dry-run.
- **Keep placeholders**: never replace template names (`LIBRARYNAME`, `libname`,
  `APPNAME`, `appname`, `mylibraryid`, `myappid`, etc.) with real values.
- **Template file version**: each template file contains `Template file version: YYYY-MM-DD`.
  Only update this date in files actually modified, to the date of the modification.
- **Prefer standard and modern CMake** (target-based, usage requirements), within the
  minimum CMake version of the templates (see `cmake_minimum_required()`). Keep it
  simple: avoid adding complexity for niche use cases.
- **Generated files** (`configure_file()`) are always written into the build directory,
  never into the source tree.
- Keep **Qt5 and Qt6 support** where the templates provide it.
- When an option, variable or behaviour documented in a `README.md` or `CHANGELOG.md`
  changes, update the documentation in the same dry-run.
- Comments and documentation are written in English.

## 4. Verifying changes

- Never build inside the template directories: copy the template to a temporary
  directory and build it there.
- On Windows with MSVC, set `VSLANG=1033` so that compiler messages are in English.
- State clearly what could not be verified (missing dependency, other platform, etc.).

## 5. Coding style

- Always use braces for `if`, `else`, `for`, `while` and `do` bodies, even when the
  body is a single statement (one-line statements have caused too many bugs).
- When modifying code that contains brace-less statements, add the missing braces
  in the touched code and list them in the dry-run.
- Method documentation blocks (Doxygen) use the `/*! ... */` format, not `///`:
  ```cpp
  /*!
   * \brief Short description
   * \details
   * Longer description, when needed.
   *
   * \param[in] name
   * Parameter description
   *
   * \return
   * Returned value description
   */
  ```
- Every `\param` must state its direction: `\param[in]`, `\param[out]` or `\param[in,out]`
  (a bare `\param` is not allowed).
- Struct and enum members are always documented in the header, next to their
  declaration (`/**< ... */`).

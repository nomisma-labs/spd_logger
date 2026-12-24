# Application logging documentation

<!-- SPDX-FileCopyrightText: 2026 Alexey Tkachenko -->
<!-- SPDX-License-Identifier: MIT -->

A [logger](src/spd_logger/spd_logger.cppm) formats and writes on the calling thread. An
application can initialize the shared `main_logger` or give a component its own logger. The
[example](apps/logger_example/main.cpp) shows how changing the level controls whether a
message’s arguments are evaluated.

## Proposed reading order

| Topic | Question to answer | Starting points |
| --- | --- | --- |
| [First log message](#first-log-message) | How do I initialize a logger and write a message? | [Quick start](README.md), [Documentation index](docs/README.md) |
| [Logging behavior](#logging-behavior) | When are arguments evaluated, where does output go and what happens on failure? | [Application logging](docs/spd_logger/logger.md) |
| [Working notes](#working-notes) | Which diagnostics and flush guarantees are still under discussion? | [Logging tasks](TODO.md) |

For release notes and contributor instructions, see
[Repository reference](#repository-reference). The [shared kit](#shared-kit) covers
building, testing and maintaining a Nomisma project.

## Proposed changes to the structure

- Separate the remaining proposals in the [task list](TODO.md#flush-and-emergency-logging)
  from the fatal logging behavior already described in
  [Basic use](docs/spd_logger/logger.md#basic-use). This would make the outstanding
  guarantees easier to review.

## Current table of contents

Each document appears under one topic. Its section links follow the original order and
nesting.

### First log message

#### [spd_logger](README.md)

Gives the header, module import and CMake target for a first program. The example
initializes the main logger, writes a message and flushes it.

- [Build](README.md#build)
- [Docs](README.md#docs)
- [License](README.md#license)

#### [Documentation](docs/README.md)

Points to the logging contract and to the build and test instructions shared across the
workspace.

### Logging behavior

#### [Application logging](docs/spd_logger/logger.md)

Explains how filtering affects argument evaluation and how the logger owns its output. Use
it to configure rotation, check lifetime requirements and distinguish ordinary logging from
error and fatal paths.

- [Basic use](docs/spd_logger/logger.md#basic-use)
- [Lifetime and threading](docs/spd_logger/logger.md#lifetime-and-threading)
- [Configuration](docs/spd_logger/logger.md#configuration)
- [Consuming and checking the library](docs/spd_logger/logger.md#consuming-and-checking-the-library)

### Working notes

#### [TODO](TODO.md)

Collects ideas for startup notices, flushing and emergency diagnostics. Check the logging
guide for the current macro names and behavior before using a proposed interface.

- [Startup diagnostics](TODO.md#startup-diagnostics)
- [Flush and emergency logging](TODO.md#flush-and-emergency-logging)

### Repository reference

#### [Changelog](CHANGELOG.md)

Records changes to logging calls, error handling and configuration. Check which version
introduced a macro before using it.

- [Unreleased](CHANGELOG.md#unreleased)
- [0.11.4 - 2026-12-13](CHANGELOG.md#0114---2026-12-13)
- [0.11.3 - 2026-12-09](CHANGELOG.md#0113---2026-12-09)
- [0.11.2 - 2026-12-09](CHANGELOG.md#0112---2026-12-09)
- [0.11.1 - 2026-12-03](CHANGELOG.md#0111---2026-12-03)
- [0.11.0 - 2026-12-03](CHANGELOG.md#0110---2026-12-03)
- [0.10.1 - 2026-12-02](CHANGELOG.md#0101---2026-12-02)
- [0.10.0 - 2026-12-02](CHANGELOG.md#0100---2026-12-02)
- [0.9.3 - 2026-12-02](CHANGELOG.md#093---2026-12-02)
- [0.9.2 - 2026-11-24](CHANGELOG.md#092---2026-11-24)
- [0.9.1 - 2026-11-12](CHANGELOG.md#091---2026-11-12)
  - [Changed](CHANGELOG.md#changed)
- [0.9.0 - 2026-11-11](CHANGELOG.md#090---2026-11-11)
  - [Changed](CHANGELOG.md#changed-1)
- [0.8.0 - 2026-11-08](CHANGELOG.md#080---2026-11-08)
  - [Added](CHANGELOG.md#added)
  - [Changed](CHANGELOG.md#changed-2)
- [0.7.0 - 2026-11-08](CHANGELOG.md#070---2026-11-08)
  - [Changed](CHANGELOG.md#changed-3)
  - [Upgrade](CHANGELOG.md#upgrade)
- [0.6.0 - 2026-11-07](CHANGELOG.md#060---2026-11-07)
  - [Changed](CHANGELOG.md#changed-4)
- [0.5.0 - 2026-10-28](CHANGELOG.md#050---2026-10-28)
  - [Changed](CHANGELOG.md#changed-5)
- [0.4.1 - 2026-10-28](CHANGELOG.md#041---2026-10-28)
  - [Changed](CHANGELOG.md#changed-6)
- [0.4.0 - 2026-10-27](CHANGELOG.md#040---2026-10-27)
  - [Changed](CHANGELOG.md#changed-7)
- [0.3.0 - 2026-10-18](CHANGELOG.md#030---2026-10-18)
  - [Changed](CHANGELOG.md#changed-8)
- [0.2.0 - 2026-10-18](CHANGELOG.md#020---2026-10-18)
  - [Added](CHANGELOG.md#added-1)
  - [Changed](CHANGELOG.md#changed-9)
  - [Fixed](CHANGELOG.md#fixed)
- [0.1.1 - 2026-10-17](CHANGELOG.md#011---2026-10-17)
  - [Fixed](CHANGELOG.md#fixed-1)
- [0.1.0 - 2026-10-17](CHANGELOG.md#010---2026-10-17)
  - [Added](CHANGELOG.md#added-2)

#### [AGENTS.md](AGENTS.md)

Collects the initialization, threading and exception rules for the logger, its macros and
the underlying sinks.

- [This repo](AGENTS.md#this-repo)

#### [CLAUDE.md](CLAUDE.md)

Directs Claude to the same repository instructions so contributors maintain one set of
rules.

### Shared kit

#### [Shared docs](docs/kit/README.md)

Indexes the guides shared across Nomisma projects. Start here for questions about the build
system or repository layout.

#### [Build](docs/kit/build.md)

Explains the toolchain, presets, tests and installation steps. Use it to reproduce a build
or investigate a failed check.

- [Commands](docs/kit/build.md#commands)
- [Toolchain](docs/kit/build.md#toolchain)
- [Python environment](docs/kit/build.md#python-environment)
  - [Native Python wheels](docs/kit/build.md#native-python-wheels)
- [Presets](docs/kit/build.md#presets)
- [Selecting apps by preset](docs/kit/build.md#selecting-apps-by-preset)
- [compile_commands.json](docs/kit/build.md#compile_commandsjson)
- [The CMake kit](docs/kit/build.md#the-cmake-kit)
- [Dependencies](docs/kit/build.md#dependencies)
- [App configuration collection](docs/kit/build.md#app-configuration-collection)
- [Modules](docs/kit/build.md#modules)
- [Tests](docs/kit/build.md#tests)
- [Install and use](docs/kit/build.md#install-and-use)
- [Versioning](docs/kit/build.md#versioning)
- [Checks and CI](docs/kit/build.md#checks-and-ci)
- [Git hooks](docs/kit/build.md#git-hooks)

#### [Conventions](docs/kit/conventions.md)

Sets the names and locations of C++ declarations, source files, modules and CMake targets.

- [C++ identifiers](docs/kit/conventions.md#c-identifiers)
- [Files, directories, includes, modules, tests](docs/kit/conventions.md#files-directories-includes-modules-tests)
- [CMake names](docs/kit/conventions.md#cmake-names)
- [Enforcement](docs/kit/conventions.md#enforcement)

#### [How to add code](docs/kit/howto.md)

Gives step-by-step instructions for adding code, dependencies and tests, then preparing a
release.

- [A library](docs/kit/howto.md#a-library)
- [A module](docs/kit/howto.md#a-module)
- [An app](docs/kit/howto.md#an-app)
- [A unit test suite](docs/kit/howto.md#a-unit-test-suite)
- [Library usage integration tests](docs/kit/howto.md#library-usage-integration-tests)
- [A Python package](docs/kit/howto.md#a-python-package)
- [A dependency](docs/kit/howto.md#a-dependency)
- [An experiment](docs/kit/howto.md#an-experiment)
- [A release](docs/kit/howto.md#a-release)

#### [CMake kit](cmake/kit/README.md)

Documents the CMake helpers and their arguments. Consult it when declaring targets or
exporting a package.

#### [tools/kit](tools/kit/README.md)

Lists the checks, Git hooks and maintenance scripts and explains when to run each one.

#### [Agent rules](docs/kit/agents.md)

Defines the common build, editing and verification rules that each repository imports into
its agent instructions.

- [Build and test](docs/kit/agents.md#build-and-test)
- [Layout](docs/kit/agents.md#layout)
- [Adding code](docs/kit/agents.md#adding-code)
- [Rules](docs/kit/agents.md#rules)

#### [New repos from the template](docs/kit/new_repo.md)

Walks maintainers through creating a project, choosing its license and synchronizing shared
files with the template.

- [How the feature works](docs/kit/new_repo.md#how-the-feature-works)
- [One-time setup](docs/kit/new_repo.md#one-time-setup)
- [Creating a repo](docs/kit/new_repo.md#creating-a-repo)
- [Licensing](docs/kit/new_repo.md#licensing)
  - [Test creation locally](docs/kit/new_repo.md#test-creation-locally)
- [Per-repo settings](docs/kit/new_repo.md#per-repo-settings)
- [Keeping repos in sync](docs/kit/new_repo.md#keeping-repos-in-sync)

#### [License choices](tools/kit/licenses/README.md)

Explains which notices apply to the shared kit and project code. Check the
[project policy](project_license.json) and [repository license](LICENSE) for this checkout.

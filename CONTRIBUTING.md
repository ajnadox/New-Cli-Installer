# Contributing to the installer

## Issues and pull requests

Search existing issues and PRs first. Give the ISO date or commit, installer
mode, firmware mode and relevant disk layout. For a bug, include the smallest
safe reproducer in the issue or PR. Paste the exact steps, attach a minimal
redacted config or link the failing regression test. Describe the expected
and observed result and quote the first relevant error. Remove passwords,
keys and identifying details. Never risk data loss to repeat a failure.

For a feature, describe the task, workaround and a result we can verify.
Confirm support with a maintainer before implementing a niche use case, new
dependency or public API. Respect earlier decisions. If a concern is purely
hypothetical, establish a real failure or broken contract before filing it.

Read every hunk, including AI-assisted changes. Explain why the fix belongs
in this layer, what you reused and which behavior must stay unchanged.
Reduce the implementation before splitting it into small buildable commits.
Follow local history, for example `instlib: reuse lsblk PARTN`.

## Build and verify

Use the [development build](AGENTS.md#shell-and-build) for incremental work.
Before submission, pass `./scripts/check` and all relevant tests. The CI jobs
use the same script. To repeat one job, pass its name as an argument.

- `format` checks the frontend files selected by CI. Format changed lines
  outside that set too, without reformatting unrelated code.
- `tidy` runs clang-tidy against a Clang Debug build. Warnings are errors.
- `build` runs the development build, CTest and the installed consumer.
- `build-nodev` compiles the install paths and runs CTest with development
  mode disabled. Use a disposable VM to verify the installation itself.

Set `CMAKE_BUILD_PARALLEL_LEVEL` to limit parallel jobs. Report the commands,
test counts and anything you couldn't verify. Keep the PR in draft if a
required check fails or cannot run. For fixes, test both the reported input
and the closest unaffected case.

## Code conventions

The [library boundaries](AGENTS.md#library-boundaries),
[error handling](AGENTS.md#error-handling) and
[ranges conventions](AGENTS.md#formatting-and-ranges) apply to all patches.

- Use include guards. Include the module header first, then standard and
  third-party headers. Add short `// for symbol` comments where useful.
- Use `CamelCase` types, `snake_case` functions, namespaces and variables,
  `m_` for private members and `kCamelCase` for constants and new enum
  values. Declare one field per line. Keep file-local helpers in an
  anonymous namespace.
- Follow the local trailing return and `[[nodiscard]]` conventions. Check
  lifetimes before using `std::string_view` and failure paths before adding
  `noexcept`.
- Follow the [userver](https://userver.tech) approach to API comments.
  Use `///` and `@brief` for contracts and constraints the signature leaves
  unclear. Reserve `///<` for short enum or field notes. Use plain `//`
  for non-obvious decisions in implementations. Omit change history.
- Follow the [test conventions](AGENTS.md#tests-and-install-paths). Give
  sections short names. Put the opening brace of `TEST_CASE` and `SECTION`
  on the next line.

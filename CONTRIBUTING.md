# Contributing to the installer

## Issues and pull requests

Search issues and PRs first. Give the ISO date or commit, installer and
firmware modes, disk layout and first relevant error. Redact passwords,
keys and identifying details.

Include the smallest tested reproducer in the issue or PR when safe.
Give exact steps, attach minimal input or link a regression test. State
expected and actual results. If repeating it risks data loss,
share the original evidence and explain the limitation.

Skip speculative or declined fixes. Show a real failure or broken contract.
For features, give the task, workaround and a verifiable outcome.
Confirm niche changes, new dependencies and public APIs with a maintainer
before implementation.

## Build and verify

Use the [development build](AGENTS.md#shell-and-build) for incremental work.
Run `./scripts/check` for all CI jobs or pass a job name. Limit parallelism
with `CMAKE_BUILD_PARALLEL_LEVEL`.

- `format` runs clang-format on selected frontend files. Format changed
  lines elsewhere too. Leave unrelated code alone.
- `tidy` runs clang-tidy on a Clang Debug build. Warnings are errors.
- `build` runs gucc and installed consumer tests in `build/check`.
- `build-nodev` compiles install paths without development headers in
  `build/check-nodev`. It runs gucc tests and has no consumer tests.

Both jobs omit installer-lib and TUI tests. Run full CTest at each affected
build root, substituting `build/check-nodev` for the non-development build.

```sh
ctest --test-dir build/check --output-on-failure --no-tests=error
```

For fixes, test the reported input and the closest unaffected case.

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

## Sending a patch

Review every hunk, including AI-assisted changes. Explain why this layer
owns the fix, what you reused and which behavior must stay unchanged.
Prefer named modes to ambiguous flags. Remove duplicate state and redundant
wrappers before splitting work into small, buildable commits. Follow local
subjects such as `instlib: reuse lsblk PARTN`.

For performance changes, follow the
[benchmark rules](ai/skills/code-review/SKILL.md#performance-changes).

Report commands, test counts, results and gaps. Keep the patch in draft
if any required check fails, is skipped or cannot run.

# Installer development

Before handing off any change, read and apply the
[self-review checklist](ai/skills/code-review/SKILL.md) to the full diff.

## Shell and build

Limit output at the source (`git log -n 10`) or read logs directly. Avoid
chained pipes. Never pipe checks through `head`, `tail`, `less` or `more`.

Tests and development headers are opt-in. Clang is the default. For GCC,
add `--use_gcc` before `--` in a fresh build tree.

```sh
./configure.sh -t=Debug -- -DCOS_INSTALLER_BUILD_TESTS=ON -DCOS_INSTALL_DEVEL=ON
./build.sh
```

Rebuild a target with `cmake --build build/Debug --target <target>`.

## Library boundaries

Keep system operations in `gucc/` (`gucc::gucc`), policy and orchestration
in `installer-lib/` (`cachyos::installer-lib`) and TUI code in `src/`.
Share typed state and subprocess handling across frontends.

- Sources use C++26. Installed headers must stand alone under C++23.
  Preserve calls, defaults and errors. Document intentional migrations.
- Export only `gucc::` and `cachyos::` via `cmake/exports.map.in`. Keep
  statically linked fmt, spdlog and cpr symbols hidden. Use `cos_target_*`
  in `cmake/CosLibrary.cmake` to configure the library variants together.
- In `include/gucc/`, wrap namespaces with `GUCC_EXPORT_BEGIN` and
  `GUCC_EXPORT_END` from generated `gucc/export.hpp`. In `include/cachyos/`
  use `CACHYOS_INSTALLER_EXPORT_BEGIN` and `CACHYOS_INSTALLER_EXPORT_END`
  from `cachyos/export.hpp`. Qualify calls unless ADL is intentional.
- Include private `src/detail/` headers as `"detail/x.hpp"`. Never install
  `gucc/testing/` (`gucc::testing`). Tests and fuzzers use `<lib>_static`.
  Never mix static and shared variants in one binary.

## Error handling

- gucc returns `Result<T>` from `gucc/include/gucc/error.hpp`. Give context
  with `make_error(ErrorCode::FileIo, FMT_COMPILE("open {}"), path)`.
  Render with `gucc::to_string(err)`.
- installer-lib returns `std::expected<T, std::string>`. Collect independent
  validation errors in `std::expected<T, std::vector<std::string>>` as in
  `installer-lib/src/headless_plan.cpp`. Apply or reject every field.
  Distinguish omitted, empty and invalid values.
- Call `gucc::logger::register_secret` before logging. Log failures once
  where handled. After cancellation or timeout, inspect disk state before
  retrying partitioning or formatting.

## Formatting and ranges

- Use `FMT_COMPILE` for literals and `fmt::join` from `<fmt/ranges.h>`.
- Use `std::ranges::views::` and `gucc::utils::make_split_view`. Collect with
  `std::ranges::to<std::vector<T>>()` or `std::ranges::to<std::string>()`.
  See `parse_subvolume_list`, `words` and `parse_vgs_output` in `gucc/src/`.
- Prefer projections like `std::ranges::find(devices, name, &BlockDevice::name)`
  and `std::ranges::sort(partitions, {}, &Partition::device)`. Use structured
  bindings for small `views::transform` results, named fields for wide structs.
- Keep filters pure. A captured set can drop entries on the second pass of
  `ranges::to`. See index comparison with `views::enumerate` and `ranges::find`
  in `gucc/src/partitioning.cpp` (`gen_sfdisk_command`). For larger inputs,
  avoid repeated scans while preserving order and the first occurrence.

## Tests and install paths

- Each `unit-*.cpp` in `gucc/tests/` or `installer-lib/tests/` builds one
  doctest executable. Rerun `cmake -S . -B build/Debug` after adding a file.
  Run from the repo root for `settings.json`, e.g.
  `./build/Debug/installer-lib/tests/test-headless_plan`.
- Run `interactive_tests` from `tests/CMakeLists.txt` on a TTY without pipes.
  CTest excludes these demos.
- `ctest --test-dir build/Debug -R consumer` builds `tests/consumer/` against
  the staged headers and `cachyos-installerConfig.cmake`.
- `ENABLE_DEVENV=OFF` defines `NDEVENV` even in Debug. Unit tests cover
  planning, validation and ordering. Verify real installs and boot in QEMU
  with scratch disks. Never repartition the host.

## Issues and changes

Skip speculative or declined fixes. Confirm niche changes with a maintainer.
Include the smallest tested reproducer in the issue or PR when feasible.
Give the revision, input, expected and actual results. If a repeat risks
data loss, share the original evidence. For issue-only requests, stop there.

Follow [code conventions](CONTRIBUTING.md#code-conventions). Prefer named
modes over ambiguous flags. Remove duplicate state and redundant wrappers.
Preserve unrelated work and human attribution. Only commit, push or publish
when asked.

## Before handoff

Check consumers of edited headers and format changed lines outside CI's
file set. The gucc and consumer selectors omit installer-lib and TUI tests.
Run CTest at each affected build root. Use `build/check-nodev` for the
variant without development headers, which has no consumer tests.

```sh
ctest --test-dir build/check --output-on-failure --no-tests=error
```

Every agent and subagent must pass `./scripts/check` and all relevant tests.
Use CI's exact clang-format and clang-tidy flags. Never weaken checks.
The submitter reruns checks on the final diff. Report test counts and gaps.
A failed, skipped or unavailable required check keeps the patch in draft.

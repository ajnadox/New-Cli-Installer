---
name: code-review
description: Review and correct your changes before handing them off.
---

# Self-review

Review the complete diff against the target branch's merge base. Include
staged, unstaged and relevant new files. Check generated output against
the source, template or schema that produced it.

## Simplify before verification

Trim production code without sacrificing behavior, clarity or performance.
Exclude tests and documentation from the size comparison.

- Search project and dependency APIs by capability. Check implementations
  and tests for missing values, errors and lifetimes. Reuse a match only
  if it simplifies the code and respects module boundaries.
- Trace copies and allocations. Borrow only while valid. Move ownership
  at the last use. Share it only if multiple owners must extend a lifetime.
- Extract type-independent logic from large templates or generics when it
  avoids repeated instantiation. Keep compile-time definitions visible.
- Check time and space complexity, including callees, container operations,
  repeated searches, copies and allocations. Consider actual input bounds
  and total work. For quadratic complexity or worse, improve it or justify
  the constraint. Preserve ordering, duplicate handling and memory bounds.
  Measure claimed performance gains.

## Verify the change

- Trace a real input to its outcome. Check existing calls, defaults, errors,
  cancellation and partial failure. Can stale replies report success or
  retries repeat side effects?
- Reuse fixtures. Cover distinct behavior. Verify the same regression case
  fails before and passes after. Check for skipped suites and empty selections.

## Resolve findings

Fix defects you introduced within scope. Recheck the final diff and rerun
affected checks after corrections. Compare failures against the base under
the same conditions. Leave unrelated work intact.

Report unresolved defects once per root cause, highest impact first. Give
the file and line, trigger, evidence, consequence and expected behavior.
Separate existing failures and unverified coverage. Skip speculation,
style preferences and settled decisions unless new evidence changes them.

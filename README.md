# minimal_fdt AFL fuzz test harness

Coverage-guided fuzzing for `mfdt_parse()` (the minimal FDT parser
in `minimal_fdt.c`) using AFL++ with ASan, UBSan, and LLVM source
coverage.

## Prerequisites

* `afl-clang-fast` and `afl-fuzz` from AFL++ (the `afl++` package on
  Debian/Ubuntu)
* `dtc` from `device-tree-compiler` — only needed if you build the
  local seed corpus
* `llvm-profdata` and `llvm-cov` matching the clang version that
  `afl-clang-fast` wraps.  If they differ, override the suffix when
  invoking the coverage targets, for example:

  ```
  $ make coverage LLVM_SUFFIX=-17
  ```

AFL refuses to start if `/proc/sys/kernel/core_pattern` pipes crashes
to a userspace handler such as apport.  Either fix it once:

```
$ sudo sh -c 'echo core > /proc/sys/kernel/core_pattern'
```

…or set `AFL_I_DONT_CARE_ABOUT_MISSING_CRASHES=1` to bypass the check.
The bypass lets the fuzzer run but leaves crash classification
unreliable, so the kernel fix is preferred.

## Quick start

The fastest path with no network access:

```
$ make all                              # build all three harnesses
$ make seeds                            # generate self-contained seeds
$ make runfuzz CORPUS_DIR=seeds/dtb     # fuzz with the local corpus
```

Or use the upstream `barebox-fuzz-corpora` submodule (115 curated DTB
seeds, requires network access):

```
$ git submodule update --init           # populate corpus/dtb
$ make runfuzz                          # CORPUS_DIR defaults to corpus/dtb
```

## Harness variants

Three harnesses fuzz the same parser through different lenses, between
them covering every branch of `mfdt_parse()`:

| target          | binary             | property callback         |
| --------------- | ------------------ | ------------------------- |
| `runfuzz`       | `fuzz_mfdt`        | sums name and value bytes |
| `runfuzz-nocb`  | `fuzz_mfdt_nocb`   | `NULL` (no callback)      |
| `runfuzz-abort` | `fuzz_mfdt_abort`  | returns -200 (aborts)     |

Each writes its queue and crashes to its own `findings*/` directory,
so all three can run in parallel on a multi-core box.

## Coverage

```
$ make coverage         # text report
$ make coverage-html    # text report + opens cov/report/index.html
```

The report aggregates profraw files across all three binaries.
Profraw data is written under `cov/` while the fuzzer runs, so the
report can be refreshed at any time without stopping the fuzzer.

## Local seed corpus

`make seeds` compiles the `.dts` sources in `seeds/` into DTBs under
`seeds/dtb/`, plus a 70 KB oversize blob to exercise the
`size > MFDT_MAX_SIZE` gate that AFL is unlikely to reach by mutation
alone.  The seven seeds collectively cover every property shape the
parser distinguishes (string, u32, u64, byte array, empty, single,
multiple, long names).

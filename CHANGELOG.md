# Changelog

## [0.1.1] - 2026-12-04

### Changed

- **The public names are hierarchical.** Every public function and struct of
  the package is now spelled with `::` between the parts of its name, and no
  public name carries an underscore: `db::exec` and `stmt::bind::text` were
  `exec` and `bind_text` under a flat namespace. The rule is mechanical — each
  `_` of a name became `::` — so a name says which namespace it belongs to and
  a reader can find the rest of the family by the prefix. The declarations
  keep the `::`; the compiler normalizes a call to the dotted form it emits.
- **The status report is the version and the entry points.**
  `sqlite::status()` answers with the version and one entry point per
  namespace, with a one-line help for each.
- **The manifest names the versions it builds against.** The dependencies
  carry `mire@2.1.5-beta` and `kioto@3.1.1`, and the lockfile says which
  version of the ecosystem the package was resolved against.

### Fixed

- **`rt_read_cstr` comes from the C library.** The symbol is provided by the
  runtime, but it was declared with `lib "pal"`; the C platform layer that
  used to provide that library is gone, so the package did not build. The
  allowlist follows the declaration.
- **The native settings are in the section Owl reads.** `libs = ["sqlite3"]`
  moved from `[cfg]` to `[c]`, which is the section that feeds the linker.
- **The package loads what it uses.** The bindings declared `rt_read_cstr`
  themselves and loaded the runtime bindings of the standard library as well,
  so the package carried a second spelling of a symbol it already had. The
  load is gone.

## [0.1.0] - 2026-11-25

First release of the direct-FFI binding.

### Added

- **Core handle API** — `open`, `is_open`, `close`, `execute` and `first_text`
  over `libsqlite3`, with scalar handles instead of out-parameters.
- **Public constants as nullary functions** — `SQLITE_OK`, `SQLITE_ROW`,
  `SQLITE_DONE`, the `SQLITE_OPEN_*` flags and `SQLITE_TRANSIENT`. Mire cannot
  read a `cons` through a dotted path, so each constant is a zero-argument
  function.
- **Dashboard helpers** — `record`, `record_run` and `latest` append and read
  the `test_runs` history with bound parameters, so family names and timestamps
  are never interpolated into SQL.
- **`status()` and `version()`** report the exported surface.

### Changed

- **No C bridge.** SQLite-owned text is copied into a runtime-managed Mire
  string with `rt_read_cstr` before the statement is finalized. The previous
  `native/` bridge, its build wiring and the scratch `code/test_*.mire` files
  are gone.
- **Manifest migrated to `[cfg]`** with `libs = ["sqlite3"]`; the test and
  manual configs use `entry = "code/mod.mire"`.
- **Build output and test logs are untracked.** `bin/` and `tests/log/` are
  ignored.

### Known limits

- No callbacks, no typed columns beyond `TEXT`, no transactions, and no
  structured error detail. `execute` and `close` return `bool`.

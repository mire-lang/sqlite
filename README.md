# Mire SQLite

Direct SQLite FFI bindings for Mire. Mire callers use scalar handles and
parameter-bound statements instead of declaring SQLite out-parameters or
callbacks directly. SQLite-owned text is copied into a runtime-managed Mire
string with `rt_read_cstr` before the statement is finalized, so the package
does not carry a C bridge.

Version **0.1.1** — [CHANGELOG](CHANGELOG.md).

The dashboard uses `sqlite::record::run` and `sqlite::latest` to append the
current test snapshot to `avenys/tests/log/web/runs.sqlite3`. JSON logs still
rotate on every test run; the SQLite file is the intentional date-oriented
history store.

Requirements: `libsqlite3` and the default `minimal` runtime.

## Status

The package reports what it offers:

```mire
load sqlite
use dasu(sqlite::status())
```

```
Library: sqlite
Version: 0.1.1
Entry points:
  sqlite::open        open or create a database
  sqlite::execute     run a statement without a result set
  ...
```

`sqlite::version()` returns the version on its own.

```sh
owl test -j 1
```

Without Owl, point the compiler at this working tree and at the test config:

```sh
mire test tests --config mire-config-sqlite.toml --lib-dir "$PWD/.."
```

`mire-config-manual.toml` is the same configuration with `artifact = "bin"`,
for building a program or a probe by hand. Both configs use
`entry = "code/mod.mire"` and link `sqlite3`; they differ only in the artifact
kind.

Dashboard records use bound parameters, so family names and timestamps are
not interpolated into SQL.

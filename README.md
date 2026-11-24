# Mire SQLite

Direct SQLite FFI bindings for Mire. Mire callers use scalar handles and
parameter-bound statements instead of declaring SQLite out-parameters or
callbacks directly. SQLite-owned text is copied into a runtime-managed Mire
string with `rt_read_cstr` before the statement is finalized, so the package
does not carry a C bridge.

The dashboard uses `sqlite::record_run` and `sqlite::latest` to append the
current test snapshot to `avenys/tests/log/web/runs.sqlite3`. JSON logs still
rotate on every test run; the SQLite file is the intentional date-oriented
history store.

Requirements: `libsqlite3` and the normal Mire full runtime.

```sh
owl test -j 1
```

Dashboard records use bound parameters, so family names and timestamps are
not interpolated into SQL.

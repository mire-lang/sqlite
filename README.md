# Mire SQLite

Native SQLite bindings for Mire. The library keeps the C ABI behind
`native/sqlite_bridge.c`; Mire callers use scalar handles and prepared native
operations instead of declaring SQLite out-parameters or callbacks directly.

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

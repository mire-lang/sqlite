# Contributors of the SQLite bindings

The bindings of SQLite for Mire: the bridge to the library of C, the statements and the tests of the package.

The record for the whole ecosystem is in
[mire-lang/libs](https://github.com/mire-lang/libs/blob/main/CONTRIBUTORS.md);
the rule it sets is the rule of this repository.

## The rule

A contribution counts as a **human contribution** when it was written by one
of the maintainers named below. A commit written by an automated identity
does **not** count as a human contribution.

The history is not rewritten to hide the agent, and it is not rewritten to
give the work to a person who did not write it either. The name of the
agent stays on the commits it wrote, and the record of what the agent did
stays here.

The commits that an agent wrote under the direction of a maintainer carry
the author of the maintainer and this trailer:

```
Agent-Assisted-By: opencode (AI coding agent)
```

A commit with that trailer was written by the agent, was reviewed by the
maintainer whose name is on the commit, and the maintainer is the one who
answers for it.

## The maintainers

| Maintainer | GitHub | Address | Commits in this repository |
|---|---|---|---|
| Shukensha-sys | [@Shukensha-sys](https://github.com/Shukensha-sys) | `182382533+Shukensha-sys@users.noreply.github.com` | 7 |
| GibbyVi | [@GibbyVi](https://github.com/GibbyVi) | `182381076+GibbyVi@users.noreply.github.com` | 12 |
| Evelynx-Dev | [@Evelynx-Dev](https://github.com/Evelynx-Dev) | `249654264+Evelynx-Dev@users.noreply.github.com` | 12 |

The counts are the commits of each maintainer in the whole history of the
repository, all branches. The names are spelled in several ways in the
history, because the same person committed from several machines and from
several accounts; the spellings below are the same person:

| Maintainer | Other spellings in the history |
|---|---|
| Shukensha-sys | `主権者`, `shukensha-sys`, `shukensha` (at `mire-lang.org`, `users.noreply.github.com`, `shukensha.ai`, `example.com`) |
| GibbyVi | `GiVi` (at `anonymousviolette@outlook.com`), `gibbyvi`, `gibby` (at `mire-lang.org`, `users.noreply.github.com`, `example.com`) |
| Evelynx-Dev | `Evelyn Delacroix Moreau` (at `Evelyn.DelacroixMoreau@gmail.com`), `Evelynx-dev`, `evelynx-dev`, `evelynx.dev` (at `users.noreply.github.com`, `mire-lang.org`, `github.com`, `example.com`) |

`GiVi` is the display name of the account `GibbyVi` on GitHub, and
`Evelyn Delacroix Moreau` is the display name of the account `Evelynx-Dev`.

## The automated identities

These identities wrote code in this repository. They are not people, and
their work is **excluded from the human contribution credit**.

| Identity | Commits | What it wrote |
|---|---|---|
| `evelyn@mire-lang.org` | 1 | The bindings of the bridge to the library of C and the tests that go with them |

## What the agents did in this round of work

The work that was pending in this repository at the end of the review of
the ecosystem was written by an AI coding agent under the direction of the
maintainers, and it was committed with the author of the maintainer who
reviewed it and with the trailer named above.

The review found one more fault in the bindings: the out-parameters of the
SQLite API were declared as shared references, and the compiler that checks
the language keeps a shared reference from being handed to a function that
writes through it, so the package did not compile against that compiler at
all. The handle, the statement and the error message are mutable references
now.


# Contributing

Thanks for your interest in this project.

## What this repository is

This is the **archived record of a completed academic project** — the MHB4448 final-year project submitted in May 2023. It is published so that others building low-cost warehouse robots can learn from it, reuse the circuits, and avoid the mistakes documented in [`docs/errata.md`](docs/errata.md).

That shapes what changes make sense here.

## The one rule that matters

> **The firmware in `firmware/` reproduces the submitted sketches verbatim. Please do not "fix" the bugs in place.**

The defects catalogued in [`docs/errata.md`](docs/errata.md) are deliberate. Silently patching them would break the correspondence between this repository and the submitted report, and the errata is more useful to a reader than a corrected sketch that no longer matches its documentation.

If you want to contribute a fix, there are two good options:

1. **Improve the errata** — add a clearer explanation, a better suggested fix, or a defect that isn't listed yet.
2. **Propose a `firmware/improved/` variant** — a separate, clearly-labelled corrected version that leaves the as-submitted sketches untouched. Open an issue first so we can agree on scope.

## Contributions that are welcome

| | Contribution |
|---|---|
| 🐛 | **New errata entries** — bugs or report inconsistencies not yet catalogued |
| 📖 | **Documentation** — clarity, typos, broken links, better explanations |
| 🔍 | **Corrections** — if anything here misrepresents the report, that's a bug worth fixing |
| 🔧 | **Hardware notes** — sourcing, substitutions, gotchas you hit rebuilding this |
| 🧪 | **Reproductions** — did you build it? What differed? |
| ⚙️ | **Tooling** — CI, linting, build improvements |

## Reporting a bug

Use the [bug report template](.github/ISSUE_TEMPLATE/bug_report.yml). Please say which circuit you're on, which board, and what you observed versus expected.

**Before filing:** check [`docs/errata.md`](docs/errata.md) — if it's already listed, it's known and intentional. Comment on it rather than opening a duplicate.

## Development setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) 2.x
2. Add ESP8266 board support via this Additional Boards Manager URL:
   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
3. Install `MFRC522` (GithubCommunity) and `TinyGPS++` (Mikal Hart) from the Library Manager
4. Open either sketch under `firmware/`

Both sketches are compiled in CI on every push touching `firmware/` — see [`.github/workflows/build.yml`](.github/workflows/build.yml).

## Style

- `.editorconfig` is in the repo; please let your editor honour it
- Two-space indent, LF endings, UTF-8
- Match the surrounding code — including in the as-submitted sketches, where the existing style is inconsistent by nature
- Never commit Wi-Fi credentials. Use a git-ignored `secrets.h`

## Pull requests

1. Fork and branch from `main`
2. Keep the change focused — one concern per PR
3. Fill in the [PR template](.github/PULL_REQUEST_TEMPLATE.md)
4. Make sure CI is green

## Licensing

This project is licensed under the **GNU GPL v3**. By contributing, you agree that your contributions will be licensed under the same terms.

## Code of Conduct

Participation is governed by the [Code of Conduct](CODE_OF_CONDUCT.md).

# Developer guide

How to build, test and change pebble-chronoscape. To install and use it, see the [user guide](user-guide.md).

- [Overview](#overview)
- [Getting started](#getting-started)
- [Repository layout](#repository-layout)
- [Architecture](#architecture)
- [How to make changes](#how-to-make-changes)
- [Testing](#testing)
- [Code conventions](#code-conventions)
- [Build and release](#build-and-release)
- [Publish to the app store](#publish-to-the-app-store)
- [Debugging](#debugging)
- [Gotchas](#gotchas)
- [LLM prompts](#llm-prompts)

## Overview

A watchface for the Pebble `emery` platform (200x228). The watch side is C with the Pebble SDK; the phone side is ES5 JavaScript (PebbleKit JS) that fetches weather and serves the [Clay](https://github.com/pebble/clay) settings page.

## Getting started

You need the [Pebble SDK](https://developer.repebble.com), Node.js, `clang-format`, and the font described in the [user guide](user-guide.md#install-the-watchface).

```sh
env -u CFLAGS pebble build                        # build/pebble-chronoscape.pbw
for t in test/*.test.js; do node "$t" || break; done   # each file prints "ok"
clang-format --dry-run --Werror src/c/*.c src/c/*.h    # silent when clean
env -u CFLAGS pebble install --emulator emery --vnc
pebble screenshot --emulator emery --vnc --no-open shot.png
```

Use `env -u CFLAGS` if your shell exports host compiler flags: the ARM compiler rejects options such as `-march=native`. `--vnc` is for machines without a display.

## Repository layout

```
src/c/          watch code
src/pkjs/       phone code: index.js, and one module per job in lib/
resources/      banner images; fonts/ holds the font you supply (gitignored)
                (create it in a fresh clone)
test/           Node tests for the phone code
docs/           these guides, and plans/ (history, not guidance)
package.json    app metadata, message keys and resource list
wscript         build rules
```

`src/c/wx_banners.h` and `src/pkjs/lib/nws_banner.js` came with the banner images. Keep their lists in the same order.

## Architecture

```mermaid
flowchart LR
    main[src/c/main.c] --> time[time_box.c]
    main --> weather[weather.c]
    main --> status[status.c]
    main <-->|AppMessage| index[src/pkjs/index.js]
    index --> geocode[geocode.js] --> census[US Census TIGERweb]
    index --> nws[nws.js] --> api[api.weather.gov]
    index --> encode[encode.js]
```

| File | Holds |
|---|---|
| `main.c` | Window, tick and inbox handlers |
| `layout.h` | All geometry |
| `time_box.c` | Date, day circles, time, A/P, week start |
| `weather.c` | Banner, condition, weather line, saved weather |
| `status.c` | Battery, heart rate, steps |
| `icons.c` | Icons drawn from text patterns |

Each screen region is its own module with a `load` and `unload`. A new region follows the same shape and puts its numbers in `layout.h`.

### Messages

`index.js` sends values as integers, where `-32768` means missing, and the condition as a string of up to 39 characters. `WxStatus` is non-zero for failures (see `STATUS` in `encode.js`). `WeekStart` travels with every weather or status message, and by itself when settings are saved, because a refresh already in flight would swallow it. The watch handles it before `WxStatus`, which returns early on failures.

### Saved on the watch

| Key | Contents |
|---|---|
| 1 | Unused; deleted at launch |
| 2 | Last weather, a versioned struct |
| 3 | Last heart rate |
| 4 | Week start |

### Design decisions

- **`emery` only.** The banners are made for it, and the boxes don't fit 144 px screens.
- **Icons are drawn in C**, so nothing depends on which glyphs system fonts have.
- **The colon is drawn as two dots**, because the font's own is too heavy and wide.
- **No `health_service_set_heart_rate_sample_period` call**, to save battery.

## How to make changes

### Move or resize something

Edit `src/c/layout.h`, then check screenshots in 12 and 24-hour mode (`pebble emu-time-format --format 24h`) and with a wide date.

### Add a setting

1. Add it to `src/pkjs/lib/config.js` and read it in `settings.js`.
2. Add its key to `messageKeys` in `package.json`.
3. Send it from `index.js`, and handle it in `main.c`.
4. Save it under a new persist key.
5. Add a case to `test/settings.test.js`.

`WeekStart` is the example to copy.

### Add a weather value

1. Add it in `encode.js` and `messageKeys`.
2. Add a field to `Weather` in `weather.c` and **raise `WX_VERSION`**, or old saved data is misread.
3. Draw it in `format_items()`, and check the widest string.
4. Keep the message under the inbox size in `main.c`.
5. Extend `test/encode.test.js`.

## Testing

Run all tests with the loop in [Getting started](#getting-started), or one with `node test/encode.test.js`. The C code has no automated tests; check it in the emulator.

| To set | Command (add `--emulator emery --vnc`) |
|---|---|
| Battery | `pebble emu-battery --percent 5` |
| Heart rate | `pebble emu-heart-rate 188` |
| Steps | `pebble emu-steps 12345` |
| Time | `pebble emu-set-time 12:58:00` |
| Settings page | `pebble emu-app-config` (needs a browser) |
| A message to the watch | `pebble send-app-message --app-uuid <uuid> --int <key>=<value>` |

Message key numbers are in `build/js/message_keys.json` after a build.

### Update the screenshots

The images in `docs/screenshots/` are emulator captures with sample values. Set battery, heart rate, steps and time as above, send weather with `pebble send-app-message`, then run `pebble screenshot --emulator emery --vnc --no-open docs/screenshots/<name>.png`. Start each name with `emery_`, which the store uses to tell the platform.

## Code conventions

C uses the Linux kernel style in `.clang-format`. JavaScript is ES5 with tabs; nothing enforces it. `nws_banner.js` stays as supplied.

## Build and release

The version is `version` in `package.json`. There is no CI: install on your own watch with `pebble install --cloudpebble`, and release with the steps below.

## Publish to the app store

`pebble publish` uploads to the Pebble Appstore. The listing text is in [store/description.md](store/description.md).

> [!IMPORTANT]
> Every `pebble publish` goes live at once. The tool marks uploads as published even without `--is-published`.

Before the first release:

- Make the GitHub repository public, or the listing's source link fails for everyone else. Check the history for private data first.
- Build from a clean, pushed `main`, with the font in `resources/fonts/`.
- Install that build on your watch and check it.

### First release

1. Sign in, unless `pebble login --status` already says you are.

   ```sh
   pebble login
   ```

2. Publish. The first run also creates your developer account if you have none.

   ```sh
   env -u CFLAGS pebble publish --no-gif-all-platforms --release-notes "First release."
   ```

3. Answer the prompts:

   | Prompt | Answer |
   |---|---|
   | App name | `Chronoscape` |
   | Version | Press Enter to keep the one from `package.json` |
   | Short description | The description from [store/description.md](store/description.md) |
   | Source URL | Press Enter to keep the GitHub address |
   | Screenshot source | `2`, local files |
   | File path | Each file listed in [store/description.md](store/description.md#screenshots-to-upload), one at a time, then an empty line |

   `--no-gif-all-platforms` and source `2` avoid capturing from the emulator, which would upload a face with no weather.

4. Open the listing in the store and check the text and screenshots. You can edit them in the web dashboard.

### Later releases

1. Raise `version` in `package.json` and merge it to `main`. The store needs a new version for each release.
2. Publish:

   ```sh
   env -u CFLAGS pebble publish --no-gif-all-platforms --release-notes "<what changed>"
   ```

   At the screenshot source prompt, choose `3` (no new screenshots) unless the face looks different.

Keep the `uuid` in `package.json`: the store uses it to match a release to its listing.

## Debugging

- `pebble install --emulator emery --vnc --logs` shows both sides' logs, including every dictionary the phone sends.
- Reinstalling over a running face logs any memory the old one leaked.

## Gotchas

- **The emulator is shared.** Every project on the machine uses the same one per platform, so another install replaces your face mid-test.
- **Emulator time:** change the minute as well as the hour, or the old time can stay on screen.
- **Heart rate lags.** The firmware smooths it and reports about every 30 seconds.
- **Calm wind** arrives from NWS as direction 0 and speed 0. It draws as a circle, not a north arrow.
- **Observations can be blank**, with no icon or description. The banner then comes from the hourly forecast.
- **NWS can return an earlier day's sunrise**, so only clock times are compared.

## LLM prompts

These are untested as written.

- "Read `docs/developer-guide.md` and `src/c/layout.h`. Move <element> as follows: <change>. Keep geometry in `layout.h`. Done when the build and `clang-format --dry-run --Werror` pass and emulator screenshots show nothing clipped."
- "The weather line shows <symptom>. Read `src/pkjs/lib/encode.js`, `nws.js` and `src/c/weather.c`. Add a failing case to `test/`, fix it, and run all tests."

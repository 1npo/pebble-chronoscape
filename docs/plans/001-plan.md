# Plan: pebble-chronoscape, new watchface layout

Request: [000-initial-request.md](000-initial-request.md). Added by the user on
2026-12-23: rename the folder and the project from `pebble-oni` to
`pebble-chronoscape`. The user renames the folder and the GitHub repo before
phase 1. Phase 1 renames everything inside the project.

| Phase | Result on the watch | Model |
|---|---|---|
| 1: Rename, port the face and build the new layout | Boxes, date, day circles, A/P; fixed banner | Opus 5.6 (`opus`) |
| 2: Live banner and weather string | Banner and icons follow NWS | Sonnet 5.6 (`sonnet`) |
| 3: Status string, week-start setting, docs | Battery, heart rate, steps; Clay setting | Sonnet 5.6 (`sonnet`) |

Phase 1 needs the most visual judgment. Phases 2 and 3 are closely specified.

## Shared context (every phase reads this)

### Where the existing face is

`src/c/main.c` in this repo is **empty**. The face the request describes (battery
bar, time, date, weather string) is `~/dev/archive/time2-oni/src/c/time2-oni.c`.
Its `src/pkjs/` is identical to this repo's. Treat the archive as read-only.
This repo has a different UUID, so it installs beside the old face, and the city
must be entered again in its settings.

### Decisions

| Topic | Decision |
|---|---|
| Platforms | `emery` only (Pebble Time 2, 200x228). The banners are built for emery only, and a 177 px box doesn't fit the 144 px watches. |
| Battery bar | Not ported. The battery returns in phase 3's status string. |
| Time font | IosevkaTerm Nerd Font Bold at **60**, from `~/dl/IosevkaTerm.zip`. The user chose it on 2026-12-23, after the phase 1 build, to replace Berkeley Mono at 52. The time is 150 px wide, which leaves room for A/P. |
| Small text | `FONT_KEY_GOTHIC_18_BOLD`, today's weather string font, for the date, weather and status strings. A/P uses `FONT_KEY_GOTHIC_14_BOLD`. |
| 24-hour mode | No A/P. The time format still follows the watch setting. |
| Weather string | Temp, dew point, wind, precipitation. Humidity is dropped. Gusts stay (`12g25`) when they fit. |
| Wind arrow | Points at the compass point the wind comes **from**, as in the request (NW is ↖). It is also wind's icon. |
| Precipitation | Chance (%) for the current hour, from the NWS hourly forecast. Observations usually have `null` precipitation. |
| Icons and arrow | Drawn in C with graphics primitives or `GPath`, about 11 px. Don't rely on system fonts having those glyphs. |
| Heart rate | The last nonzero reading, kept across restarts. Don't call `health_service_set_heart_rate_sample_period`; it costs battery. |

### Layout (emery)

Starting values, to be tuned from screenshots. Keep them in `src/c/layout.h`.
Both boxes are x=11, w=177 (175 plus a 1 px border on each side).

| Element | y | h | Notes |
|---|---|---|---|
| Weather box | 12 | 47 | Image at (12, 13), 175x45 |
| Weather string | 65 | 22 | Within the box width |
| Time box | 93 | 76 | Date top left, circles top right, time below |
| Status string | 175 | 22 | Within the box width |

- Circles: 7 px across, 3 px apart, 67 px in total, vertically centered on the
  date. All are outlines except today's.
- A/P: immediately right of the time, its baseline level with the bottom of the digits.

### Code structure

| File | Holds |
|---|---|
| `main.c` | Init, event subscriptions, window |
| `layout.h` | Geometry constants |
| `time_box.c/.h` | Border, date, circles, time, A/P |
| `weather.c/.h` | Weather state, persistence, inbox parsing, banner, weather string |
| `status.c/.h` | Status string (phase 3) |
| `icons.c/.h` | Icons and wind arrow (phase 2 on) |

### Conventions

- Load skills `c-projects`, `git-commit`, `git-workflow`, `claude-planning-docs`
  and `docs-project`.
- JS is ES5 with tabs. Leave the imported `nws_banner.js` as supplied.
- Ignore the unused forecast keys in `messageKeys` (`HrStart` and so on).
- For direct NWS requests from the shell, use a generic User-Agent with no
  personal details.

### Checks

```sh
env -u CFLAGS pebble build
clang-format --dry-run --Werror src/c/*.c src/c/*.h
for t in test/*.test.js; do node "$t" || break; done
pebble install --emulator emery --vnc
pebble screenshot --emulator emery --vnc --no-open <scratch dir>/shot.png
```

- Always build with `env -u CFLAGS`. The user's shell exports
  `CFLAGS="-O3 -ffast-math -march=native"`, which breaks the ARM compiler
  (`unrecognized -march target: native`; tested 2026-12-23).
- This machine has no display, hence `--vnc`.
- Look at every screenshot. Useful emulator commands: `emu-set-time`,
  `emu-time-format`, `emu-battery`, `emu-heart-rate`, `emu-steps`. Check each
  one's `--help`.
- If the emulator won't run, say so. Don't report visuals as verified.

### Starting and finishing a phase

**Start:** read this section, `git log`, and the earlier phases' Results. If the
previous phase's branch is unmerged, the user starting this phase means they
approved it: merge and push it as `git-workflow` describes, then branch from `main`.

**Finish:**

1. Run the checks, then fill in the phase's Results here: what changed from the
   plan, final layout numbers, anything cut and which phase picks it up.
2. Commit on the phase branch. Don't merge yet, because the user reviews on the
   watch first. Don't bump the version.
3. End the reply with:
   - a short list of what to look at on the watch;
   - this block, for reloading the app:

     ```sh
     cd ~/dev/projects/pebble-chronoscape && env -u CFLAGS pebble build && pebble install --cloudpebble
     ```

     If that reports an authentication error: `pebble login --cloudpebble`;
   - the next phase's start line in its own code block, and the model to use
     (`/model <name>`), both given in that phase's section;
   - a note that fixes should be requested in the current session, before
     starting the next phase.

## Phase 1: Rename, port the face and build the new layout

- Start line: `Start phase 1 as outlined in docs/plans/001-plan.md`
- Model: `/model opus`
- Branch: `feat/new-layout`

Read first: Shared context, the archived `time2-oni.c` and `package.json`, and
the zip's `README.md`.

1. Create the branch. Commit `docs/plans/` first if it is untracked.
2. Rename the project, in its own commit:
   - Check that the folder is `~/dev/projects/pebble-chronoscape` and that
     `origin` points at `1npo/pebble-chronoscape`. If either is wrong, stop and
     tell the user. Don't move the folder a session is running in.
   - Replace `pebble-oni` with `pebble-chronoscape` in `package.json` (`name` and
     `displayName`), `package-lock.json` (twice), `README.md` and
     `src/pkjs/lib/http.js`. Keep the UUID.
   - Untrack `.lock-waf_linux_build` and add `.lock-waf*` to `.gitignore`. It is
     generated, and holds the old absolute paths and a dump of the user's shell
     environment. Delete the file and `build/`, so nothing points at the old path.
   - `git grep pebble-oni` then matches only files in `docs/plans/`.
3. Set `targetPlatforms` to `["emery"]`.
4. Copy `BerkeleyMono-Bold.ttf` from the archive to `resources/fonts/`. It is
   gitignored on purpose, so never commit it. Declare it as `FONT_TIME_52` with
   `characterRegex` `[0-9:]`.
5. Extract the zip to a new scratch directory and import from it:
   - `images/*.png` to `resources/images/`;
   - `wx_banners.h` to `src/c/`;
   - `nws_banner.js` to `src/pkjs/lib/` (used in phase 2);
   - the 80 entries of `package_resources.json` into `pebble.resources.media`.
6. Port the face into the modules above, without the battery bar and with its
   fonts destroyed on unload. Keep the current weather text and message handling
   for now, moved to its new position.
7. Draw the weather box with a fixed `WX_SKC_DAY` banner. Write the banner
   function so that it takes an index 0-79, ignores anything else, and frees the
   old bitmap after the swap.
8. Draw the time box: border, date, circles, time, A/P. Take the first day of the
   week from one variable, default Monday (`tm_wday` 1), which phase 3 makes
   configurable.
9. Tune `layout.h` from screenshots.

**Accept when**

- The build and formatting checks pass, and produce `build/pebble-chronoscape.pbw`.
- Screenshots show nothing clipped or overlapping at 12:58 PM, 8:08 AM and in
  24-hour mode, including with a wide date such as `Wed Nov 30`.
- The filled circle is first on a Monday and last on a Sunday.
- No battery bar appears.

**Cut line:** none; phase 2 builds on all of it.

**Watch review:** yes. Check legibility, spacing, circle size and A/P size.

### Results

Built 2026-12-23 on `feat/new-layout`, and merged when phase 2 started.

- After the first build the user asked for two changes: the IosevkaTerm font (see
  Decisions), and a User-Agent in `http.js` that names only the repo, with no
  email address. Step 4 and its `FONT_TIME_52` are superseded: the resource is
  `FONT_TIME_60`, from `resources/fonts/IosevkaTermNerdFont-Bold.ttf`. The font
  file is 14 MB and gitignored, so whoever builds the project must supply it.
- Final layout: as planned, except the weather string is at y=64 (was 65). Inside
  the time box: date text at (5, 0), circles centered on y=12, time at y=10, A/P
  at y=56, which puts it level with the bottom of the digits.
- `wx_banners.h` was reformatted with `clang-format` so the check passes.
- The banner function is `show_banner()` in `weather.c`, private to that file. The
  first day of the week is `s_week_start` in `time_box.c`.
- Checked in the emulator: 12:58 PM on a Monday, 8:08 AM on a Sunday, and
  10:58 PM and 20:47 (24-hour) on `Wed Nov 30`. No city was set, so the only
  weather string seen was `Set city`.
- Changes after the first watch review, 2026-12-23: the boxes have rounded corners
  (`BOX_RADIUS` 6); the date is all capitals; the hours and minutes are drawn
  separately, with a small two-dot colon in a 13 px gap. The banner is drawn in
  the weather box's update proc, which clears the corners, so there is no
  `BitmapLayer`. A/P moved left with the narrower time.
- NWS reports calm wind as direction 0 and speed 0, which showed as `N0` and read
  as "NO". A speed of 0 now shows `calm`. Phase 2 step 7 replaces that with the
  small circle.
- To test weather text without a city, use `pebble send-app-message --int` with
  the key numbers in `build/js/message_keys.json`.
- When changing the emulator's time, change the minute too. Going from 08:08 to
  20:08 once left the old time on screen.
- Nothing was cut.

## Phase 2: Live banner and weather string

- Start line: `Start phase 2 as outlined in docs/plans/001-plan.md`
- Model: `/model sonnet`
- Branch: `feat/live-weather`

Read first: Shared context, `src/pkjs/index.js`, `src/pkjs/lib/{nws,encode,nws_banner}.js`,
`src/c/weather.c`, and the phase 1 Results.

### Phone side

1. In `nws.js`, store `astronomicalData.sunrise` and `sunset` from `/points` in
   the point cache. Change the cache prefix to `pts2:` so old entries without
   them aren't used, and make `clearCache` match.
2. Add a fetch of the cached `forecastHourly` URL that returns the period whose
   `startTime <= now < endTime`. A failure here must not fail the refresh.
   Precipitation is then missing.
3. Choose the banner with `indexFor(obs.icon, obs.textDescription, sun)`. If that
   is `-1`, use the hourly period's `icon` and `shortForecast`. This fallback is
   needed in practice: on 2026-12-23 station KBKF returned a fresh observation
   with `icon: null` and an empty `textDescription`. If both fail, send `-1` and
   the watch keeps its banner.
4. In `encode.js`, replace `CurHumidity` with `CurDewpoint` (°C converted like
   temperature), and add `CurPrecip` (`probabilityOfPrecipitation.value`) and
   `BannerIndex`. Update `messageKeys` to match. The message is about 100 bytes;
   open the inbox at 256.
5. Extend the tests: dew point in both units, missing precipitation, current
   period selection, a null observation icon falling back to the forecast, and
   both failing.

### Watch side

6. Replace the persisted weather text with a versioned struct (values, banner
   index, observation time) under a new key. Restore it at launch, so the face
   isn't blank before the phone answers. With no saved data, leave the box empty.
7. Draw the weather string as icon and value pairs, centered in the box width:
   thermometer, droplet, wind arrow, umbrella. Use 8 arrow directions. When the
   direction is missing or the speed is 0, draw a small circle instead.
8. Measure before drawing. If the string is wider than 177 px, drop the gust
   first, then tighten the gaps.
9. Keep `--` for missing values, the leading `~` for data over 2 hours old, and
   the status messages (`Set city`, `No network` and so on). A failed refresh
   must leave the banner alone.

**Accept when**

- Tests, build and formatting checks pass.
- With a real city, the emulator shows a banner and values that match the NWS
  responses for that moment.
- Temporary test values, removed before committing, show that all 8 arrows are
  correct and that a wide case (`-12°`, `-20°`, 25 gusting 40, 100%) fits.

**Cut line:** if time runs short, move step 8's gap tightening to phase 3.

**Watch review:** yes. The user must first set city and state in the Pebble phone
app's settings for `pebble-chronoscape`. Check icon legibility, the arrow, and the banner
against the weather outside.

### Results

Built 2026-12-23 on `feat/live-weather`, and merged when phase 3 started.

- Phone: `nws.getConditions()` replaces `getLatestObservation()` and returns the
  observation, the current hourly period (or null) and sunrise and sunset.
  `test/nws.test.js` checks that a failed forecast doesn't fail the refresh.
- Watch: the string is drawn by a custom layer in `weather.c`. Icons are pixel
  patterns in `icons.c`; six of the arrows are rotations of the other two.
  Saved data is persist key 2, and the old key 1 is deleted at launch.
- Layout, in `layout.h`: icons at y=8 in the string's layer, 2 px before the
  value and 7 px between pairs (1 and 4 when tight).
- Calm and unknown direction show a small circle before the speed (`0` or `--`).
- Not in the plan: a gust is hidden when the wind speed is missing, which
  otherwise showed `--g24`.
- Checked in the emulator with Denver, CO against NWS at the same moment. KBKF
  had no icon or description, so the banner came from the forecast. All 8 arrows
  and the wide case fit; the wide case drops the gust.
- At the user's request, words and letters in the weather string are capitals:
  the gust is `9G25`, and the status messages are `SET CITY`, `NO NETWORK` and so
  on. Phase 3 writes its docs with these spellings.
- Nothing was cut.

## Phase 3: Status string, week-start setting, docs

- Start line: `Start phase 3 as outlined in docs/plans/001-plan.md`
- Model: `/model sonnet`
- Branch: `feat/status-string`

Read first: Shared context, `src/c/{icons,time_box,main}.c`, `src/pkjs/index.js`,
`src/pkjs/lib/{config,settings}.js`, and the Results of phases 1 and 2. Also load
`docs-readme`, `docs-user-guide` and `docs-dev-guide`.

1. Add `health` to `capabilities`.
2. Build the status string. Measure the percentage, heart, heart rate, foot and
   steps with small fixed gaps, and place them against the right edge of the box
   width. The battery icon takes all the width left over on the left, starting at
   the box's left edge.
3. Fill the battery icon in proportion to the charge. Black fill is enough. Give
   it a minimum width of 16 px; if it would be narrower, tighten the gaps.
4. Heart rate: on `HealthEventHeartRateUpdate` and `HealthEventSignificantUpdate`,
   read `health_service_peek_current_value(HealthMetricHeartRateBPM)`. Ignore 0,
   and save the last nonzero value on exit. Show `--` until there is one.
5. Steps: `health_service_sum_today(HealthMetricStepCount)`, on movement and
   significant updates. Show `--` if the metric isn't accessible.
6. Redraw only when a displayed value changes. Subscribe to battery updates.
7. Add a Clay select `WeekStart` (all seven days as `0`-`6`, Sunday `0`, default
   Monday) under a "Date" heading. Add it to `messageKeys` and `settings.js`.
8. Send `WeekStart` with each weather message, and in its own message when
   settings are saved. `refresh()` returns early while a request is in flight, so
   it can't be relied on to deliver the setting. Handle it in C before the
   `WxStatus` check, because that check returns early. Persist it on the watch.
9. Docs: rewrite `README.md` for the watchface (emery only, an emulator
   screenshot, a link to each guide, and that the IosevkaTerm font must be supplied by
   whoever builds it). Create `docs/user-guide.md` and `docs/developer-guide.md`.

**Accept when**

- Tests, build and formatting checks pass.
- Screenshots at 100%, 50% and 5% battery show the right fill, and
  `100%` / `188` / `12345` fits with a visible battery icon.
- Changing the week start moves the filled circle without a restart, and the
  choice survives a restart, with and without a city set.
- The docs match the face.

**Cut line:** the docs can move to a follow-up phase; add it here if so.

**Watch review:** yes. Check heart rate and steps against the watch's Health app,
and change the week start in settings. Once the user approves, merge and push in
the same session, because no later phase will do it. There is no next start line.

### Results

Built 2026-12-23 on `feat/status-string`, and approved on the watch the same day.

- `status.c` holds the status string; the heart and foot are in `icons.c`. New
  persist keys: 3 (heart rate) and 4 (week start).
- Layout, in `layout.h`: the string is at y=175; 2 px between an icon and its
  value and 6 px between items (1 and 3 when the battery would be under 16 px).
- `WeekStart` also travels with status messages, so it reaches the watch with no
  city set.
- The docs are `README.md`, `docs/user-guide.md` and `docs/developer-guide.md`.
  The developer guide's LLM prompts are untested.
- Checked in the emulator: battery at 100, 50 and 5%, `188` and `12345`, and the
  week start changed through the settings page, with and without a city, then
  restarted. The firmware smooths the heart rate, so it lags a set value by up to
  about 30 seconds.
- The emulator is shared by every project on the machine. A `pebble-dark-nws`
  install took it over mid-test, so testing moved to a private one, using its own
  `TMPDIR` and `XDG_DATA_HOME` and no `--vnc`.
- After the first build, at the user's request, all four elements moved down 11 px
  to center them, with 23 px above and below: weather box y=23, weather string
  y=75, time box y=104, status string y=186. These replace the y values above and
  in the earlier phases.
- At the user's request, the battery fill is colored instead of black (step 3):
  green above 40%, yellow from 21% to 40%, red at 20% or below, as on the old face.
- Nothing was cut.
- Before merging, the README was expanded on the model of `pebble-eco-stopwatch`,
  with screenshots in `docs/screenshots/`.
- Later the same day, at the user's request, the time font changed from
  IosevkaTerm Bold to Heavy, still at 60.

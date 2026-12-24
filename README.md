# pebble-chronoscape

A watchface for the Pebble Time 2 that shows the time, a picture of the sky, current conditions from the US National Weather Service, and your battery, heart rate and steps.

[Get it from the Pebble Appstore](https://apps.repebble.com/chronoscape_4dc07233fbf9463692c8df17).

## Screenshots

The banner follows the weather and the time of day, and the battery changes color as it drains:

| Partly cloudy, morning | Rain, night | Snow, dawn | Thunderstorm, dusk (24-hour) |
|---|---|---|---|
| ![Partly cloudy morning](docs/screenshots/emery_partly-cloudy-day.png) | ![Rainy night, yellow battery](docs/screenshots/emery_rain-night.png) | ![Snowy dawn, red battery](docs/screenshots/emery_snow-dawn.png) | ![Thunderstorm at dusk in 24-hour time](docs/screenshots/emery_storm-dusk.png) |

Until you set a city, the banner box is empty:

| First run |
|---|
| ![First run, asking for a city](docs/screenshots/emery_first-run.png) |

The screenshots come from the emulator with sample values.

## The face

| From the top | Shows |
|---|---|
| Banner | The sky now: 20 conditions, each at dawn, day, dusk and night |
| Condition | The sky in words, such as `PARTLY CLOUDY` |
| Weather | 🌡 temperature, 💧 dew point, wind arrow and speed (`G` for gusts), ☂ chance of precipitation |
| Time box | Date, seven circles for the week with today filled, and the time |
| Status | Battery, heart rate and today's steps |

The wind arrow points to where the wind comes **from**. City, units and the first day of the week are [settings](docs/user-guide.md#settings).

## Battery design

- The screen is driven by the minute tick and by battery and health events. There are no animations or app timers.
- Weather is fetched at launch, when settings are saved, and every half hour.
- The watchface never raises the heart rate sampling rate; it reads what the watch already measures.
- The last weather and heart rate are saved on the watch, so a restart doesn't show a blank face.

## Build and install

To change the watchface or run your own build; otherwise install it from the Appstore. You need the [Pebble SDK](https://developer.repebble.com) and the font file `IosevkaTermNerdFont-Heavy.ttf`, which is not in this repository. Take it from `IosevkaTerm.zip` on the [Nerd Fonts downloads page](https://www.nerdfonts.com/font-downloads).

```sh
mkdir -p resources/fonts
cp <path to>/IosevkaTermNerdFont-Heavy.ttf resources/fonts/
env -u CFLAGS pebble build     # drops host CFLAGS, which the ARM compiler rejects
pebble install --cloudpebble   # sends it to your watch through your phone
```

Then set your city and state in the watchface's settings in the Pebble phone app. Weather works for US locations only.

## Status

Active. A personal project with one maintainer, for the Pebble Time 2 (`emery`) only.

## Documentation

For wearers, in the [user guide](docs/user-guide.md):

- [Install the watchface](docs/user-guide.md#install-the-watchface)
- [Read the face](docs/user-guide.md#read-the-face)
- [Settings](docs/user-guide.md#settings)
- [Troubleshooting](docs/user-guide.md#troubleshooting)

For developers, in the [developer guide](docs/developer-guide.md):

- [Getting started](docs/developer-guide.md#getting-started)
- [Architecture](docs/developer-guide.md#architecture)
- [How to make changes](docs/developer-guide.md#how-to-make-changes)

## Acknowledgements

- The time is set in [Iosevka](https://github.com/be5invis/Iosevka) by Renzhi Li (aka Belleve Invis), in the [Nerd Fonts](https://github.com/ryanoasis/nerd-fonts) IosevkaTerm build, used under the SIL Open Font License, Version 1.1.
- Weather comes from the [National Weather Service](https://www.weather.gov/documentation/services-web-api), and city lookup from the US Census Bureau's TIGERweb.
- Settings use [Clay](https://github.com/pebble/clay).
- This project was built with assistance from Claude.

## License

MIT. See [LICENSE](LICENSE).

# User guide

How to install, set up and read the pebble-chronoscape watchface. To change its code, see the [developer guide](developer-guide.md).

- [Install the watchface](#install-the-watchface)
- [Read the face](#read-the-face)
- [Settings](#settings)
- [When things update](#when-things-update)
- [Troubleshooting](#troubleshooting)
- [Limitations](#limitations)

## Install the watchface

Install it from the [Pebble Appstore listing](https://apps.repebble.com/chronoscape_4dc07233fbf9463692c8df17), then set your city as in step 4 below.

To build it yourself instead, you need a Pebble Time 2 paired with the Pebble phone app, and a computer with the [Pebble SDK](https://developer.repebble.com).

1. **Add the font.** Download `IosevkaTerm.zip` from the [Nerd Fonts downloads page](https://www.nerdfonts.com/font-downloads) and copy `IosevkaTermNerdFont-Heavy.ttf` from it to `resources/fonts/` in your clone, creating the folder. Without it, the build stops with `FileNotFoundError`.
2. **Sign in once.** Run `pebble login --cloudpebble`.
3. **Build and send it to your watch.**

   ```sh
   pebble build
   pebble install --cloudpebble
   ```

4. **Set your city.** Open the watchface's settings in the Pebble phone app, enter your city and state, and tap **Save**. The banner and weather appear within a few seconds.

To upgrade, pull the new code and repeat step 3. To remove it, delete the watchface in the Pebble phone app.

## Read the face

![The watchface on a partly cloudy morning](screenshots/emery_partly-cloudy-day.png)

### Banner

A picture of the sky: clear, cloud, rain, snow, fog, smoke and so on. It has separate versions for dawn, day, dusk and night. Dawn and dusk last 40 minutes either side of sunrise and sunset.

### Condition

The sky in words, as the weather station reports it, such as `PARTLY CLOUDY`. If the station says nothing, it is the forecast for the current hour. A long description ends in `...`.

### Weather

| Icon | Value |
|---|---|
| Thermometer | Temperature |
| Droplet | Dew point |
| Arrow | Wind speed. The arrow points to where the wind comes **from**: ↖ is a northwest wind. |
| Small circle, in place of the arrow | Calm, or no wind direction reported |
| Umbrella | Chance of precipitation in the current hour |

- `G` after the wind speed is the gust speed: `9G25` is a 9 wind gusting to 25. The gust is left out when the line would not fit.
- `--` means the weather station did not report that value.
- A leading `~` means the observation is more than 2 hours old.

### Time box

- The date is at the top left.
- The seven circles are the days of your week. The filled one is today.
- `A` or `P` follows the time in 12-hour mode. The 12 or 24-hour format follows the watch's own setting.

### Status line

From left to right: a battery that fills with the charge (green above 40%, yellow from 21% to 40%, red at 20% or below), the charge in percent, your heart rate, and today's steps.

The heart rate is the watch's last smoothed reading, so it can trail a sudden change. It shows `--` until the watch has taken a reading. Steps show `--` when the watch does not share step data, for example when health tracking is off.

## Settings

Open them from the watchface's entry in the Pebble phone app.

| Setting | Choices | Default |
|---|---|---|
| City | A US city or census-designated place | None |
| State | The 50 states, DC and PR | CO |
| Units | Imperial (°F, mph) or Metric (°C, km/h) | Imperial |
| Week starts on | Sunday to Saturday | Monday |

## When things update

| What | When |
|---|---|
| Weather and banner | When the face starts, when you save settings, and every half hour |
| Time, date | Every minute |
| Battery, heart rate, steps | When the watch reports a change |

The last weather is saved on the watch and shown at once after a restart.

## Troubleshooting

These messages take the place of the weather line, and the condition is hidden. The banner stays as it was.

| Message or symptom | Cause and fix |
|---|---|
| `SET CITY` | No city is saved. Enter a city and state in the settings. |
| `CITY NOT FOUND` | The city was not found in that state. Check the spelling. |
| `NO NETWORK` | The phone could not reach the weather services. Check its connection. |
| `NO DATA` | No nearby station has a recent observation. It is retried on the next update. |
| `ERROR` | The watch received a status it does not recognize. Reinstall the watchface. |
| The banner box is empty | No weather has arrived yet on this install. |
| `pebble install --cloudpebble` reports an authentication error | Run `pebble login --cloudpebble`, then install again. |

To see the phone side's messages while installing, run `pebble install --cloudpebble --logs`.

## Limitations

- Pebble Time 2 only.
- US locations only: weather comes from the [National Weather Service](https://www.weather.gov/documentation/services-web-api), and cities are looked up with the US Census.
- Some stations omit values, such as wind, which then show `--`.

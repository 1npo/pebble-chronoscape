# pebble-chronoscape

A watchface for the [Pebble Time 2](https://developer.repebble.com) (the `emery` platform) that shows the time, a weather banner and conditions from the US National Weather Service, and your battery, heart rate and steps.

![The watchface: a weather banner, conditions, the date and time, and a status line](docs/images/screenshot.png)

From the top:

- **Banner:** a picture of the current conditions at dawn, day, dusk or night.
- **Weather:** temperature, dew point, wind and chance of precipitation.
- **Time box:** date, the day of the week as seven circles, and the time.
- **Status:** battery, heart rate and steps.

## Install

You build it yourself. You need the [Pebble SDK](https://developer.repebble.com) and the font file `IosevkaTermNerdFont-Bold.ttf`, which is not in this repository: take it from `IosevkaTerm.zip` on the [Nerd Fonts downloads page](https://www.nerdfonts.com/font-downloads) and copy it to `resources/fonts/`.

```sh
pebble build
pebble install --cloudpebble   # sends it to your watch through your phone
```

Then set your city and state in the watchface's settings in the Pebble phone app. Weather works for US locations only.

## Status

Active. A personal project by one maintainer, built for the Pebble Time 2 only.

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

## License

MIT. See [LICENSE](LICENSE).

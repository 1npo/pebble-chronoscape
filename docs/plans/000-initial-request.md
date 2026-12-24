# Initial request

The user's request of 2026-12-23, lightly tidied: one sentence that was split
across two bullets is rejoined.

Write the plan for implementing the following changes to this Pebble watchface.
When you're done with each phase, give me a copy-pasteable prompt I can use to
kick off the next session, and tell me which model to use in that session. If I
need to review your output on my watch after a phase, also give me
copy-pasteable commands that will reload the app back onto my watch. I use
`--cloudpebble`, look at my zsh history for example.

* Layout
  * Battery bar
    * Remove this for now. It will be re-added in a different format.
  * Weather box
    * Add a box to the top of the screen that contains a 175x45 image with a 1px
      black border.
    * See `$HOME/dl/pebble_time_2_weather_banners.zip` for the images and details
      about how to use them. The banner should change to reflect current weather
      conditions per NWS.
  * Time box
    * Keep the date and time together, but move them down to make room for the
      weather box.
    * Wrap the date and time in a 1px border that has the same width as the
      weather box, and tall enough to hold its contents.
    * The date should become smaller - about the same size as the current weather
      string. It stays inside the box but gets aligned to the top left of the
      time box.
    * Add a line of 7 small empty circles inside the box aligned to the top
      right. The leftmost box is the first day of the week (configurable, default
      is Monday). The circle for the current day is always filled in.
    * A very small P or A should be added to the right of the time, aligned to
      the bottom, depending on whether it's AM or PM.
* Status string
  * Add a string beneath the time box that contains the following, in this order,
    from left to right: battery icon, battery charge percentage, heart icon, last
    reading of heart rate, foot icon, last reading of steps.
  * These elements should be as close together as they can be while still being
    legible. The battery icon should stretch to fill the empty space, and get
    filled up or emptied according to the current percentage.
* Current weather string
  * Move this string up so it sits between the weather banner box and the main
    time box.
  * Instead of typing the direction as characters (eg, NW), use an arrow
    character (eg, ↖).
  * Include an icon or character before each number to indicate what the number
    is referring to. It should show temp, dew point, wind, and precipitation.

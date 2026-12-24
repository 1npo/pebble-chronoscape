/* NWS API condition -> banner file name. Plain ES5, for PebbleKit JS (src/pkjs).
 *
 *   var nws = require('./nws_banner');
 *   nws.bannerFor(icon, text, { now: Date, sunrise: x, sunset: y });   // 'ra_heavy_dusk'
 *
 * icon: properties.icon, or a forecast period's icon (may be null)
 * text: properties.textDescription, or a forecast period's shortForecast
 * sunrise, sunset: Date or ISO string, from properties.astronomicalData of /points/{lat},{lon}
 * Leave out sunrise/sunset and you get only day or night, taken from the icon URL.
 * Returns null when nothing matches: keep showing the last banner.
 */
var ICONS = {
  skc: 'skc',
  few: 'few',
  sct: 'sct',
  bkn: 'bkn',
  ovc: 'ovc',
  wind_skc: 'wind',
  wind_few: 'wind',
  wind_sct: 'wind',
  wind_bkn: 'wind',
  wind_ovc: 'wind',
  snow: 'sn',
  rain_snow: 'fzra',
  rain_sleet: 'fzra',
  snow_sleet: 'fzra',
  fzra: 'fzra',
  rain_fzra: 'fzra',
  snow_fzra: 'fzra',
  sleet: 'fzra',
  rain: 'ra',
  rain_showers: 'ra',
  rain_showers_hi: 'minus_ra',
  tsra: 'tsra',
  tsra_sct: 'tsra',
  tsra_hi: 'tsra',
  tornado: 'tor',
  hurricane: 'hur',
  tropical_storm: 'hur',
  dust: 'du',
  smoke: 'fu',
  haze: 'fu',
  hot: 'hot',
  cold: 'cold',
  blizzard: 'blizzard',
  fog: 'fg'
};

// First match wins, so severe weather comes first and plain sky cover last.
var TEXT = [
  [/tornado|funnel|water ?spout/i, 'tor'],
  [/hurricane|typhoon|tropical|trop\. storm/i, 'hur'],
  [/thunder|t-?storm/i, 'tsra'],
  [/blizzard/i, 'blizzard'],
  [/freezing (rain|drizzle|spray)|sleet|ice pellets|hail|snow pellets|wintry mix|(rain|drizzle).*snow|snow.*(rain|drizzle)/i, 'fzra'],
  [/snow|flurries/i, 'sn'],
  [/heavy (rain|showers)/i, 'ra_heavy'],
  [/light (rain|showers)|drizzle|sprinkles/i, 'minus_ra'],
  [/rain|showers/i, 'ra'],
  [/fog|mist/i, 'fg'],
  [/dust|sand|volcanic ash/i, 'du'],
  [/smoke|haze/i, 'fu'],
  [/wind|breezy|blustery/i, 'wind'],
  [/^hot\b/i, 'hot'],
  [/^cold\b|frost|ice crystals/i, 'cold'],
  [/mostly (sunny|clear)|few clouds/i, 'few'],
  [/partly (sunny|cloudy)/i, 'sct'],
  [/mostly cloudy|increasing clouds|decreasing clouds/i, 'bkn'],
  [/cloudy|overcast/i, 'ovc'],
  [/sunny|clear|fair/i, 'skc']
];
var TIMES = ['dawn', 'day', 'dusk', 'night'];
var BANNERS = ['skc', 'few', 'sct', 'bkn', 'ovc', 'minus_ra', 'ra', 'ra_heavy', 'tsra', 'sn', 'fg', 'wind', 'blizzard', 'fzra', 'fu', 'du', 'hot', 'cold', 'tor', 'hur'];
var TWILIGHT_MS = 40 * 60 * 1000;   // dawn and dusk last this long either side of sunrise and sunset

function fromText(text) {
  for (var i = 0; text && i < TEXT.length; i++) if (TEXT[i][0].test(text)) return TEXT[i][1];
  return null;
}

function condition(icon, text) {
  // .../icons/land/day/rain,40/snow,60?size=medium -> the first condition, "rain"
  var m = /\/icons\/[^\/]+\/(?:day|night)\/([a-z_]+)/.exec(icon || '');
  var banner = m && ICONS.hasOwnProperty(m[1]) ? ICONS[m[1]] : null;
  if (!banner) return fromText(text);
  // NWS has one icon for all rain, so the strength comes from the wording
  if (banner === 'ra' || banner === 'minus_ra') {
    if (/heavy (rain|showers)/i.test(text || '')) return 'ra_heavy';
    if (/light (rain|showers)|drizzle|sprinkles/i.test(text || '')) return 'minus_ra';
  }
  return banner;
}

function timeOfDay(icon, o) {
  if (o && o.sunrise && o.sunset) {
    // NWS can return an earlier day's times, so compare clock positions, not dates
    var DAY = 864e5, t = +(o.now || new Date()), up = +new Date(o.sunrise), down = +new Date(o.sunset);
    var mod = function (x) { return ((x % DAY) + DAY) % DAY; };
    var near = function (x) { var d = mod(t - x); return Math.min(d, DAY - d) <= TWILIGHT_MS; };
    if (near(up)) return 'dawn';
    if (near(down)) return 'dusk';
    return mod(t - up) < mod(down - up) ? 'day' : 'night';
  }
  return /\/night\//.test(icon || '') ? 'night' : 'day';
}

function bannerFor(icon, text, o) {
  var c = condition(icon, text);
  return c ? c + '_' + timeOfDay(icon, o) : null;
}

// Single number (0-79) to send to the watch: BANNERS index * 4 + TIMES index. -1 if there is no match.
function indexFor(icon, text, o) {
  var c = condition(icon, text);
  return c ? BANNERS.indexOf(c) * 4 + TIMES.indexOf(timeOfDay(icon, o)) : -1;
}

module.exports = { bannerFor: bannerFor, indexFor: indexFor, condition: condition, timeOfDay: timeOfDay, BANNERS: BANNERS, TIMES: TIMES };

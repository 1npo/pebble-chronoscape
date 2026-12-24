// Pure functions: no I/O, unit-testable in Node.
var banner = require('./nws_banner');

var MISSING = -32768;

// Status codes sent in WxStatus.
var STATUS = { OK: 0, NO_OBS: 1, NETWORK: 3, NOT_FOUND: 4, NO_CITY: 5 };

function num(field) {
	if (!field || field.value === null || field.value === undefined) return null;
	return typeof field.value === 'number' ? field.value : null;
}

function orMissing(n) {
	return n === null ? MISSING : Math.round(n) || 0;
}

// The hourly forecast period covering `now` (ms), or null.
function currentPeriod(periods, now) {
	for (var i = 0; periods && i < periods.length; i++) {
		var p = periods[i];
		if (Date.parse(p.startTime) <= now && now < Date.parse(p.endTime)) return p;
	}
	return null;
}

// 0-79, or -1 when neither the observation nor the forecast names a condition.
function bannerIndex(obs, period, sun) {
	var i = banner.indexFor(obs.icon, obs.textDescription, sun);
	if (i < 0 && period) i = banner.indexFor(period.icon, period.shortForecast, sun);
	return i;
}

// Fits the watch's buffer. The watch ellipsizes what doesn't fit the screen.
var CONDITION_MAX = 39;

// What the station reports, else what the forecast says for this hour.
function condition(obs, period) {
	var text = obs.textDescription || (period && period.shortForecast) || '';
	return text.toUpperCase().slice(0, CONDITION_MAX);
}

// obs: NWS observation `properties`. units: 'us' | 'si'.
// period: current hourly forecast period, or null. sun: {sunrise, sunset, now}.
function encodeCurrent(obs, units, period, sun) {
	var imperial = units !== 'si';
	var t = num(obs.temperature);
	var ws = num(obs.windSpeed);
	var wg = num(obs.windGust);
	var dew = num(obs.dewpoint);
	var precip = num(period && period.probabilityOfPrecipitation);
	var dir = num(obs.windDirection);

	if (imperial) {
		if (t !== null) t = t * 9 / 5 + 32;
		if (dew !== null) dew = dew * 9 / 5 + 32;
		if (ws !== null) ws = ws / 1.609344;
		if (wg !== null) wg = wg / 1.609344;
	}

	var ts = Math.floor(new Date(obs.timestamp).getTime() / 1000);
	return {
		WxStatus: STATUS.OK,
		ObsTime: isNaN(ts) ? MISSING : ts,
		CurTemp: orMissing(t),
		CurDewpoint: orMissing(dew),
		CurWindDir: dir === null ? MISSING : Math.round(dir) % 360,
		CurWindSpeed: orMissing(ws),
		CurWindGust: orMissing(wg),
		CurPrecip: orMissing(precip),
		BannerIndex: bannerIndex(obs, period, sun),
		CurCondition: condition(obs, period)
	};
}

module.exports = { MISSING: MISSING, STATUS: STATUS, currentPeriod: currentPeriod, encodeCurrent: encodeCurrent };

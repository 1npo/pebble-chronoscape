var assert = require('assert');
var e = require('../src/pkjs/lib/encode');

var obs = {
	timestamp: '2026-10-08T12:00:00+00:00',
	temperature: { value: 20 }, dewpoint: { value: 10 },
	windDirection: { value: 359.6 }, windSpeed: { value: 16.09344 },
	windGust: { value: null }
};
var us = e.encodeCurrent(obs, 'us');
assert.strictEqual(us.CurTemp, 68);
assert.strictEqual(us.CurDewpoint, 50);
assert.strictEqual(us.CurPrecip, e.MISSING);
assert.strictEqual(us.BannerIndex, -1);
assert.strictEqual(us.CurWindDir, 0);
assert.strictEqual(us.CurWindSpeed, 10);
assert.strictEqual(us.CurWindGust, e.MISSING);
assert.strictEqual(us.ObsTime, 1791460800);

var si = e.encodeCurrent(obs, 'si');
assert.strictEqual(si.CurTemp, 20);
assert.strictEqual(si.CurDewpoint, 10);
assert.strictEqual(si.CurWindSpeed, 16);

obs.temperature.value = -17.8;
assert.strictEqual(e.encodeCurrent(obs, 'us').CurTemp, 0);
// Current period: start is inclusive, end is exclusive.
var periods = [
	{ startTime: '2026-10-08T07:00:00-05:00', endTime: '2026-10-08T08:00:00-05:00' },
	{ startTime: '2026-10-08T08:00:00-05:00', endTime: '2026-10-08T09:00:00-05:00' }
];
var at = function (s) { return e.currentPeriod(periods, Date.parse(s)); };
assert.strictEqual(at('2026-10-08T12:00:00Z'), periods[0]);
assert.strictEqual(at('2026-10-08T13:00:00Z'), periods[1]);
assert.strictEqual(at('2026-10-08T14:00:00Z'), null);
assert.strictEqual(at('2026-10-08T11:00:00Z'), null);
assert.strictEqual(e.currentPeriod(undefined, 0), null);

// Banner: the observation wins, then the forecast, then -1.
var banner = require('../src/pkjs/lib/nws_banner');
var sun = {
	sunrise: '2026-10-08T12:00:00Z', sunset: '2026-10-08T23:00:00Z',
	now: new Date('2026-10-08T18:00:00Z')
};
var period = {
	probabilityOfPrecipitation: { value: 40 }, shortForecast: 'Light Rain',
	icon: 'https://api.weather.gov/icons/land/day/rain,40?size=small'
};
var day = function (name) { return banner.BANNERS.indexOf(name) * 4 + 1; };
var seen = { icon: null, textDescription: 'Cloudy' };
assert.strictEqual(e.encodeCurrent(seen, 'us', period, sun).BannerIndex, day('ovc'));
var blank = { icon: null, textDescription: '' };
var fallback = e.encodeCurrent(blank, 'us', period, sun);
assert.strictEqual(fallback.BannerIndex, day('minus_ra'));
assert.strictEqual(fallback.CurPrecip, 40);
assert.strictEqual(fallback.CurDewpoint, e.MISSING);
assert.strictEqual(e.encodeCurrent(blank, 'us', null, sun).BannerIndex, -1);
assert.strictEqual(
	e.encodeCurrent(blank, 'us', { probabilityOfPrecipitation: { value: null } }, sun).CurPrecip,
	e.MISSING);
// Condition: the observation's words, else the forecast's, in capitals.
assert.strictEqual(e.encodeCurrent(seen, 'us', period, sun).CurCondition, 'CLOUDY');
assert.strictEqual(fallback.CurCondition, 'LIGHT RAIN');
assert.strictEqual(e.encodeCurrent(blank, 'us', null, sun).CurCondition, '');
var wordy = { textDescription: new Array(20).join('rain ') };
assert.strictEqual(e.encodeCurrent(wordy, 'us', null, sun).CurCondition.length, 39);
console.log('ok');

// A failed hourly forecast must not fail the refresh.
var assert = require('assert');
var http = require('../src/pkjs/lib/http');
var nws = require('../src/pkjs/lib/nws');

var store = {};
global.localStorage = {
	getItem: function (k) { return store[k] || null; },
	setItem: function (k, v) { store[k] = v; },
	removeItem: function (k) { delete store[k]; }
};

var obs = { timestamp: new Date().toISOString(), temperature: { value: 1 } };
var responses = {
	'/points/1,2': { properties: {
		observationStations: 'stations', forecastHourly: 'hourly',
		astronomicalData: { sunrise: 'up', sunset: 'down' }
	} },
	'stations?limit=3': { features: [{ properties: { stationIdentifier: 'KAAA' } }] },
	'/stations/KAAA/observations/latest': { properties: obs }
};
http.getJSON = function (url, cb) {
	var body = responses[url.replace('https://api.weather.gov', '')];
	if (body) cb(null, body); else cb({ kind: 'network' });
};

var calls = 0;
nws.getConditions({ lat: 1, lon: 2 }, function (err, wx) {
	calls++;
	assert.ifError(err);
	assert.strictEqual(wx.obs, obs);
	assert.strictEqual(wx.period, null);
	assert.deepStrictEqual(wx.sun, { sunrise: 'up', sunset: 'down' });
});
assert.strictEqual(calls, 1);
assert.deepStrictEqual(Object.keys(store), ['pts2:1,2']);
console.log('ok');

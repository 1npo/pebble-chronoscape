var assert = require('assert');
var settings = require('../src/pkjs/lib/settings');

var stored = null;
global.localStorage = { getItem: function () { return stored; } };

function weekStart(value) {
	stored = JSON.stringify({ WeekStart: value });
	return settings.load().weekStart;
}

assert.strictEqual(settings.load().weekStart, 1);
assert.strictEqual(weekStart('0'), 0);
assert.strictEqual(weekStart('6'), 6);
assert.strictEqual(weekStart(3), 3);
assert.strictEqual(weekStart('7'), 1);
assert.strictEqual(weekStart(''), 1);
console.log('ok');

var DEFAULTS = { city: '', state: '', units: 'us', weekStart: 1 };

function load() {
	var raw = {};
	try {
		raw = JSON.parse(localStorage.getItem('clay-settings')) || {};
	} catch (e) {}
	var weekStart = parseInt(raw.WeekStart, 10);
	return {
		city: String(raw.City || DEFAULTS.city).trim(),
		state: String(raw.State || DEFAULTS.state),
		units: raw.Units === 'si' ? 'si' : DEFAULTS.units,
		weekStart: weekStart >= 0 && weekStart <= 6 ? weekStart : DEFAULTS.weekStart
	};
}

module.exports = { load: load };

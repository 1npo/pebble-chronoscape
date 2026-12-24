var FIPS = require('./fips');

var states = Object.keys(FIPS).sort();

// Values are tm_wday numbers, as the watch uses them.
var days = ['Sunday', 'Monday', 'Tuesday', 'Wednesday', 'Thursday', 'Friday',
	'Saturday'].map(function (d, i) { return { label: d, value: String(i) }; });

module.exports = [
	{ type: 'heading', defaultValue: 'Weather' },
	{
		type: 'section',
		items: [
			{ type: 'input', messageKey: 'City', label: 'City',
			  attributes: { placeholder: 'Denver' } },
			{ type: 'select', messageKey: 'State', label: 'State',
			  defaultValue: 'CO',
			  options: states.map(function (s) { return { label: s, value: s }; }) },
			{ type: 'radiogroup', messageKey: 'Units', label: 'Units',
			  defaultValue: 'us',
			  options: [
				{ label: 'Imperial (°F, mph)', value: 'us' },
				{ label: 'Metric (°C, km/h)', value: 'si' }
			  ] }
		]
	},
	{ type: 'heading', defaultValue: 'Date' },
	{
		type: 'section',
		items: [
			{ type: 'select', messageKey: 'WeekStart', label: 'Week starts on',
			  defaultValue: '1', options: days }
		]
	},
	{ type: 'submit', defaultValue: 'Save' }
];

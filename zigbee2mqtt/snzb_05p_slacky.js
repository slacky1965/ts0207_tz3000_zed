const {identify, battery, iasZoneAlarm, forcePowerSource} = require('zigbee-herdsman-converters/lib/modernExtend');

const definition = {
    zigbeeModel: ['SNZB-05P-z-SlD'],
    model: 'SNZB-05P-z-SlD',
    vendor: 'Slacky-DIY',
    description: 'Zigbee water leak sensor with direct OnOff binding',
    extend: [
        identify(),
        battery(),
        iasZoneAlarm({zoneType: 'water_leak', zoneAttributes: ['alarm_1', 'battery_low']}),
        forcePowerSource({powerSource: 'Battery'}),
    ],
    meta: {},
};

module.exports = definition;

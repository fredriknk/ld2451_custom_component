import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor
from esphome.const import (
    DEVICE_CLASS_DISTANCE,
    DEVICE_CLASS_SPEED,
    ICON_COUNTER,
    ICON_SIGNAL,
    STATE_CLASS_MEASUREMENT,
    UNIT_DEGREE,
    UNIT_KILOMETER_PER_HOUR,
    UNIT_METER,
)

from . import LD2451Component
from .const import (
    CONF_ANGLE,
    CONF_APPROACHING,
    CONF_DISTANCE,
    CONF_LD2451_ID,
    CONF_SNR,
    CONF_SPEED,
    CONF_TARGET_1,
    CONF_TARGET_2,
    CONF_TARGET_3,
    CONF_TARGET_4,
    CONF_TARGET_5,
    CONF_TARGET_COUNT,
)

TARGETS = {
    CONF_TARGET_1: 0,
    CONF_TARGET_2: 1,
    CONF_TARGET_3: 2,
    CONF_TARGET_4: 3,
    CONF_TARGET_5: 4,
}

TARGET_SCHEMA = cv.Schema(
    {
        cv.Optional(CONF_ANGLE): sensor.sensor_schema(
            unit_of_measurement=UNIT_DEGREE,
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_DISTANCE): sensor.sensor_schema(
            unit_of_measurement=UNIT_METER,
            accuracy_decimals=0,
            device_class=DEVICE_CLASS_DISTANCE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_SPEED): sensor.sensor_schema(
            unit_of_measurement=UNIT_KILOMETER_PER_HOUR,
            accuracy_decimals=0,
            device_class=DEVICE_CLASS_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_SNR): sensor.sensor_schema(
            icon=ICON_SIGNAL,
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
    }
)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_LD2451_ID): cv.use_id(LD2451Component),
        cv.Optional(CONF_TARGET_COUNT): sensor.sensor_schema(
            icon=ICON_COUNTER,
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_APPROACHING): sensor.sensor_schema(
            icon=ICON_COUNTER,
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_TARGET_1): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_2): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_3): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_4): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_5): TARGET_SCHEMA,
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_LD2451_ID])

    if CONF_TARGET_COUNT in config:
        sens = await sensor.new_sensor(config[CONF_TARGET_COUNT])
        cg.add(parent.set_target_count_sensor(sens))

    if CONF_APPROACHING in config:
        sens = await sensor.new_sensor(config[CONF_APPROACHING])
        cg.add(parent.set_approaching_sensor(sens))

    for target_conf, target_index in TARGETS.items():
        if target_conf not in config:
            continue
        target = config[target_conf]
        if CONF_ANGLE in target:
            sens = await sensor.new_sensor(target[CONF_ANGLE])
            cg.add(parent.set_target_angle_sensor(target_index, sens))
        if CONF_DISTANCE in target:
            sens = await sensor.new_sensor(target[CONF_DISTANCE])
            cg.add(parent.set_target_distance_sensor(target_index, sens))
        if CONF_SPEED in target:
            sens = await sensor.new_sensor(target[CONF_SPEED])
            cg.add(parent.set_target_speed_sensor(target_index, sens))
        if CONF_SNR in target:
            sens = await sensor.new_sensor(target[CONF_SNR])
            cg.add(parent.set_target_snr_sensor(target_index, sens))

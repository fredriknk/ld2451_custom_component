import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor

from . import LD2451Component
from .const import (
    CONF_DIRECTION,
    CONF_LD2451_ID,
    CONF_TARGET_1,
    CONF_TARGET_2,
    CONF_TARGET_3,
    CONF_TARGET_4,
    CONF_TARGET_5,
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
        cv.Optional(CONF_DIRECTION): text_sensor.text_sensor_schema(),
    }
)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_LD2451_ID): cv.use_id(LD2451Component),
        cv.Optional(CONF_TARGET_1): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_2): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_3): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_4): TARGET_SCHEMA,
        cv.Optional(CONF_TARGET_5): TARGET_SCHEMA,
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_LD2451_ID])

    for target_conf, target_index in TARGETS.items():
        if target_conf not in config:
            continue
        target = config[target_conf]
        if CONF_DIRECTION in target:
            sens = await text_sensor.new_text_sensor(target[CONF_DIRECTION])
            cg.add(parent.set_target_direction_text_sensor(target_index, sens))

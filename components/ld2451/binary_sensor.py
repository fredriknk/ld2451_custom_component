import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor
from esphome.const import DEVICE_CLASS_OCCUPANCY

from . import LD2451Component
from .const import CONF_APPROACHING_TARGET, CONF_HAS_TARGET, CONF_LD2451_ID

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_LD2451_ID): cv.use_id(LD2451Component),
        cv.Optional(CONF_HAS_TARGET): binary_sensor.binary_sensor_schema(device_class=DEVICE_CLASS_OCCUPANCY),
        cv.Optional(CONF_APPROACHING_TARGET): binary_sensor.binary_sensor_schema(device_class=DEVICE_CLASS_OCCUPANCY),
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_LD2451_ID])

    if CONF_HAS_TARGET in config:
        sens = await binary_sensor.new_binary_sensor(config[CONF_HAS_TARGET])
        cg.add(parent.set_has_target_binary_sensor(sens))

    if CONF_APPROACHING_TARGET in config:
        sens = await binary_sensor.new_binary_sensor(config[CONF_APPROACHING_TARGET])
        cg.add(parent.set_approaching_target_binary_sensor(sens))

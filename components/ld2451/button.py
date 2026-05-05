import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import button

from . import LD2451Component, ld2451_ns
from .const import CONF_FACTORY_RESET, CONF_LD2451_ID, CONF_RESTART

LD2451RestartButton = ld2451_ns.class_("LD2451RestartButton", button.Button)
LD2451FactoryResetButton = ld2451_ns.class_("LD2451FactoryResetButton", button.Button)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_LD2451_ID): cv.use_id(LD2451Component),
        cv.Optional(CONF_RESTART): button.button_schema(
            LD2451RestartButton,
        ),
        cv.Optional(CONF_FACTORY_RESET): button.button_schema(
            LD2451FactoryResetButton,
        ),
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_LD2451_ID])

    if CONF_RESTART in config:
        conf = config[CONF_RESTART]
        btn = await button.new_button(conf)
        await cg.register_parented(btn, parent)

    if CONF_FACTORY_RESET in config:
        conf = config[CONF_FACTORY_RESET]
        btn = await button.new_button(conf)
        await cg.register_parented(btn, parent)

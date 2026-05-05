#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/button/button.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/uart/uart.h"
#include "esphome/core/component.h"

namespace esphome {
namespace ld2451 {

enum class LD2451Command : uint16_t {
  ENABLE_CONFIG = 0x00FF,
  END_CONFIG = 0x00FE,
  FACTORY_RESET = 0x00A2,
  RESTART = 0x00A3,
};

class LD2451Component : public Component, public uart::UARTDevice {
 public:
  void loop() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_throttle(uint32_t throttle) { this->throttle_ = throttle; }

  void set_has_target_binary_sensor(binary_sensor::BinarySensor *sensor) { this->has_target_binary_sensor_ = sensor; }
  void set_approaching_target_binary_sensor(binary_sensor::BinarySensor *sensor) {
    this->approaching_target_binary_sensor_ = sensor;
  }

  void set_target_count_sensor(sensor::Sensor *sensor) { this->target_count_sensor_ = sensor; }
  void set_approaching_sensor(sensor::Sensor *sensor) { this->approaching_sensor_ = sensor; }
  void set_target_angle_sensor(uint8_t target, sensor::Sensor *sensor) { this->target_angle_sensors_[target] = sensor; }
  void set_target_distance_sensor(uint8_t target, sensor::Sensor *sensor) { this->target_distance_sensors_[target] = sensor; }
  void set_target_speed_sensor(uint8_t target, sensor::Sensor *sensor) { this->target_speed_sensors_[target] = sensor; }
  void set_target_snr_sensor(uint8_t target, sensor::Sensor *sensor) { this->target_snr_sensors_[target] = sensor; }
  void set_target_direction_text_sensor(uint8_t target, text_sensor::TextSensor *sensor) {
    this->target_direction_text_sensors_[target] = sensor;
  }

  void restart();
  void factory_reset();

 protected:
  struct Target {
    bool valid{false};
    int8_t angle{0};
    uint8_t distance{0};
    bool approaching{false};
    uint8_t speed{0};
    uint8_t snr{0};
  };

  void parse_byte_(uint8_t byte);
  void process_frame_(const std::vector<uint8_t> &payload);
  void publish_target_(uint8_t index, const Target &target);
  void clear_target_(uint8_t index);
  void send_command_(LD2451Command command, const std::vector<uint8_t> &value = {});
  void send_config_command_(LD2451Command command, const std::vector<uint8_t> &value = {});

  uint32_t throttle_{1000};
  uint32_t last_publish_{0};
  std::vector<uint8_t> rx_buffer_;

  binary_sensor::BinarySensor *has_target_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *approaching_target_binary_sensor_{nullptr};
  sensor::Sensor *target_count_sensor_{nullptr};
  sensor::Sensor *approaching_sensor_{nullptr};
  std::array<sensor::Sensor *, 5> target_angle_sensors_{{nullptr, nullptr, nullptr, nullptr, nullptr}};
  std::array<sensor::Sensor *, 5> target_distance_sensors_{{nullptr, nullptr, nullptr, nullptr, nullptr}};
  std::array<sensor::Sensor *, 5> target_speed_sensors_{{nullptr, nullptr, nullptr, nullptr, nullptr}};
  std::array<sensor::Sensor *, 5> target_snr_sensors_{{nullptr, nullptr, nullptr, nullptr, nullptr}};
  std::array<text_sensor::TextSensor *, 5> target_direction_text_sensors_{{nullptr, nullptr, nullptr, nullptr, nullptr}};
};

class LD2451RestartButton : public button::Button, public Parented<LD2451Component> {
 protected:
  void press_action() override { this->parent_->restart(); }
};

class LD2451FactoryResetButton : public button::Button, public Parented<LD2451Component> {
 protected:
  void press_action() override { this->parent_->factory_reset(); }
};

}  // namespace ld2451
}  // namespace esphome

#include "ld2451.h"

#include <algorithm>
#include <cmath>

#include "esphome/core/helpers.h"
#include "esphome/core/log.h"

namespace esphome {
namespace ld2451 {

static const char *const TAG = "ld2451";
static const uint8_t DATA_HEADER[] = {0xF4, 0xF3, 0xF2, 0xF1};
static const uint8_t DATA_TAIL[] = {0xF8, 0xF7, 0xF6, 0xF5};
static const uint8_t COMMAND_HEADER[] = {0xFD, 0xFC, 0xFB, 0xFA};
static const uint8_t COMMAND_TAIL[] = {0x04, 0x03, 0x02, 0x01};

void LD2451Component::loop() {
  while (this->available()) {
    this->parse_byte_(this->read());
  }
}

void LD2451Component::dump_config() {
  ESP_LOGCONFIG(TAG, "HLK-LD2451:");
  ESP_LOGCONFIG(TAG, "  Throttle: %ums", this->throttle_);
  this->check_uart_settings(115200);
}

void LD2451Component::parse_byte_(uint8_t byte) {
  this->rx_buffer_.push_back(byte);

  while (!this->rx_buffer_.empty() && this->rx_buffer_[0] != DATA_HEADER[0])
    this->rx_buffer_.erase(this->rx_buffer_.begin());

  if (this->rx_buffer_.size() >= sizeof(DATA_HEADER)) {
    for (size_t i = 0; i < sizeof(DATA_HEADER); i++) {
      if (this->rx_buffer_[i] != DATA_HEADER[i]) {
        this->rx_buffer_.erase(this->rx_buffer_.begin());
        return;
      }
    }
  }

  if (this->rx_buffer_.size() < 6)
    return;

  const uint16_t payload_length = this->rx_buffer_[4] | (uint16_t(this->rx_buffer_[5]) << 8);
  const size_t frame_length = 4 + 2 + payload_length + 4;

  if (frame_length > 80) {
    ESP_LOGW(TAG, "Dropping oversized frame with %u payload bytes", payload_length);
    this->rx_buffer_.clear();
    return;
  }

  if (this->rx_buffer_.size() < frame_length)
    return;

  for (size_t i = 0; i < sizeof(DATA_TAIL); i++) {
    if (this->rx_buffer_[6 + payload_length + i] != DATA_TAIL[i]) {
      ESP_LOGW(TAG, "Invalid frame tail");
      this->rx_buffer_.erase(this->rx_buffer_.begin());
      return;
    }
  }

  std::vector<uint8_t> payload(this->rx_buffer_.begin() + 6, this->rx_buffer_.begin() + 6 + payload_length);
  this->rx_buffer_.erase(this->rx_buffer_.begin(), this->rx_buffer_.begin() + frame_length);
  this->process_frame_(payload);
}

void LD2451Component::process_frame_(const std::vector<uint8_t> &payload) {
  const uint32_t now = millis();
  if (this->throttle_ != 0 && now - this->last_publish_ < this->throttle_)
    return;
  this->last_publish_ = now;

  uint8_t reported_target_count = 0;
  uint8_t parsed_target_count = 0;
  bool approaching_alarm = false;
  std::array<Target, 5> targets;

  if (payload.size() >= 2) {
    reported_target_count = payload[0];
    parsed_target_count = std::min<uint8_t>(reported_target_count, 5);
    approaching_alarm = payload[1] == 0x01;
  }

  for (uint8_t i = 0; i < parsed_target_count; i++) {
    const size_t offset = 2 + i * 5;
    if (payload.size() < offset + 5)
      break;
    targets[i].valid = true;
    targets[i].angle = static_cast<int8_t>(payload[offset] - 0x80);
    targets[i].distance = payload[offset + 1];
    targets[i].approaching = payload[offset + 2] == 0x01;
    targets[i].speed = payload[offset + 3];
    targets[i].snr = payload[offset + 4];
  }

  if (this->target_count_sensor_ != nullptr)
    this->target_count_sensor_->publish_state(reported_target_count);
  if (this->approaching_sensor_ != nullptr)
    this->approaching_sensor_->publish_state(approaching_alarm ? 1 : 0);
  if (this->has_target_binary_sensor_ != nullptr)
    this->has_target_binary_sensor_->publish_state(reported_target_count > 0);
  if (this->approaching_target_binary_sensor_ != nullptr)
    this->approaching_target_binary_sensor_->publish_state(approaching_alarm);

  for (uint8_t i = 0; i < 5; i++) {
    if (targets[i].valid)
      this->publish_target_(i, targets[i]);
    else
      this->clear_target_(i);
  }
}

void LD2451Component::publish_target_(uint8_t index, const Target &target) {
  if (this->target_angle_sensors_[index] != nullptr)
    this->target_angle_sensors_[index]->publish_state(target.angle);
  if (this->target_distance_sensors_[index] != nullptr)
    this->target_distance_sensors_[index]->publish_state(target.distance);
  if (this->target_speed_sensors_[index] != nullptr)
    this->target_speed_sensors_[index]->publish_state(target.speed);
  if (this->target_snr_sensors_[index] != nullptr)
    this->target_snr_sensors_[index]->publish_state(target.snr);
  if (this->target_direction_text_sensors_[index] != nullptr)
    this->target_direction_text_sensors_[index]->publish_state(target.approaching ? "Approaching" : "Moving away");
}

void LD2451Component::clear_target_(uint8_t index) {
  if (this->target_angle_sensors_[index] != nullptr)
    this->target_angle_sensors_[index]->publish_state(NAN);
  if (this->target_distance_sensors_[index] != nullptr)
    this->target_distance_sensors_[index]->publish_state(NAN);
  if (this->target_speed_sensors_[index] != nullptr)
    this->target_speed_sensors_[index]->publish_state(NAN);
  if (this->target_snr_sensors_[index] != nullptr)
    this->target_snr_sensors_[index]->publish_state(NAN);
  if (this->target_direction_text_sensors_[index] != nullptr)
    this->target_direction_text_sensors_[index]->publish_state("NA");
}

void LD2451Component::send_command_(LD2451Command command, const std::vector<uint8_t> &value) {
  const uint16_t payload_length = 2 + value.size();

  this->write_array(COMMAND_HEADER, sizeof(COMMAND_HEADER));
  this->write_byte(payload_length & 0xFF);
  this->write_byte(payload_length >> 8);
  this->write_byte(static_cast<uint16_t>(command) & 0xFF);
  this->write_byte(static_cast<uint16_t>(command) >> 8);
  for (auto byte : value)
    this->write_byte(byte);
  this->write_array(COMMAND_TAIL, sizeof(COMMAND_TAIL));
}

void LD2451Component::send_config_command_(LD2451Command command, const std::vector<uint8_t> &value) {
  this->send_command_(LD2451Command::ENABLE_CONFIG, {0x01, 0x00});
  delay(50);
  this->send_command_(command, value);
  delay(50);
  this->send_command_(LD2451Command::END_CONFIG);
}

void LD2451Component::restart() { this->send_config_command_(LD2451Command::RESTART); }

void LD2451Component::factory_reset() { this->send_config_command_(LD2451Command::FACTORY_RESET); }

}  // namespace ld2451
}  // namespace esphome

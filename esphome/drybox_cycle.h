#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

class DryboxCycle {
 public:
  explicit DryboxCycle(bool heater_enabled = false) : heater_enabled_(heater_enabled) {}

  void configure_heater(bool enabled) { heater_enabled_ = enabled; }

  void restore_settings(int target, int duration_minutes) {
    target_ = std::clamp(target, MIN_TARGET_C, MAX_TARGET_C);
    duration_minutes_ = std::clamp(duration_minutes, MIN_DURATION_MINUTES, MAX_DURATION_MINUTES);
  }

  void sample_temperature(float temperature, uint32_t now) {
    temperature_ = temperature;
    temperature_at_ = now;
    have_temperature_ = true;
  }

  void sample_circulation(float rpm, uint32_t now) { circulation_ = {rpm, now, true}; }

  void sample_exhaust(float rpm, uint32_t now) {
    // Ignore the first partial pulse-counter interval after power is switched on.
    if (exhaust_on_ && now - exhaust_started_at_ >= TACH_INTERVAL_MS)
      exhaust_tach_ = {rpm, now, true};
  }

  void turn(int direction) {
    if (running_ || cooling_ || fault_ != Fault::None)
      return;

    if (!editing_) {
      menu_ = static_cast<Menu>((static_cast<int>(menu_) + direction + 3) % 3);
    } else if (menu_ == Menu::Temperature) {
      target_ = std::clamp(target_ + direction, MIN_TARGET_C, MAX_TARGET_C);
    } else {
      duration_minutes_ = std::clamp(duration_minutes_ + direction * 15, MIN_DURATION_MINUTES, MAX_DURATION_MINUTES);
    }
  }

  void press(uint32_t now) {
    if (update_in_progress_)
      return;
    if (fault_ != Fault::None) {
      if (temperature_ok(now) && temperature_ <= RESET_BELOW_C && circulation_.ok(now))
        fault_ = Fault::None;
      return;
    }
    if (running_) {
      finish(now);
      return;
    }
    if (cooling_)
      return;

    if (menu_ != Menu::Start) {
      editing_ = !editing_;
      return;
    }

    const Fault fault = check_inputs(now);
    if (fault != Fault::None) {
      trip(fault, now);
      return;
    }
    running_ = true;
    cycle_started_at_ = now;
    exhaust_verified_ = false;
    set_exhaust(true, now);
  }

  void stop_for_update(uint32_t now) {
    update_in_progress_ = true;
    if (running_)
      finish(now);
  }

  void update_failed() { update_in_progress_ = false; }

  void update(uint32_t now) {
    if (cooling_ && now - cooling_started_at_ >= COOLING_MS)
      cooling_ = false;
    const uint32_t elapsed = now - cycle_started_at_;
    set_exhaust(cooling_ || (running_ && (!exhaust_verified_ || elapsed % PURGE_INTERVAL_MS < PURGE_MS)), now);
    const bool exhaust_spinning_up = exhaust_on_ && now - exhaust_started_at_ < EXHAUST_SPINUP_MS;

    if (temperature_ok(now) && temperature_ >= HIGH_LIMIT_C) {
      trip(Fault::Overtemperature, now);
      return;
    }
    if (exhaust_on_ && !exhaust_spinning_up) {
      if (!exhaust_tach_.ok(now)) {
        trip(Fault::ExhaustFan, now);
        return;
      }
      exhaust_verified_ = true;
    }
    if (!running_)
      return;

    const Fault fault = check_inputs(now);
    if (fault != Fault::None) {
      trip(fault, now);
      return;
    }
    if (now - cycle_started_at_ >= cycle_duration_ms()) {
      finish(now);
      return;
    }

    if (heater_enabled_ && exhaust_verified_) {
      const bool heat_demand = temperature_ < (heat_demand_ ? target_ : target_ - 1.0f);
      heating_ = heat_demand && !exhaust_spinning_up;
      // Keep the no-rise timer running through brief pauses for exhaust spin-up.
      check_heat_progress(heat_demand, now);
    }
  }

  bool heating() const { return heating_; }

  bool exhaust() const { return exhaust_on_; }

  uint32_t seconds_remaining(uint32_t now) const {
    const uint32_t elapsed = now - cycle_started_at_;
    return running_ && elapsed < cycle_duration_ms() ? (cycle_duration_ms() - elapsed + 999) / 1000 : 0;
  }

  int target() const { return target_; }
  int duration_minutes() const { return duration_minutes_; }
  bool running() const { return running_; }
  bool cooling() const { return cooling_; }
  bool editing() const { return editing_; }
  bool heater_enabled() const { return heater_enabled_; }

  enum class Menu { Temperature, Duration, Start };
  Menu menu() const { return menu_; }

  const char *state() const {
    if (fault_ != Fault::None)
      return "Fault";
    if (running_)
      return heater_enabled_ ? "Drying" : "Bench cycle";
    if (cooling_)
      return "Cooling";
    return heater_enabled_ ? "Idle" : "Bench idle";
  }

  const char *fault_message() const {
    switch (fault_) {
      case Fault::None:
        return "None";
      case Fault::Temperature:
        return "Sensor fault";
      case Fault::CirculationFan:
        return "Circulation RPM";
      case Fault::ExhaustFan:
        return "Exhaust fan RPM";
      case Fault::Overtemperature:
        return "Overtemperature";
      case Fault::NoHeating:
        return "No temp rise";
    }
    return "Unknown";
  }

  bool faulted() const { return fault_ != Fault::None; }

 private:
  enum class Fault { None, Temperature, CirculationFan, ExhaustFan, Overtemperature, NoHeating };

  static constexpr int MIN_TARGET_C = 35;
  static constexpr int MAX_TARGET_C = 55;
  static constexpr int MIN_DURATION_MINUTES = 15;
  static constexpr int MAX_DURATION_MINUTES = 12 * 60;
  static constexpr uint32_t SAMPLE_TIMEOUT_MS = 5000;
  static constexpr uint32_t HEAT_PROGRESS_MS = 10 * 60 * 1000;
  static constexpr uint32_t TACH_INTERVAL_MS = 1000;
  static constexpr uint32_t EXHAUST_SPINUP_MS = 5000;
  static constexpr uint32_t PURGE_INTERVAL_MS = 5 * 60 * 1000;
  static constexpr uint32_t PURGE_MS = 20 * 1000;
  static constexpr uint32_t COOLING_MS = 30 * 1000;
  static constexpr float HIGH_LIMIT_C = 60.0f;
  static constexpr float RESET_BELOW_C = 55.0f;
  static constexpr float FAN_MIN_RPM = 500.0f;

  struct FanTach {
    float rpm = 0;
    uint32_t sampled_at = 0;
    bool seen = false;

    bool ok(uint32_t now) const {
      return seen && now - sampled_at < SAMPLE_TIMEOUT_MS &&
             std::isfinite(rpm) && rpm >= FAN_MIN_RPM && rpm <= 5000.0f;
    }
  };

  uint32_t cycle_duration_ms() const { return static_cast<uint32_t>(duration_minutes_) * 60000; }

  bool temperature_ok(uint32_t now) const {
    return have_temperature_ && now - temperature_at_ < SAMPLE_TIMEOUT_MS &&
           std::isfinite(temperature_) && temperature_ >= -20.0f;
  }

  Fault check_inputs(uint32_t now) const {
    if (!temperature_ok(now))
      return Fault::Temperature;
    if (temperature_ >= HIGH_LIMIT_C)
      return Fault::Overtemperature;
    return circulation_.ok(now) ? Fault::None : Fault::CirculationFan;
  }

  void set_exhaust(bool on, uint32_t now) {
    if (on == exhaust_on_)
      return;
    exhaust_on_ = on;
    if (on) {
      exhaust_started_at_ = now;
      exhaust_tach_ = {};
    }
  }

  void finish(uint32_t now) {
    running_ = false;
    heating_ = false;
    heat_demand_ = false;
    cooling_ = true;
    cooling_started_at_ = now;
    set_exhaust(true, now);
  }

  void trip(Fault fault, uint32_t now) {
    if (fault_ != Fault::None)
      return;
    if (running_ || fault == Fault::Overtemperature)
      finish(now);
    fault_ = fault;
  }

  void check_heat_progress(bool heat_demand, uint32_t now) {
    const bool demand_started = heat_demand && !heat_demand_;
    heat_demand_ = heat_demand;
    if (!heat_demand)
      return;
    if (demand_started || temperature_ >= progress_temperature_ + 0.5f) {
      progress_temperature_ = temperature_;
      progress_at_ = now;
    } else if (now - progress_at_ >= HEAT_PROGRESS_MS) {
      trip(Fault::NoHeating, now);
    }
  }

  bool heater_enabled_;
  Menu menu_ = Menu::Temperature;
  Fault fault_ = Fault::None;
  int target_ = 45;
  int duration_minutes_ = 360;
  bool editing_ = false;
  bool running_ = false;
  bool heating_ = false;
  bool cooling_ = false;
  bool exhaust_on_ = false;
  bool exhaust_verified_ = false;
  bool have_temperature_ = false;
  bool heat_demand_ = false;
  bool update_in_progress_ = false;
  float temperature_ = 0;
  FanTach circulation_;
  FanTach exhaust_tach_;
  float progress_temperature_ = 0;
  uint32_t temperature_at_ = 0;
  uint32_t exhaust_started_at_ = 0;
  uint32_t progress_at_ = 0;
  uint32_t cycle_started_at_ = 0;
  uint32_t cooling_started_at_ = 0;
};

inline DryboxCycle drybox;

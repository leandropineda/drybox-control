#include <cassert>
#include <cstring>
#include <limits>
#include "drybox_cycle.h"

static void prepare(DryboxCycle &cycle, uint32_t now, float temperature = 40, float rpm = 1200,
                    float exhaust_rpm = 1400) {
  cycle.sample_temperature(temperature, now);
  cycle.sample_circulation(rpm, now);
  cycle.sample_exhaust(exhaust_rpm, now);
  cycle.update(now);
}

static void select_start(DryboxCycle &cycle) { cycle.turn(-1); }

static void sample_through(DryboxCycle &cycle, uint32_t start, uint32_t end, float temperature) {
  for (uint32_t seconds = start; seconds <= end; seconds += 2)
    prepare(cycle, seconds * 1000, temperature);
}

int main() {
  {
    DryboxCycle cycle;
    cycle.restore_settings(200, -1);
    assert(cycle.target() == 55 && cycle.duration_minutes() == 15);
    cycle.restore_settings(42, 120);
    assert(cycle.target() == 42 && cycle.duration_minutes() == 120);
  }
  {
    DryboxCycle bench;
    prepare(bench, 0);
    select_start(bench);
    bench.press(0);
    sample_through(bench, 0, 720, 40);
    assert(bench.running() && !bench.heating() && !bench.faulted());
    assert(std::strcmp(bench.state(), "Bench cycle") == 0);
    bench.press(720000);
    assert(!bench.running() && bench.cooling() && bench.exhaust());
    prepare(bench, 750000);
    assert(!bench.cooling() && !bench.exhaust());
  }
  {
    DryboxCycle cycle(true);
    select_start(cycle);
    cycle.press(0);
    assert(cycle.faulted() && !cycle.heating());
    prepare(cycle, 1);
    cycle.press(1);
    assert(!cycle.faulted() && !cycle.running());
    cycle.press(1);
    prepare(cycle, 5000);
    assert(cycle.exhaust() && !cycle.heating());
    prepare(cycle, 5001);
    assert(cycle.heating());
    prepare(cycle, 5002, 45.0);
    assert(!cycle.heating());
    prepare(cycle, 5003, 44.5);
    assert(!cycle.heating());
    prepare(cycle, 5004, 43.9);
    assert(cycle.heating());
    prepare(cycle, 5005, 43.9, 0);
    assert(cycle.faulted() && !cycle.heating() && !cycle.running());
    prepare(cycle, 5006);
    cycle.press(5006);
    assert(!cycle.faulted() && !cycle.running() && !cycle.heating());
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    prepare(cycle, 5000);
    assert(cycle.heating());
    cycle.sample_circulation(1200, 10000);
    cycle.sample_exhaust(1400, 10000);
    cycle.update(10000);
    assert(cycle.faulted() && !cycle.heating());
    assert(std::strcmp(cycle.fault_message(), "Sensor fault") == 0);
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    prepare(cycle, 5000);
    cycle.sample_temperature(40, 10000);
    cycle.sample_exhaust(1400, 10000);
    cycle.update(10000);
    assert(cycle.faulted() && !cycle.heating());
    assert(std::strcmp(cycle.fault_message(), "Circulation RPM") == 0);
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    prepare(cycle, 1, std::numeric_limits<float>::quiet_NaN());
    assert(cycle.faulted() && !cycle.heating());
  }
  {
    DryboxCycle cycle(true);
    select_start(cycle);
    prepare(cycle, 0);
    cycle.press(0);
    prepare(cycle, 1, 62);
    assert(!cycle.heating() && cycle.faulted());
    prepare(cycle, 2, 56);
    cycle.press(2);
    assert(cycle.faulted());
    prepare(cycle, 3, 55);
    cycle.press(3);
    assert(!cycle.faulted() && !cycle.running());
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    sample_through(cycle, 0, 298, 40);
    prepare(cycle, 299999, 40, 1200, 0);
    assert(!cycle.exhaust() && cycle.heating());
    prepare(cycle, 300000, 40, 1200, 0);
    assert(cycle.exhaust() && !cycle.heating());
    sample_through(cycle, 302, 318, 40);
    prepare(cycle, 319999);
    assert(cycle.exhaust());
    prepare(cycle, 320000);
    assert(!cycle.exhaust());
    sample_through(cycle, 322, 606, 40);
    assert(cycle.faulted() && !cycle.heating());
    assert(std::strcmp(cycle.fault_message(), "No temp rise") == 0);
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    sample_through(cycle, 0, 298, 40);
    prepare(cycle, 300000, 47);
    assert(cycle.exhaust() && !cycle.heating());
    prepare(cycle, 302000, 60);
    assert(cycle.faulted() && !cycle.heating());
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    prepare(cycle, 500, 40, 1200, 1400);
    prepare(cycle, 5000, 40, 1200, 0);
    assert(cycle.faulted() && !cycle.heating() && !cycle.running());
    assert(std::strcmp(cycle.fault_message(), "Exhaust fan RPM") == 0);
    prepare(cycle, 35000, 40, 1200, 0);
    cycle.press(35000);
    assert(!cycle.faulted() && !cycle.running());
    cycle.press(35000);
    prepare(cycle, 40000, 40, 1200, 0);
    assert(cycle.faulted() && !cycle.heating());
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    // A delayed update that misses the initial purge cannot skip exhaust proof.
    cycle.sample_circulation(1200, 30000);
    cycle.sample_temperature(40, 30000);
    cycle.update(30000);
    assert(cycle.faulted() && !cycle.heating());
    assert(std::strcmp(cycle.fault_message(), "Exhaust fan RPM") == 0);
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    sample_through(cycle, 0, 298, 40);
    prepare(cycle, 300000, 44.5, 1200, 0);
    assert(cycle.exhaust() && !cycle.heating());
    prepare(cycle, 304999, 44.5);
    assert(cycle.exhaust() && !cycle.heating());
    prepare(cycle, 305000, 44.5);
    assert(cycle.exhaust() && cycle.heating());
    prepare(cycle, 306000, 40, 1200, 0);
    assert(cycle.faulted() && !cycle.heating() && !cycle.running());
    assert(cycle.exhaust() && cycle.cooling());
    assert(std::strcmp(cycle.fault_message(), "Exhaust fan RPM") == 0);
  }
  {
    DryboxCycle cycle;
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    sample_through(cycle, 0, 20, 40);
    cycle.press(21000);
    assert(cycle.cooling() && cycle.exhaust());
    prepare(cycle, 22000);
    cycle.update(27000);
    assert(cycle.faulted() && !cycle.heating());
    assert(std::strcmp(cycle.fault_message(), "Exhaust fan RPM") == 0);
  }
  {
    DryboxCycle cycle(true);
    cycle.turn(1);
    cycle.press(0);
    for (int step = 0; step < 30; ++step)
      cycle.turn(-1);
    assert(cycle.duration_minutes() == 15);
    cycle.press(0);
    cycle.turn(1);
    prepare(cycle, 0, 45);
    cycle.press(0);
    sample_through(cycle, 0, 898, 45);
    assert(cycle.seconds_remaining(899000) == 1 && cycle.running());
    prepare(cycle, 900000, 45);
    assert(cycle.seconds_remaining(900000) == 0 && cycle.cooling());
  }
  {
    DryboxCycle cycle(true);
    const uint32_t start = UINT32_MAX - 500;
    prepare(cycle, start);
    select_start(cycle);
    cycle.press(start);
    prepare(cycle, 700);
    assert(cycle.exhaust() && !cycle.heating());
    prepare(cycle, 4500);
    assert(cycle.heating() && !cycle.faulted());
    cycle.stop_for_update(4501);
    assert(!cycle.heating() && !cycle.running());
    prepare(cycle, 35000);
    cycle.press(35000);
    assert(!cycle.running());
    cycle.update_failed();
    cycle.press(35001);
    assert(cycle.running());
  }
}

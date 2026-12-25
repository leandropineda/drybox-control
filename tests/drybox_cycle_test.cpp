#include <cassert>
#include <cstring>
#include <limits>
#include "drybox_cycle.h"

static void prepare(DryboxCycle &cycle, uint32_t now, float temperature = 40, float rpm = 1200) {
  cycle.sample_temperature(temperature, now);
  cycle.sample_fan(rpm, now);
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
    assert(!bench.running() && bench.cooling() && bench.exhaust(720000));
    prepare(bench, 750000);
    assert(!bench.cooling() && !bench.exhaust(750000));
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
    prepare(cycle, 2);
    assert(cycle.heating());
    prepare(cycle, 3, 45.0);
    assert(!cycle.heating());
    prepare(cycle, 4, 44.5);
    assert(!cycle.heating());
    prepare(cycle, 5, 43.9);
    assert(cycle.heating());
    prepare(cycle, 6, 43.9, 0);
    assert(cycle.faulted() && !cycle.heating() && !cycle.running());
    prepare(cycle, 7);
    cycle.press(7);
    assert(!cycle.faulted() && !cycle.running() && !cycle.heating());
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    cycle.update(0);
    assert(cycle.heating());
    cycle.sample_fan(1200, 5000);
    cycle.update(5000);
    assert(cycle.faulted() && !cycle.heating());
    assert(std::strcmp(cycle.fault_message(), "Sensor fault") == 0);
  }
  {
    DryboxCycle cycle(true);
    prepare(cycle, 0);
    select_start(cycle);
    cycle.press(0);
    cycle.update(0);
    cycle.sample_temperature(40, 5000);
    cycle.update(5000);
    assert(cycle.faulted() && !cycle.heating());
    assert(std::strcmp(cycle.fault_message(), "Fan RPM fault") == 0);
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
    assert(!cycle.exhaust(299999));
    assert(cycle.exhaust(300000));
    assert(cycle.exhaust(319999));
    assert(!cycle.exhaust(320000));
    sample_through(cycle, 300, 600, 40);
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
    assert(cycle.exhaust(300000) && !cycle.heating());
    prepare(cycle, 302000, 60);
    assert(cycle.faulted() && !cycle.heating());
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
    cycle.update(700);
    assert(cycle.heating() && !cycle.faulted());
    cycle.stop_for_update(701);
    assert(!cycle.heating() && !cycle.running());
    prepare(cycle, 31000);
    cycle.press(31000);
    assert(!cycle.running());
    cycle.update_failed();
    cycle.press(31001);
    assert(cycle.running());
  }
}

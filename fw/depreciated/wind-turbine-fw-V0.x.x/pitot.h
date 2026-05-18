#pragma once

#include "globals.h"



float Mean(float values[]) {
  float sum = 0;
  for (int i = 0; i < NUM_AVERAGES; i++) {
    sum += values[i];
  }

  return sum / NUM_AVERAGES;
}



float ConvertToAirSpeed(float pa_diff) {
  return K * sqrt(2 * abs(pa_diff) / DENSITY_AIR);
}




float MovingAverage_one(float airspeed) {
  air_speeds_one[avg_count % NUM_AVERAGES] = airspeed;
  float r_avg = Mean(air_speeds_one);
  avg_count += 1;
  if (avg_count == 50) {
    avg_count = 0;
  }
  return r_avg;
}

/*
float MovingAverage_two(float airspeed) {
  air_speeds_two[avg_count % NUM_AVERAGES] = airspeed;
  float r_avg = Mean(air_speeds_two);
  avg_count += 1;
  if (avg_count == 50) {
    avg_count = 0;
  }
  return r_avg;
}
*/

void sample_airspeed_one() {  // bfs::Ms4525do &pitot
                              // if (pitot_A.Read()) {
  //  float airspeed = ConvertToAirSpeed(pitot_A.pres_pa() + PRESSURE_PA_OFFSET) + pitot_offset;
  //  current_air_speed_one = airspeed;
  //  avg_air_speed_one = MovingAverage_one(airspeed);
  //  }
}

/*
void sample_airspeed_two() {
  if (pitotTwo.Read()) {
    float airspeed = ConvertToAirSpeed(pitotTwo.pres_pa() + PRESSURE_PA_OFFSET);
    current_air_speed_two = airspeed;
    avg_air_speed_two = MovingAverage_two(airspeed);
  }
}
*/

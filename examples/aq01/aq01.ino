#include "Wire.h"
#include "cyf.h"  // Triggers Arduino IDE to locate cyfney-cpp and add src/ to include path, making "cyf/xxx.h" includes below resolvable
#include "cyf/log.h"
#include "nulllab_aq01.h"

namespace {
nulllab::Aq01 g_aq01(Wire, nulllab::Aq01::kDefaultI2cAddress);
}  // namespace

// Warm-up: after the first power-up (or after a power-off and power-on cycle),
// let the sensor settle for at least 5–10 minutes. Values may drift or stay
// unchanged during warm-up; collect readings only once they have stabilized.
// The same applies after a power-off and power-on cycle.
// 预热：首次上电（或断电后重新上电）请预热至少 5~10 分钟。
// 期间数值可能漂移或维持不变，待读数稳定后再采集。

void setup() {
  Serial.begin(115200);
  Wire.begin();
  CLOGI("AQ01 demo");
  CLOGI("start measuring...");
}

void loop() {
  const float tvoc_mg_m3 = g_aq01.tvoc_mg_m3();
  const float ch2o_mg_m3 = g_aq01.ch2o_mg_m3();
  const uint16_t co2_ppm = g_aq01.co2_ppm();

  // Use String(..., 3).c_str() instead of "%f" so the output also works on
  // AVR cores, whose printf(family) does not format floating-point values.
  CLOGI("TVOC: %s mg/m3, CH2O: %s mg/m3, CO2: %u ppm", String(tvoc_mg_m3, 3).c_str(), String(ch2o_mg_m3, 3).c_str(),
        static_cast<unsigned>(co2_ppm));

  delay(1000);
}

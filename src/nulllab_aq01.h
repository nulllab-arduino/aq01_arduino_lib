#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "Wire.h"
#include "cyf.h"
#include "cyf/i2c.h"

namespace nulllab {

class Aq01 {
 public:
  static constexpr uint8_t kDefaultI2cAddress = 0x42;

  /**
   * @~English
   * @brief Constructor
   * @param wire The TwoWire instance.
   * @param i2c_address The 7-bit I2C device address, defaults to kDefaultI2cAddress.
   */
  /**
   * @~Chinese
   * @brief 构造函数
   * @param wire TwoWire 实例。
   * @param i2c_address 7 位 I2C 设备地址，默认为 kDefaultI2cAddress。
   */
  constexpr Aq01(TwoWire& wire, uint8_t i2c_address = kDefaultI2cAddress) : wire_(wire), i2c_address_(i2c_address) {}

  /**
   * @~English
   * @brief Read the TVOC (total volatile organic compounds) concentration.
   * @return The TVOC concentration in mg/m³.
   *
   * The module reports TVOC as a 16-bit integer in milli-mg/m³ (one thousandth
   * of a mg/m³). This driver converts it to mg/m³ by multiplying by 0.001.
   */
  /**
   * @~Chinese
   * @brief 读取 TVOC（总挥发性有机物）浓度。
   * @return TVOC 浓度，单位 mg/m³。
   *
   * 模块以 16 位整数上报 TVOC，单位为千分之一 mg/m³；本驱动乘以 0.001 转换为 mg/m³。
   */
  inline float tvoc_mg_m3() const {
    const uint16_t raw = cyf::i2c::Read<uint16_t>(wire_, i2c_address_, kAddressTvocMilliMgM3);
    return static_cast<float>(raw) * kMilliMgM3ToMgM3;
  }

  /**
   * @~English
   * @brief Read the formaldehyde (CH₂O) concentration.
   * @return The CH₂O concentration in mg/m³.
   *
   * The module reports CH₂O as a 16-bit integer in milli-mg/m³ (one thousandth
   * of a mg/m³). This driver converts it to mg/m³ by multiplying by 0.001.
   */
  /**
   * @~Chinese
   * @brief 读取甲醛（CH₂O）浓度。
   * @return CH₂O 浓度，单位 mg/m³。
   *
   * 模块以 16 位整数上报 CH₂O，单位为千分之一 mg/m³；本驱动乘以 0.001 转换为 mg/m³。
   */
  inline float ch2o_mg_m3() const {
    const uint16_t raw = cyf::i2c::Read<uint16_t>(wire_, i2c_address_, kAddressCh2oMilliMgM3);
    return static_cast<float>(raw) * kMilliMgM3ToMgM3;
  }

  /**
   * @~English
   * @brief Read the CO₂ concentration.
   * @return The CO₂ concentration in ppm (parts per million).
   *
   * The module reports CO₂ directly as a 16-bit integer in ppm; no scaling is applied.
   */
  /**
   * @~Chinese
   * @brief 读取 CO₂ 浓度。
   * @return CO₂ 浓度，单位 ppm（百万分之一）。
   *
   * 模块直接以 16 位整数上报 CO₂，单位为 ppm，不做任何缩放。
   */
  inline uint16_t co2_ppm() const { return cyf::i2c::Read<uint16_t>(wire_, i2c_address_, kAddressCo2Ppm); }

 private:
  static constexpr uint8_t kAddressTvocMilliMgM3 = 0x10;
  static constexpr uint8_t kAddressCh2oMilliMgM3 = 0x12;
  static constexpr uint8_t kAddressCo2Ppm = 0x14;

  static constexpr float kMilliMgM3ToMgM3 = 0.001f;

  TwoWire& wire_;
  const uint8_t i2c_address_;
};

}  // namespace nulllab

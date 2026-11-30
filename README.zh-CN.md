# Nulllab AQ01 Arduino Lib

[English](README.md) | 简体中文

## 概述

**Nulllab AQ01 Arduino Lib**（`nulllab_aq01`）是用于 **AQ01** 空气质量传感器模块的 Arduino 库。主机侧通过 I2C 总线（默认地址 0x42）访问模块，模块在固定寄存器中以 16 位整数形式提供 TVOC、甲醛（CH₂O）与 CO₂ 读数；本库负责读取这些寄存器并转换为常用单位（`mg/m³` 与 `ppm`）。

主要能力：

- 读取 TVOC、CH₂O 与 CO₂ 三项测量值；
- 按模块的原始值比例换算：TVOC 与 CH₂O 上报单位为千分之一 mg/m³，库会转换为 mg/m³；CO₂ 直接以 ppm 上报；
- 可配置 I2C 地址；
- 纯头文件 C++ 实现，无动态内存分配，基于 cyf（cyfney-cpp）构建。

> **需要预热：** 首次上电后，请让传感器预热 **至少 5~10 分钟**。预热期间数值可能漂移，也可能维持不变，待读数稳定后再采集数据。断电后重新上电同样需要预热。

## 前置条件

### 硬件

- AQ01 空气质量传感器模块；
- 任意支持 I2C 的 Arduino 兼容开发板。

### 接线

AQ01 模块通过 I2C 与主机连接，典型接法如下（以 UNO 为例）：

| AQ01 模块 | 主控板（UNO 示例） |
| :-------- | :----------------- |
| VCC       | 5V                 |
| GND       | GND                |
| SDA       | A4                 |
| SCL       | A5                 |

> 其它板卡请参照各自的 I2C 引脚定义。模块默认 I2C 地址为 `0x42`，如地址被修改，可在构造 `Aq01` 对象时传入自定义地址。

## 安装

本库依赖 [cyfney-cpp](https://github.com/cyfney/cyfney-cpp-arduino)（cyf 基础库，版本不低于 5.3.0），请通过 Arduino 库管理器自行安装以下两个库：

1. 打开 Arduino IDE，依次进入 **工具 → 管理库**（Tools → Manage Libraries）；
2. 搜索 `cyfney-cpp`，安装 cyf 基础库；
3. 搜索 `nulllab_aq01`，安装本库；
4. 安装完成后，在工程中 `#include "nulllab_aq01.h"` 即可使用。

> 若使用 arduino-cli 或 PlatformIO，请分别安装 `cyfney-cpp` 与 `nulllab_aq01` 两个库后再编译。

## 示例

`examples/aq01/aq01.ino` 每秒读取并打印三项测量值，建议从这里入手。可在 Arduino IDE 中通过 **文件 → 示例 → nulllab_aq01 → aq01** 打开，或直接查看源码：[examples/aq01/aq01.ino](examples/aq01/aq01.ino)。

### 工作流程

- `setup()` 以 115200 bps 启动串口，并通过 `Wire.begin()` 初始化 I2C 总线；`Aq01` 对象使用全局 `Wire` 实例与默认地址 `0x42` 构造；
- `loop()` 依次调用 `tvoc_mg_m3()`、`ch2o_mg_m3()` 与 `co2_ppm()`，打印结果后延时一秒。

### 预期串口输出（115200 bps）

```text
00.00.00.000 I aq01.ino:20 setup] AQ01 demo
00.00.00.001 I aq01.ino:21 setup] start measuring...
00.00.00.004 I aq01.ino:23 loop] TVOC: 0.005 mg/m3, CH2O: 0.001 mg/m3, CO2: 364 ppm
00.00.01.011 I aq01.ino:23 loop] TVOC: 0.005 mg/m3, CH2O: 0.001 mg/m3, CO2: 364 ppm
...
00.09.43.470 I aq01.ino:23 loop] TVOC: 0.037 mg/m3, CH2O: 0.011 mg/m3, CO2: 390 ppm
00.09.44.474 I aq01.ino:23 loop] TVOC: 0.032 mg/m3, CH2O: 0.009 mg/m3, CO2: 386 ppm
```

> 上述数值仅为示例，实际读数取决于传感器与环境。日志格式（时间戳、级别、源码行号）来自 cyf 的日志模块。

## 配置与 API 说明

### I2C 地址

默认地址为 `0x42`。如模块地址被修改，可在构造时传入：

```cpp
nulllab::Aq01 aq01(Wire, 0x43);  // 自定义 I2C 地址
```

### 测量值与寄存器

| 测量值 | 寄存器 | 原始类型 / 单位       | 返回值              |
| ------ | ------ | -------------------- | ------------------- |
| TVOC   | `0x10` | `uint16_t`，0.001 mg/m³ | `float`，mg/m³   |
| CH₂O   | `0x12` | `uint16_t`，0.001 mg/m³ | `float`，mg/m³   |
| CO₂    | `0x14` | `uint16_t`，ppm      | `uint16_t`，ppm     |

TVOC 与 CH₂O 的原始值乘以 `0.001`，由千分之一 mg/m³ 转换为 mg/m³；CO₂ 原样返回。

### API

| API                                             | 说明                                     |
| ----------------------------------------------- | ---------------------------------------- |
| `Aq01(TwoWire& wire, uint8_t address = 0x42)`   | 构造函数，指定 I2C 实例与设备地址        |
| `tvoc_mg_m3()`                                  | 读取 TVOC 浓度，单位 mg/m³               |
| `ch2o_mg_m3()`                                  | 读取甲醛（CH₂O）浓度，单位 mg/m³         |
| `co2_ppm()`                                     | 读取 CO₂ 浓度，单位 ppm                  |

## 常见问题

**Q：刚上电时读数漂移、不准确？**

AQ01 传感器需要预热。首次上电后请等待 **至少 5~10 分钟**，预热期间数值可能漂移，也可能维持不变，待读数稳定后再采集数据。断电后重新上电同样需要预热。

**Q：读数异常或长时间不变？**

确认模块供电正常、SDA/SCL 接到主控板的 I2C 引脚（UNO 为 A4/A5），并确认构造时传入的地址与模块一致（默认 `0x42`）。

**Q：I2C 扫描不到 `0x42` 设备？**

检查 VCC/GND/SDA/SCL 接线与 5V 供电，确认主控板 I2C 引脚正确，必要时核对模块地址是否被修改过。

**Q：I2C 读取失败，程序停止运行？**

底层 cyf I2C 工具会把传输失败或读取长度不足视为致命错误并调用 `abort()`。若程序在读值时 halted，问题出在 I2C 连接而非单位换算。

**Q：串口看不到任何输出？**

示例使用 115200 bps 波特率，请确认串口监视器波特率一致。

## 项目结构

```text
nulllab_aq01/
├── src/nulllab_aq01.h      # 库源码（纯头文件）
├── examples/aq01/aq01.ino  # 基础读数示例
├── library.properties      # Arduino 库描述文件
├── LICENSE                 # 许可证
├── README.md               # 英文文档
└── README.zh-CN.md         # 中文文档
```

## 许可证

本项目基于 [MIT License](LICENSE) 开源。

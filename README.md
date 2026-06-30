# ArtinMicro Development Platform

基于 NuttX RTOS 的芯片无关开发平台，支持 MEGAHUNT MH22xx 系列芯片。

## 核心设计理念

**两套 API，满足不同用户群体：**

1. **NuttX 原生 API**：标准 POSIX 风格，适合 Linux/嵌入式开发者
2. **AM API**：轻量封装，适合 MCU 开发者习惯

## 架构总览

```
┌─────────────────────────────────────────────────────────────────┐
│                         应用层                                  │
├────────────────────────┬────────────────────────────────────────┤
│   NuttX 原生 API       │   AM API                             │
│   open/ioctl/read      │   am_gpio_write()                    │
│   (POSIX 标准风格)      │   (MCU 开发者习惯)                    │
├────────────────────────┴────────────────────────────────────────┤
│                   NuttX 内核驱动层                               │
│              /dev/gpio, /dev/spi, /dev/i2c                      │
├─────────────────────────────────────────────────────────────────┤
│  ArtinPlatform 框架 (apps/artinplatform/)                       │
│  am_core / am_shell / am_log / AM API / 工具库                   │
├─────────────────────────────────────────────────────────────────┤
│                   NuttX RTOS 内核                                │
├─────────────────────────────────────────────────────────────────┤
│  芯片 BSP (platforms/) + 板级支持 (board/)                       │
└─────────────────────────────────────────────────────────────────┘
```

## 项目结构

```
ArtinPlatform/
├── nuttx/                          # NuttX 源码 (submodule)
├── apps/                           # 应用和库
│   ├── artinplatform/              # ArtinPlatform 框架
│   │   ├── Kconfig                 # 顶层配置
│   │   ├── Makefile                # 顶层构建
│   │   ├── Make.defs               # 构建集成
│   │   ├── include/                # AM API 头文件
│   │   │   ├── am_gpio.h
│   │   │   ├── am_spi.h
│   │   │   ├── am_i2c.h
│   │   │   ├── am_uart.h
│   │   │   └── ...
│   │   ├── frameworks/             # 框架层
│   │   │   ├── am_core/            # 核心：初始化、设备管理
│   │   │   ├── am_shell/           # Shell：诊断命令
│   │   │   └── am_log/             # 日志系统
│   │   ├── drivers/                # AM API 实现
│   │   │   ├── am_gpio/
│   │   │   ├── am_spi/
│   │   │   ├── am_i2c/
│   │   │   ├── am_uart/
│   │   │   ├── am_adc/
│   │   │   ├── am_dac/
│   │   │   ├── am_pwm/
│   │   │   ├── am_timer/
│   │   │   ├── am_wdt/
│   │   │   ├── am_rtc/
│   │   │   ├── am_can/
│   │   │   ├── am_usb/
│   │   │   ├── am_qei/
│   │   │   ├── am_led/
│   │   │   ├── am_input/
│   │   │   ├── am_sensor/
│   │   │   ├── am_audio/
│   │   │   ├── am_dma/
│   │   │   ├── am_crypto/
│   │   │   └── am_mtd/
│   │   └── utils/                  # 工具库
│   │       ├── am_ringbuf/
│   │       └── am_crc/
│   └── examples/                   # 示例应用
├── platforms/                      # 芯片平台层
│   └── megahunt/mh22xx/
├── board/                          # 板级支持包
│   └── mh22d3mru-evb/
├── reference/                      # 参考代码 (submodule)
└── Docs/                           # 文档
```

## AM API 清单

| 类别 | API | 说明 |
|------|-----|------|
| **总线** | am_gpio, am_spi, am_i2c, am_uart | 基础通信接口 |
| **模拟** | am_adc, am_dac | 模数/数模转换 |
| **定时器** | am_pwm, am_timer, am_wdt, am_rtc | 定时/PWM/看门狗/RTC |
| **通信** | am_can, am_usb | CAN总线/USB |
| **输入** | am_qei, am_led, am_input | 编码器/LED/按键 |
| **传感器** | am_sensor | 通用传感器接口 |
| **音频** | am_audio | I2S/音频设备 |
| **系统** | am_dma, am_crypto, am_mtd | DMA/加密/Flash存储 |

## 配置方式

### 启用 ArtinPlatform 框架

```
make menuconfig
```

进入 `Application Configuration → ArtinPlatform Framework`，启用所需组件。

### 使用 AM API

```c
#include "am_gpio.h"

int main(int argc, char *argv[])
{
    am_gpio_write(AM_GPIO_PIN(0, 5), 1);  // PA5 = 1
    return 0;
}
```

## 快速开始

```bash
# 1. 初始化子模块
git submodule update --init --recursive

# 2. 配置项目
cd nuttx
./tools/configure.sh ../board/mh22d3mru-evb/configs/nsh

# 3. 启用 ArtinPlatform 框架
make menuconfig
# 进入 Application Configuration → ArtinPlatform Framework → 启用

# 4. 编译
make -j$(nproc)

# 5. 烧录
openocd -f interface/jlink.cfg -f target/stm32f1x.cfg \
  -c "program nuttx.bin 0x08000000 verify reset exit"
```

## 支持的芯片

| 厂商 | 芯片系列 | 状态 |
|------|----------|------|
| MEGAHUNT | MH22xx | 开发中 |

## 许可证

- NuttX: Apache License 2.0
- ArtinMicro SDK: MIT License (待定)

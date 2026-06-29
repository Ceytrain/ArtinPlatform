# ArtinMicro Development Platform

基于 NuttX RTOS 的芯片无关开发平台，支持 MEGAHUNT MH22xx 系列芯片。

## 项目结构

```
ArtinFramework/
├── nuttx/                    # NuttX 源码 (submodule)
├── components/               # 组件化模块
│   ├── platform/             # 芯片平台层
│   ├── drivers/              # 外设驱动组件
│   ├── frameworks/           # 框架层 (am_core, am_shell, am_log)
│   └── services/             # 协议栈 (Modbus, MQTT)
├── board/                    # 板级支持包
├── apps/                     # 应用示例
└── tools/                    # 工具链
```

## 快速开始

### 1. 初始化子模块

```bash
git submodule update --init --recursive
```

### 2. 配置项目

```bash
cd nuttx
tools/configure.sh ../board/mh22d3mru-evb/configs/nsh
```

### 3. 编译

```bash
make
```

### 4. 烧录

```bash
# 使用 J-Link
openocd -f interface/jlink.cfg -f target/stm32f1x.cfg -c "program build/nuttx.bin 0x08000000 verify reset exit"
```

## API 示例

### 低代码平台风格（一行配置）

```c
#include "am.h"

void main(void) {
    am_init();
    
    am_gpio_t led = am_gpio_output(AM_PIN_PA5);
    am_gpio_write(led, 1);
    
    am_spi_t spi = am_spi_master(AM_SPI1, 1000000, AM_PIN_PA5, AM_PIN_PA6, AM_PIN_PA7);
    am_spi_transfer(spi, tx, rx, 8, 8);
}
```

### SDK 风格（详细配置）

```c
#include "am.h"

void main(void) {
    am_init();
    
    am_gpio_config_t gpio_cfg = {
        .pin = AM_PIN_PA5,
        .mode = AM_GPIO_OUTPUT_PP,
    };
    am_gpio_t led;
    am_gpio_init(&led, &gpio_cfg);
    am_gpio_write(led, 1);
}
```

## 支持的芯片

| 厂商 | 芯片系列 | 状态 |
|------|----------|------|
| MEGAHUNT | MH22xx | 开发中 |

## 文档

- [NuttX 官方文档](https://nuttx.apache.org/docs/)
- [MEGAHUNT MH22xx Datasheet](Docs/MH22D3_Datasheet.pdf)

## 许可证

- NuttX: Apache License 2.0
- ArtinMicro SDK: MIT License (待定)

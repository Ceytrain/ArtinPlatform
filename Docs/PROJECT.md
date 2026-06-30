# ArtinPlatform 项目文档

## 一、项目概述

ArtinPlatform 是一个基于 NuttX RTOS 的芯片无关开发平台，支持 MEGAHUNT MH22xx 系列芯片。

### 1.1 核心目标

打造一个微型系统平台：
- **基底固件（镜像）**：包含 NuttX 内核 + 芯片驱动 + AM API + 预设应用 + 应用引导器
- **用户开发**：用户编译 ELF 应用，调用 AM API / NuttX API，由框架引导执行
- **保密**：MEGAHUNT SDK 源码编译进固件，不对外暴露

### 1.2 系统架构

```
┌─────────────────────────────────────────────────────────────────┐
│                    用户应用 (ELF)                                │
│              调用 AM API / NuttX API                            │
├─────────────────────────────────────────────────────────────────┤
│                    应用引导器 (am_loader)                        │
│              加载并执行用户 ELF                                   │
├─────────────────────────────────────────────────────────────────┤
│                    预设应用                                       │
│         am_log | am_display | am_test | ...                     │
├─────────────────────────────────────────────────────────────────┤
│                    AM API 驱动 (预编译)                          │
│         am_gpio | am_spi | am_i2c | ...                         │
├─────────────────────────────────────────────────────────────────┤
│                    NuttX 内核 + 芯片驱动                         │
│              (MEGAHUNT SDK 编译在一起，保密)                      │
└─────────────────────────────────────────────────────────────────┘
```

### 1.3 两套 API

| API | 风格 | 适用场景 |
|-----|------|----------|
| NuttX 原生 API | `open/ioctl/read/write` | Linux/嵌入式开发者 |
| AM API | `am_gpio_write()` | MCU 开发者习惯 |

---

## 二、项目结构

```
ArtinPlatform/
├── nuttx/                          # NuttX 源码 (submodule)
├── apps/                           # 应用和库
│   ├── artinplatform/              # AM API 框架
│   │   ├── include/                # AM API 头文件
│   │   ├── frameworks/             # 框架组件
│   │   │   ├── am_core/            # 核心框架
│   │   │   ├── am_shell/           # Shell 系统
│   │   │   └── am_log/             # LOG 系统
│   │   ├── drivers/                # AM API 实现
│   │   └── utils/                  # 工具库
│   └── examples/                   # 示例应用
├── platforms/megahunt/mh22xx/      # 芯片驱动（保密）
├── board/mh22d3mru-evb/            # 板级支持（保密）
├── reference/                      # 参考代码 (submodule)
└── Docs/                           # 文档
```

---

## 三、AM API 清单

### 3.1 总线接口
| API | 功能 | 状态 |
|-----|------|------|
| am_gpio | GPIO 读写 | ✅ 已实现 |
| am_spi | SPI 通信 | ✅ 已实现 |
| am_i2c | I2C 通信 | ✅ 已实现 |
| am_uart | UART 通信 | ✅ 已实现 |

### 3.2 模拟外设
| API | 功能 | 状态 |
|-----|------|------|
| am_adc | ADC 采样 | ⚠️ 框架已创建 |
| am_dac | DAC 输出 | ⚠️ 框架已创建 |

### 3.3 定时器/PWM
| API | 功能 | 状态 |
|-----|------|------|
| am_pwm | PWM 输出 | ⚠️ 框架已创建 |
| am_timer | 定时器 | ⚠️ 框架已创建 |
| am_wdt | 看门狗 | ⚠️ 框架已创建 |
| am_rtc | RTC 时钟 | ⚠️ 框架已创建 |

### 3.4 通信接口
| API | 功能 | 状态 |
|-----|------|------|
| am_can | CAN 总线 | ⚠️ 框架已创建 |
| am_usb | USB 通信 | ⚠️ 框架已创建 |

### 3.5 输入/输出
| API | 功能 | 状态 |
|-----|------|------|
| am_qei | 编码器 | ⚠️ 框架已创建 |
| am_led | LED 控制 | ⚠️ 框架已创建 |
| am_input | 按键输入 | ⚠️ 框架已创建 |

### 3.6 其他
| API | 功能 | 状态 |
|-----|------|------|
| am_sensor | 传感器 | ⚠️ 框架已创建 |
| am_audio | 音频 | ⚠️ 框架已创建 |
| am_dma | DMA | ⚠️ 框架已创建 |
| am_crypto | 加密 | ⚠️ 框架已创建 |
| am_mtd | Flash 存储 | ⚠️ 框架已创建 |

### 3.7 工具库
| API | 功能 | 状态 |
|-----|------|------|
| am_ringbuf | 环形缓冲区 | ✅ 已实现 |
| am_crc | CRC 计算 | ✅ 已实现 |

---

## 四、框架组件

### 4.1 am_core - 核心框架
- `am_init()` - 框架初始化
- `am_dev_open/close()` - 设备管理（引用计数）
- `am_pinmux_request/release()` - 引脚冲突检测

**状态**：✅ 已实现

### 4.2 am_shell - Shell 系统
- 命令注册/执行框架
- 内置命令：help、version、gpio

**状态**：✅ 已实现

### 4.3 am_log - LOG 系统
- 编译时/运行时日志过滤
- AM_LOGE/W/I/D 宏

**状态**：✅ 已实现

### 4.4 am_loader - 应用引导器
- 加载用户 ELF 文件
- 引导执行用户应用

**状态**：❌ 未实现

### 4.5 am_display - 屏驱助手
- 显示驱动管理
- 屏幕初始化

**状态**：❌ 未实现

### 4.6 am_test - 单元检测
- 外设功能测试
- 系统自检

**状态**：❌ 未实现

---

## 五、当前进度

### 5.1 已完成

| 模块 | 说明 |
|------|------|
| NuttX 移植 | MH22xx 芯片 BSP、MH22D3MRU 板级支持 |
| AM API 框架 | 20 个外设 API 框架已创建 |
| 核心框架 | am_core、am_shell、am_log 已实现 |
| 工具库 | am_ringbuf、am_crc 已实现 |
| GPIO/SPI 实现 | am_gpio、am_spi 已实现 NuttX 包装 |

### 5.2 进行中

| 模块 | 说明 |
|------|------|
| 编译验证 | 需要 WSL/MSYS2 环境 |
| 架构重组 | 按 NuttX 标准方式组织代码 |

### 5.3 待完成

| 模块 | 优先级 | 说明 |
|------|--------|------|
| am_loader | 高 | 应用引导器，核心功能 |
| am_display | 中 | 屏驱助手，预设应用 |
| am_test | 中 | 单元检测，预设应用 |
| 其他 AM API 实现 | 中 | ADC/DAC/PWM 等实现 |
| 发布包生成 | 低 | 打包工具和文档 |

---

## 六、TODO 列表

### 6.1 高优先级

- [ ] **编译验证**：配置 WSL/MSYS2 环境，验证 NuttX 编译
- [ ] **am_loader 实现**：应用引导器，支持 ELF 加载
- [ ] **板级初始化修复**：修复 `mh22xx_appinit.c` 递归调用 bug
- [ ] **GPIO 桩实现修复**：`am_cmd_gpio.c` 需要接入真实驱动

### 6.2 中优先级

- [ ] **am_display 实现**：屏驱助手预设应用
- [ ] **am_test 实现**：单元检测预设应用
- [ ] **其他 AM API 实现**：ADC/DAC/PWM/I2C/UART 等
- [ ] **Kconfig 裁剪配置**：预设应用编译时裁剪
- [ ] **运行时配置**：预设应用运行时配置

### 6.3 低优先级

- [ ] **发布包工具**：打包脚本、用户 Makefile 模板
- [ ] **文档完善**：AM API 参考手册、用户指南
- [ ] **示例应用**：用户示例代码

---

## 七、已知问题

### 7.1 代码问题

| 问题 | 文件 | 说明 |
|------|------|------|
| 递归调用 | `board/mh22d3mru-evb/src/mh22xx_appinit.c:31` | `board_app_initialize()` 调用自身，会导致栈溢出 |
| GPIO 桩实现 | `apps/artinplatform/frameworks/am_shell/am_cmd_gpio.c` | `gpio read` 始终返回 0，未接硬件 |
| am_timer 未实现 | `apps/artinplatform/drivers/am_timer/` | 只有 Kconfig 声明，无源文件 |
| am_debug 未实现 | `apps/artinplatform/utils/am_debug/` | 只有 Kconfig 声明，无源文件 |

### 7.2 构建问题

| 问题 | 说明 |
|------|------|
| WSL 不可用 | ext4.vhdx 可能损坏，需要修复 |
| 编译环境 | 需要 Unix 环境（WSL/MSYS2/Cygwin） |

---

## 八、设计决策

| 决策点 | 选择 | 说明 |
|--------|------|------|
| 应用引导器 | 两者结合 | 基础用 NuttX binfmt，扩展自定义加载器 |
| 动态链接 | 待讨论 | 稍后详细讨论 |
| 预设应用裁剪 | 两者都要 | 编译时 Kconfig + 运行时配置 |
| NuttX API 暴露 | 部分暴露 | 文件操作、线程、定时器等常用 API |
| Bootloader | 独立组件 | 不在 NuttX 内部，单独维护 |

---

## 九、待讨论事项

1. **动态链接**：用户应用是否需要调用固件内的函数？还是完全独立？
2. **NuttX API 范围**：具体哪些 API 需要暴露，哪些需要限制？
3. **应用格式**：用户应用是标准 ELF 还是需要特殊格式？
4. **发布包结构**：对外发布的内容和格式？

---

## 十、版本信息

- **当前版本**：0.1.0
- **NuttX 版本**：nuttx-8.2-26610-g9ec50ceb0d7
- **芯片支持**：MEGAHUNT MH22xx (ARM Cortex-M3)
- **开发板**：MH22D3MRU EVB

# Electronic Clock 电子时钟

一款基于 **STM32G030C6T8** 的四位数码管电子时钟，支持 WiFi（ESP8266）自动校时、RTC 掉电走时、蜂鸣器提示和多模式显示。原理图 / PCB 与固件源码均已开源（MIT 协议）。

An LED electronic clock based on **STM32G030C6T8**, featuring WiFi (ESP8266) SNTP auto time-sync, RTC backup timekeeping, buzzer feedback and multiple display modes. Schematic / PCB and firmware are open source (MIT License).

## 功能特性 / Features

- 4 位 7 段数码管显示（时分、日期、年份、秒四种显示模式）
- STM32 内部 RTC + 外部 32.768kHz 晶振（LSE），断电后由 VBAT 电池保持走时
- ESP8266 通过 AT 指令连接 WiFi，使用 SNTP（`pool.ntp.org`）自动校时，每 30 分钟自动重新同步
- 掉电后重新上电自动校准（WiFi 连接成功后自动对时）
- 按键操作：
  - `SET`：进入 / 退出设置模式
  - `SEL`：切换当前调节项（小时/分钟、月/日等）
  - `S1`（+）：数值加一 / 切换 12/24 小时制
  - `S2`（-）：数值减一 / 切换显示模式
- 设置时对应位闪烁提示，操作带蜂鸣器反馈
- 时间显示带秒点闪烁（每 0.5s 翻转）
- 非时间模式 60 秒无操作自动返回时间显示

## 硬件 / Hardware

| 项目 Item | 说明 Description |
| --- | --- |
| 主控 MCU | STM32G030C6T8（LQFP48，64KB Flash / 8KB RAM） |
| 时钟源 Clock | RTC + 外部 32.768kHz 晶振（LSE），VBAT 备用电池（1.5k 充电电阻） |
| 显示 Display | 4 位共阴数码管，位选扫描（2ms/位），带小数点与冒号控制 |
| 网络 Network | ESP8266（串口 AT 指令） |
| 提示 Sound | 有源蜂鸣器 |
| 按键 Keys | 4 个独立按键（SET / SEL / S1 / S2） |

### 原理图与 PCB / Schematic & PCB

原理图和 PCB 由 **Altium Designer** 绘制，使用最新版本 Altium Designer 打开：

- `Electronic Clock.SchDoc` — 原理图 Schematic
- `Electronic Clock.PcbDoc` — PCB 布局 Layout

> 直接使用仓库文件前请先核对元件封装与引脚定义（见 `Electronic_clock_firmware/Electronic_clock_sw.ioc` 与 `Core/Src/` 中的宏定义）。

## 固件 / Firmware

固件基于 STM32CubeMX + ST HAL 库开发，使用 Keil MDK 编译。

### 目录结构 / Directory Structure

```
Electronic_clock_firmware/
├── Core/                      # 用户代码
│   ├── Inc/                   # CubeMX 生成的头文件
│   └── Src/
│       ├── main.c             # 主循环与定时调度
│       ├── led_clock.c        # 时钟逻辑（显示、设置、按键处理）
│       ├── led_dis.c          # 数码管动态扫描驱动（1ms 定时中断）
│       ├── esp8266.c          # ESP8266 AT 指令状态机 + SNTP 校时
│       ├── input.c            # 按键消抖与滤波
│       ├── beep_handle.c      # 蜂鸣器控制
│       ├── uart_ringbuf.c     # 串口环形缓冲区
│       └── common.c / common.h# 通用工具（jiffies、BCD 转换、校验和）
├── Drivers/                   # STM32G0xx HAL 驱动
├── MDK-ARM/                   # Keil 工程（Electronic_clock_sw.uvprojx）
└── Electronic_clock_sw.ioc    # CubeMX 工程配置
```

### 编译 / Build

1. 使用 STM32CubeMX 打开 `Electronic_clock_sw.ioc`（可选，用于重新生成代码）
2. 使用 Keil MDK（ARM）打开 `MDK-ARM/Electronic_clock_sw.uvprojx`
3. 编译并下载到 STM32G030C6T8

### 配置 WiFi / WiFi Configuration

WiFi 名称、密码、NTP 服务器与时区在 `Core/Src/esp8266.c` 中配置：

```c
#define WIFI_SSID   "your_ssid"        // WiFi 名称
#define WIFI_PASS   "your_password"    // WiFi 密码
#define NTP_SERVER  "pool.ntp.org"     // NTP 服务器
#define TIMEZONE    8                  // 时区（东八区 UTC+8）
```

> ⚠️ **安全提示 / Security note**：仓库中默认带有开发时使用的 WiFi 凭据，公开仓库前请务必修改为自己的配置，避免泄露个人网络信息。

## 使用说明 / Usage

| 操作 Operation | 功能 Function |
| --- | --- |
| 短按 `S2` | 切换显示模式：时间 → 年份 → 日期 → 秒 → 时间 |
| 短按 `S1`（非设置态） | 切换 12/24 小时制 |
| 短按 `SET` | 进入设置模式（对应位闪烁） |
| 设置态按 `SEL` | 切换调节项（如 小时/分钟） |
| 设置态按 `S1` / `S2` | 数值加一 / 减一 |
| 设置态按 `SET` | 保存并退出设置，时间写入 RTC |

## 版本历史 / Changelog

- **v1.0** — 初始开源版本：基础时钟、WiFi NTP 校时、多模式显示与按键设置

## 贡献 / Contributing

欢迎提交 Issue 与 Pull Request。请保持代码风格一致（制表符缩进、大括号换行、函数注释中文说明）。

## 许可证 / License

[MIT](LICENSE) © 2026 <你的名字 / Your Name>

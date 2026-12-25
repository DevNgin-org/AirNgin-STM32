# AirNgin STM32 · 0.1.0

Portable C99 protocol library for authenticated MQTT callbacks. Includes a Cube HAL relay adapter and three STM32duino sketches. **Bring your own transport.** The library does not open sockets, manage passwords or implement TLS. For an Arduino LAN stack see [AirNginSTM32LAN](https://github.com/DevNgin-org/AirNginSTM32LAN).

## CubeIDE / CubeMX

1. Copy src/AirNgin.c to Core/Src and src/AirNgin.h to Core/Inc. For a dual switch also copy ports/cube/relay.c and relay.h into those folders. Configure PB1 and PB10 as initially low active-high outputs, adapting pins to your hardware.
2. Connect your MQTT client over TLS with certificate and hostname verification. Use AirNgin_topics with your 16-character project code and 14-character serial. Subscribe to down and accept commands only on this exact topic.
3. In a worker, pass the received byte length, excluding any terminator. Publish the returned bytes to up. A zero result means no report. GPIO readback represents the pin level only.

~~~c
#include "relay.h"
char down[64], up[48], report[96];
// In your application with a connected client and authenticated payload
if (AirNgin_topics(project, serial, down, sizeof down, up, sizeof up)
    && strcmp(incoming_topic, down) == 0) {
    size_t n = relay_receive(serial, payload, length, report, sizeof report);
    if (n) publish_bytes(up, report, n); // your MQTT wrapper
}
~~~

Include string.h for strcmp. The command envelope is strict ASCII, under 640 bytes. The data string decodes to at most 255 bytes. Operation names are 1–64 ASCII letters, digits, dot, underscore or hyphen. Values in reports are printable ASCII up to 128 bytes excluding quotes and backslashes. Reject unsupported commands. Allow stack space for local buffers in RTOS tasks and avoid callbacks in an ISR.

~~~json
{"deviceSerial":"TEST0000000000","data":"{\"key\":\"ch2\",\"value\":\"on\"}"}
~~~
~~~json
[{"key":"ch2","value":"on"}]
~~~

## Arduino / PlatformIO / CMake

Install the source ZIP as an Arduino library with STM32 core. Relay expects a call to handleMessage. Temperature assumes a 10-bit ADC on PA1, 3.3 V reference and LM35. Modbus listens for a nine-byte RTU response on USART1 PA10/PA9 with an automatic-direction transceiver, address 1, function 03, signed temperature and unsigned humidity in tenths. It checks CRC and does not poll. Examples print reports to Serial. For CMake use add_subdirectory and link target airngin.

~~~sh
pio run -e relay -e temperature -e modbus
cmake -S . -B build -DAIRNGIN_TEST=ON
cmake --build build
ctest --test-dir build --output-on-failure
~~~

Test scope covers host protocol tests, simulated GPIO, ARM compilation of the HAL adapter and STM32F401RC example builds. No hardware certification.

## راهنمای فارسی

برای پروژهٔ CubeIDE فایل‌های سی را در Core/Src و هدرها را در Core/Inc کپی کنید. نمونهٔ دو کانال در ports/cube قرار دارد. خروجی اول PB1 و دوم PB10 است. ابتدا با خروجی بدون بار تست کنید. اتصال امن به بروکر را برنامهٔ خودتان برقرار می‌کند. پس از بررسی موضوع پیام، تابع relay_receive فرمان را بررسی می‌کند و سطح خوانده‌شدهٔ پایه را برای ارسال برمی‌گرداند. صفر یعنی پاسخی برای انتشار ندارید.

برای آردوینو فایل زیپ را به کتابخانه‌ها اضافه کنید. نمونه‌های رله، دما و دریافت پاسخ مدباس داخل examples هستند. نمونه‌ها گزارش را روی سریال چاپ می‌کنند. برای اتصال شبکه باید تابع دریافت پیام و انتشار گزارش را به کلاینت خودتان وصل کنید. رمز و فایل خصوصی را در گیت قرار ندهید.

## [Try it yourself](examples/DualSwitch)

Register ch1 and ch2 with on/off values. Turn both on, then turn ch1 off. ch2 stays on. State lives in RAM and resets on reboot. Use unloaded PB1 and PB10. This codec example needs your authenticated transport to call handleMessage.

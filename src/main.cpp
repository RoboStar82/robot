
#include <Arduino.h>
#include <FreeRTOS.h>
#include <task.h>

#include "config.h"
#include "robot.h"
#include "delay.h"
#include "print.h"
#include "version.h"

#ifdef ROBOT_HAS_BLE
#include "ble.h"
#endif

#ifdef ROBOT_HAS_OTA
#include "ota.h"
#endif

#ifdef ROBOT_HAS_USB
#include "usb.h"
#endif

#ifdef ROBOT_HAS_LED
#include "led.h"
#endif

#ifdef ROBOT_HAS_IMU
#include "imu.h"
#endif

#ifdef ROBOT_HAS_LORA
#include "lora.h"
#endif

#ifdef ROBOT_HAS_DISPLAY
#include "display.h"
#endif

#ifdef ROBOT_HAS_SETTINGS
#include "settings.h"
#endif

#ifdef ROBOT_HAS_READER
#include "reader.h"
#endif

#ifdef ROBOT_HAS_WRITER
#include "writer.h"
#endif

#ifdef ROBOT_HAS_PYTHON
#include "python.h"
#endif

#ifdef ROBOT_HAS_SCRIPT
#include "script.h"
#endif

#ifdef ROBOT_HAS_CAMERA
#include "camera.h"
#endif

#ifdef ROBOT_HAS_LIDAR
#include "lidar.h"
#endif

#ifdef ROBOT_HAS_TFLM
#include "tflm.h"
#endif

void setup() {
    Serial.begin(115200);
    print("[main] %s (%s.local) Firmware: %u (%s)\n", BLE_DEVICE_NAME, NET_HOSTNAME, BUILD_TIMESTAMP, BUILD_DATETIME);
#ifdef ROBOT_HAS_LED
    led.begin();
#endif
#ifdef ROBOT_HAS_IMU
    imu.begin();
#endif
#ifdef ROBOT_HAS_READER
    reader.begin();
#endif
#ifdef ROBOT_HAS_WRITER
    writer.begin();
#endif
#ifdef ROBOT_HAS_DISPLAY
    display.begin();
#endif
#ifdef ROBOT_HAS_SETTINGS
    settings.begin();
#endif
#ifdef ROBOT_HAS_BLE
    ble.begin();
#endif
#ifdef ROBOT_HAS_OTA
    ota.begin();
#endif
#ifdef ROBOT_HAS_USB
    usb.begin();
#endif
#ifdef ROBOT_HAS_LORA
    lora.begin();
#endif
#ifdef ROBOT_HAS_SCRIPT
    script.begin();
#endif
#ifdef ROBOT_HAS_PYTHON
    python.begin();
#endif
#ifdef ROBOT_HAS_CAMERA
    camera.begin();
#endif
#ifdef ROBOT_HAS_LIDAR
    lidar.begin();
#endif
#ifdef ROBOT_HAS_TFLM
    tflm.begin();
#endif
#ifdef ARDUINO_WEACT_MINI_F411CEU6
    robot.task();
#else
    robot.begin();
#endif
#ifdef ARDUINO_ARCH_STM32
    vTaskStartScheduler();
#endif
}

void loop() {
#ifdef ARDUINO_ARCH_ESP32
    vTaskDelayMS(1000);
#endif
}

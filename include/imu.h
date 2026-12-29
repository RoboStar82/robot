
#pragma once

#include <Arduino.h>
#include <FreeRTOS.h>
#include <SPI.h>
#include <task.h>

#include "config.h"

#include "delay.h"

typedef struct {
    float w;
    float x;
    float y;
    float z;
} quaternion_t;

typedef struct {
    float x;
    float y;
    float z;
} angle_t;

class IMU {
   public:
    IMU();
    virtual ~IMU() = default;

    void begin();
    void end();

    void init();
    void task();

   protected:
    TaskHandle_t taskHandle = nullptr;
    QueueHandle_t taskQueue = xQueueCreate(4, sizeof(int));

    angle_t angle;

    static inline void task(void* arg);
};

extern IMU imu;

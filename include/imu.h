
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
} IMUQuaternion_t;

typedef struct {
    float x;
    float y;
    float z;
} IMUState_t;

class IMU {
   public:
    IMU();
    virtual ~IMU() = default;

    void begin();
    void end();

    void init();
    void task();

    IMUState_t getState();

    bool setState(IMUState_t newState);

    void onChange(IMUState_t oldState);

    void printState(IMUState_t state);

   protected:
    TaskHandle_t taskHandle = nullptr;
    QueueHandle_t taskQueue = xQueueCreate(4, sizeof(int));

    IMUState_t state;

    static inline void task(void* arg);
};

extern IMU imu;

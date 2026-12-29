
#pragma once

#include <Arduino.h>
#include <FreeRTOS.h>
#include <task.h>

#include <string>

#include "config.h"

/**
 * Отдельная задача FreeRTOS для чтения данных из нескольких потоков, включая Serial и otaUart
 * Полученные данные перенаправляются в proxySerial и интерпретаторам Python и JavaScript
 * Эта же задача перенаправляет данные из proxySerial в Serial или writer
 */
class Reader {
   public:
    Reader();
    virtual ~Reader() = default;

    void begin();
    void end();

    size_t read(Stream& stream, std::string& source);

    void task();

   protected:
    TaskHandle_t taskHandle = nullptr;

    static inline void task(void* arg);
};

extern Reader reader;

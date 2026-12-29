
#pragma once

#include <Arduino.h>
#include <FreeRTOS.h>
#include <queue.h>
#include <semphr.h>
#include <task.h>

#include "config.h"

/**
 * Асинхронная неблокирующая замена стандартного Serial с большим буфером записи
 * Вместо стандартного Serial.print() используем полностью аналогичный writer.print(), записывающий данные в буфер
 * Отдельная задача FreeRTOS получает данные из буфера и копирует их в несколько потоков, включая Serial и otaUart
 */
class Writer : public Print {
   public:
    Writer();
    virtual ~Writer() = default;

    void begin();
    void end();

    size_t write(uint8_t c) override;
    size_t write(const uint8_t* buffer, size_t length) override;
    void flush() override;

    size_t send(Stream& stream, const uint8_t* buffer, size_t length);

    void task();

    explicit operator bool() const {
        return taskHandle != nullptr;
    }

    static int write(void* cookie, const char* buffer, int length);

   protected:
    TaskHandle_t taskHandle = nullptr;

    /**
     * Изменённый глобальный stdout для ESP32
     */
    FILE* stdoutReplaced = nullptr;

    /**
     * Блокировка работы с буфером записи
     */
    SemaphoreHandle_t txLock = xSemaphoreCreateMutex();

    /**
     * Буфер записи
     */
    uint8_t txBuffer[4096];

    /**
     * Количество данных в буфере записи
     */
    size_t txLength = 0;

    /**
     * Позиция данных в буфере записи, отправленных через Serial, не превышающая txLength
     * В отличие от otaUart, который может быть подключен или не подключен, Serial работает постоянно
     * Поэтому при отправке данных через Serial буфер записи не очищается, а позиция txSerial увеличивается, пока не достигнет txLength
     * После того, как все данные из буфера записи отправлены, txSerial и txLength обнуляются
     */
    size_t txSerial = 0;

    static inline void task(void* arg);
};

extern Writer writer;

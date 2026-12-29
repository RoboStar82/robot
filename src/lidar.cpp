
#include <Arduino.h>
#include <FreeRTOS.h>
#include <task.h>

#include "config.h"

#ifdef ROBOT_HAS_LIDAR

#include "lidar.h"

#include "delay.h"
#include "print.h"

Lidar lidar;

Uart lidarSerial(LIDAR_RX_PIN, LIDAR_TX_PIN);

Lidar::Lidar() {}

void Lidar::begin() {
    lidarSerial.setTimeout(100);
    lidarSerial.begin(460800);
    zero();
    getDeviceInfo();
    getDeviceHealth();
}

bool Lidar::start() {
    if (!taskHandle) {
        xTaskCreate(task, "lidar_task", 4096, NULL, 1, &taskHandle);
        needStop = false;
        return true;
    }
    return false;
}

bool Lidar::stop() {
    if (needStop) {
        return false;
    }
    needStop = true;
    return true;
}

void Lidar::task() {
    int errors = 0;
    while (!sendStartCommand()) {
        vTaskDelayMS(1000);
    }
    zero();
    while (!needStop) {
        // 0..359
        uint16_t angle = 0;
        // 0..
        uint16_t distance = 0;
        // 0..
        uint8_t strength = 0;
        // Сканирование
        if (scan(angle, distance, strength)) {
            distances[angle] = distance;
            errors = 0;
        } else if (++errors > 999) {
            print("[lidar] %d errors\n", errors);
            sendStopCommand();
            vTaskDelayMS(1000);
            sendStartCommand();
            errors = 0;
        } else {
            vTaskDelayMS(1);
        }
    }
    zero();
    sendStopCommand();
    taskHandle = nullptr;
    vTaskDelete(NULL);
}

bool Lidar::scan(uint16_t& angle, uint16_t& distance, uint8_t& strength) {
    if (!taskHandle) {
        return false;
    }
    int count = 0;
    while (lidarSerial.available() < 5) {
        count++;
        if (count > 1000) {
            print("[lidar] read bytes (5)\n");
            return false;
        }
        vTaskDelayMS(1);
    }
    uint8_t data[5];
    if (lidarSerial.readBytes(data, 5) < 5) {
        print("[lidar] read bytes (5)\n");
        return false;
    }
    if ((data[0] >> 0) & 0x01 == (data[0] >> 1) & 0x01) {
        print("[lidar] scan 2 byte\n");
        return false;
    }
    if (data[1] & 0x01 != 0x01) {
        print("[lidar] check bit\n");
        return false;
    }
    angle = ((data[1] | (data[2] << 8)) >> 7) % 360;
    distance = (data[3] | (data[4] << 8)) >> 2;
    strength = data[0] >> 2;
    return true;
}

bool Lidar::sendStartCommand() {
    skipAll();
    if (!sendCommand(0x20)) {
        skipAll();
        return false;
    }
    uint8_t type;
    uint8_t subtype;
    uint32_t length;
    if (!readHeader(type, subtype, length)) {
        return false;
    }
    if (length != 5) {
        return false;
    }
    return true;
}

bool Lidar::sendResetCommand() {
    skipAll();
    if (!sendCommand(0x40)) {
        skipAll();
        return false;
    }
    skipAll();
    return true;
}

bool Lidar::sendStopCommand() {
    skipAll();
    if (!sendCommand(0x25)) {
        skipAll();
        return false;
    }
    skipAll();
    return true;
}

bool Lidar::getDeviceInfo() {
    if (taskHandle) {
        return false;
    }
    if (!sendCommand(0x50)) {
        return false;
    }
    uint8_t type;
    uint8_t subtype;
    uint32_t length;
    if (!readHeader(type, subtype, length)) {
        return false;
    }
    if (type != 0x04) {
        return false;
    }
    uint8_t model = 0;
    uint8_t firmwareVersion1 = 0;
    uint8_t firmwareVersion2 = 0;
    uint8_t hardwareVersion = 0;
    uint8_t serial[16] = "";
    if (length >= 1) {
        if (lidarSerial.readBytes(&model, 1) < 1) {
            return false;
        }
    }
    if (length >= 2) {
        if (lidarSerial.readBytes(&firmwareVersion1, 1) < 1) {
            return false;
        }
    }
    if (length >= 3) {
        if (lidarSerial.readBytes(&firmwareVersion2, 1) < 1) {
            return false;
        }
    }
    if (length >= 4) {
        if (lidarSerial.readBytes(&hardwareVersion, 1) < 1) {
            return false;
        }
    }
    if (length >= 20) {
        if (lidarSerial.readBytes(serial, 16) < 16) {
            return false;
        }
    }
    print("[lidar] device info: model=0x%02x, firmware version=%d.%d, hardware version=0x%02x\n", model, firmwareVersion1, firmwareVersion2, hardwareVersion);
    return true;
}

bool Lidar::getDeviceHealth() {
    if (taskHandle) {
        return false;
    }
    if (!sendCommand(0x52)) {
        return false;
    }
    uint8_t type;
    uint8_t subtype;
    uint32_t length;
    if (!readHeader(type, subtype, length)) {
        return false;
    }
    if (type != 0x06) {
        return false;
    }
    uint8_t status = 0;
    uint8_t error1 = 0;
    uint8_t error2 = 0;
    if (length >= 1) {
        if (lidarSerial.readBytes(&status, 1) < 1) {
            return false;
        }
    }
    if (length >= 2) {
        if (lidarSerial.readBytes(&error1, 1) < 1) {
            return false;
        }
    }
    if (length >= 3) {
        if (lidarSerial.readBytes(&error2, 1) < 1) {
            return false;
        }
    }
    print("[lidar] device health: status=0x%02x, error=0x%04x\n", status, (error1 << 0) | (error2 << 8));
    return true;
}

bool Lidar::getLidarConf(uint32_t conf) {
    if (taskHandle) {
        return false;
    }
    if (!sendCommand(0x84, (uint8_t*)(&conf), 4)) {
        return false;
    }
    uint8_t type;
    uint8_t subtype;
    uint32_t length;
    if (!readHeader(type, subtype, length)) {
        return false;
    }
    if (type != 0x20) {
        return false;
    }
    skipBytes(length);
    return true;
}

bool Lidar::sendCommand(uint8_t command, uint8_t* payload, uint8_t size) {
#if LIDAR_DEBUG_TX
    if (payload != nullptr && size > 0) {
        print("[lidar] tx: command=0x%02x, payload size=%d\n", command, size);
    } else {
        print("[lidar] tx: command=0x%02x\n", command);
    }
#endif
    uint8_t checksum = 0;
    if (lidarSerial.write(0xa5) < 1) {
        print("[lidar] send byte (1) 0xa5\n");
        return false;
    }
    checksum ^= 0xa5;
    if (lidarSerial.write(command) < 1) {
        print("[lidar] send byte (2) 0x%02x\n", command);
        return false;
    }
    checksum ^= command;
    if ((command & 0x80) || (payload != nullptr && size > 0)) {
        if (lidarSerial.write(size) < 1) {
            print("[lidar] send byte (3) 0x%02x\n", size);
            return false;
        }
        checksum ^= size;
        for (int i = 0; i < size; i++) {
            if (lidarSerial.write(payload[i]) < 1) {
                print("[lidar] send byte (%d) 0x%02x\n", i + 4, payload[i]);
                return false;
            }
            checksum ^= payload[i];
        }
        if (lidarSerial.write(checksum) < 1) {
            print("[lidar] send byte (%d) 0x%02x\n", size + 4, checksum);
            return false;
        }
    }
    return true;
}

bool Lidar::readHeader(uint8_t& type, uint8_t& subtype, uint32_t& length) {
    uint8_t c;
    if (lidarSerial.readBytes(&c, 1) < 1 || c != '\xa5') {
        print("[lidar] read byte (1)\n");
        return false;
    }
    if (lidarSerial.readBytes(&c, 1) < 1 || c != '\x5a') {
        print("[lidar] read byte (2)\n");
        return false;
    }
    if (lidarSerial.readBytes(&c, 1) < 1) {
        print("[lidar] read byte (3)\n");
        return false;
    }
    subtype = c >> 6;
    length = c & 0x3f;
    for (int i = 1; i < 4; i++) {
        if (lidarSerial.readBytes(&c, 1) < 1) {
            print("[lidar] read byte (%d)\n", i + 3);
            return false;
        }
        subtype |= c << i;
    }
    if (lidarSerial.readBytes(&type, 1) < 1) {
        print("[lidar] read byte (7)\n");
        return false;
    }
#if LIDAR_DEBUG_RX
    print("[lidar] rx: type=0x%02x, subtype=0x%02x, length=%d\n", type, subtype, length);
#endif
    return true;
}

bool Lidar::skipBytes(size_t length) {
    uint8_t c;
    for (size_t i = 0; i < length; i++) {
        if (lidarSerial.readBytes(&c, 1) < 1) {
            print("[lidar] read byte (%d)\n", i);
            return false;
        }
#if LIDAR_DEBUG_RX
        print("[lidar] skip byte (%d) 0x%02x\n", i, c);
#endif
    }
    return true;
}

bool Lidar::skipAll() {
    uint8_t c;
    while (lidarSerial.available()) {
        lidarSerial.readBytes(&c, 1);
    }
    return true;
}

void Lidar::zero() {
    memset(distances, 0, sizeof(distances));
}

void Lidar::task(void* arg) {
    lidar.task();
}

#endif

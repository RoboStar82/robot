
#include <Arduino.h>
#include <FreeRTOS.h>
#include <SPI.h>
#include <task.h>

#include "config.h"

#ifdef ROBOT_HAS_IMU

#include <lsm6dsox_reg.h>
#include <lsm6dsv_reg.h>

#include "imu.h"

#include "print.h"
#include "delay.h"

SPIClass imuSPI = SPIClass(IMU_MOSI_PIN, IMU_MISO_PIN, IMU_SCK_PIN);
SPISettings imuSPISettings = SPISettings(2000000, MSBFIRST, SPI_MODE3);

uint8_t imu_id = 0;

int32_t imu_write(void* handle, uint8_t addr, const uint8_t* data, uint16_t size) {
    imuSPI.beginTransaction(imuSPISettings);
    digitalWrite(IMU_NSS_PIN, LOW);
    imuSPI.transfer(addr);
    for (int i = 0; i < size; i++) {
        imuSPI.transfer(data[i]);
    }
    digitalWrite(IMU_NSS_PIN, HIGH);
    imuSPI.endTransaction();
    return 0;
}

int32_t imu_read(void* handle, uint8_t addr, uint8_t* data, uint16_t size) {
    imuSPI.beginTransaction(imuSPISettings);
    digitalWrite(IMU_NSS_PIN, LOW);
    imuSPI.transfer(addr | 0x80);
    for (int i = 0; i < size; i++) {
        *(data + i) = imuSPI.transfer(0x00);
    }
    digitalWrite(IMU_NSS_PIN, HIGH);
    imuSPI.endTransaction();
    return 0;
}

void imu_delay(uint32_t ms) {
    vTaskDelayMS(ms);
}

float imu_bits2float(uint32_t bits) {
    float r;
    memcpy(&r, &bits, sizeof(r));
    return r;
}

IMUQuaternion_t imu_data2quaternion(uint8_t* data) {
    uint16_t raw_x = ((uint16_t)data[1] << 8) | data[0];
    uint16_t raw_y = ((uint16_t)data[3] << 8) | data[2];
    uint16_t raw_z = ((uint16_t)data[5] << 8) | data[4];
    IMUQuaternion_t r = {
        .w = 0,
        .x = imu_bits2float(lsm6dsv_from_f16_to_f32(raw_x)),
        .y = imu_bits2float(lsm6dsv_from_f16_to_f32(raw_y)),
        .z = imu_bits2float(lsm6dsv_from_f16_to_f32(raw_z)),
    };
    float sum = r.x * r.x + r.y * r.y + r.z * r.z;
    if (sum < 1.0) {
        r.w = sqrtf(1.0f - sum);
    }
    return r;
}

IMUState_t imu_quaternion2state(IMUQuaternion_t q) {
    IMUState_t r;

    float sinr_cosp = 2.0f * (q.w * q.x + q.y * q.z);
    float cosr_cosp = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
    r.x = atan2f(sinr_cosp, cosr_cosp) * RAD_TO_DEG;

    float sinp = 2.0f * (q.w * q.y - q.z * q.x);
    if (fabsf(sinp) >= 1.0f) {
        r.y = copysignf(90.0f, sinp);
    } else {
        r.y = asinf(sinp) * RAD_TO_DEG;
    }

    float siny_cosp = 2.0f * (q.w * q.z + q.x * q.y);
    float cosy_cosp = 1.0f - 2.0f * (q.y * q.y + q.z * q.z);
    r.z = atan2f(siny_cosp, cosy_cosp) * RAD_TO_DEG;

    return r;
}

stmdev_ctx_t imuLSM6DSx = {
    .write_reg = imu_write,
    .read_reg = imu_read,
    .mdelay = imu_delay,
    .handle = &imuSPI,
};

IMU imu;

IMU::IMU() {}

void IMU::begin() {
    if (!taskHandle) {
        xTaskCreate(task, "imu_task", 4096, NULL, 1, &taskHandle);
    }
}

void IMU::end() {
    if (taskHandle) {
        vTaskDelete(taskHandle);
        taskHandle = nullptr;
    }
}

void IMU::init() {
    pinMode(IMU_NSS_PIN, OUTPUT);
    digitalWrite(IMU_NSS_PIN, HIGH);
    imuSPI.begin();
    vTaskDelayMS(100);
    lsm6dsv_get_device_id(&imuLSM6DSx, &imu_id);
}

IMUState_t IMU::getState() {
    return state;
}

bool IMU::setState(IMUState_t newState) {
    if (abs(newState.x - state.x) > 0.5 || abs(newState.y - state.y) > 0.5 || abs(newState.z - state.z) > 0.5) {
        IMUState_t oldState = state;
        state = newState;
        onChange(oldState);
        return true;
    }
    return false;
}

void IMU::onChange(IMUState_t oldState) {
    printState(state);
}

void IMU::printState(IMUState_t state) {
    print("[IMU] X: %d Y: %d Z: %d\n", (int)state.x, (int)state.y, (int)state.z);
}

void IMU::task() {
    init();
    print("[IMU] device id: 0x%02x\n", imu_id);
    if (imu_id == LSM6DSV_ID) {
        print("[IMU] device id: LSM6DSV\n");
        lsm6dsv_fifo_sflp_raw_t fifo_sflp = {
            .game_rotation = 1,
            .gravity = 0,
            .gbias = 0,
        };
        lsm6dsv_fifo_status_t fifo_status;
        lsm6dsv_sw_por(&imuLSM6DSx);
        lsm6dsv_set_block_data_update(&imuLSM6DSx, PROPERTY_ENABLE);
        lsm6dsv_set_gy_full_scale(&imuLSM6DSx, LSM6DSV_1000dps);
        lsm6dsv_set_xl_full_scale(&imuLSM6DSx, LSM6DSV_2g);
        lsm6dsv_set_fifo_sflp_batch(&imuLSM6DSx, fifo_sflp);
        lsm6dsv_set_fifo_watermark(&imuLSM6DSx, 1);
        lsm6dsv_set_fifo_mode(&imuLSM6DSx, LSM6DSV_STREAM_MODE);
        lsm6dsv_set_gy_data_rate(&imuLSM6DSx, LSM6DSV_ODR_HA02_AT_6400Hz);
        lsm6dsv_set_xl_data_rate(&imuLSM6DSx, LSM6DSV_ODR_AT_1Hz875);
        lsm6dsv_set_sflp_data_rate(&imuLSM6DSx, LSM6DSV_SFLP_15Hz);
        lsm6dsv_set_sflp_game_rotation(&imuLSM6DSx, PROPERTY_ENABLE);
        while (true) {
            lsm6dsv_get_fifo_status(&imuLSM6DSx, &fifo_status);
            if (fifo_status.fifo_th == 1) {
                uint16_t count = fifo_status.fifo_level;
                IMUState_t newState;
                while (count--) {
                    lsm6dsv_fifo_out_raw_t fifo_data;
                    lsm6dsv_get_fifo_out_raw(&imuLSM6DSx, &fifo_data);
                    switch (fifo_data.tag) {
                        case LSM6DSV_SFLP_GAME_ROTATION_VECTOR_TAG:
                            newState = imu_quaternion2state(imu_data2quaternion(fifo_data.data));
                            break;
                    }
                }
                setState(newState);
            }
            vTaskDelayMS(100);
        }
    }
    while (true) {
        vTaskDelayMS(1000);
    }
}

void IMU::task(void* arg) {
    imu.task();
}

#endif

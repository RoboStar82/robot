
#include <Arduino.h>

#include "config.h"

#include "robot.h"

#include "controller.h"
#include "motor.h"
#include "delay.h"
#include "print.h"

Robot robot;

Robot::Robot() {}

void Robot::begin() {
    if (!taskHandle) {
        xTaskCreate(task, "robot_task", 4096, NULL, 1, &taskHandle);
    }
}

void Robot::setSpeed(int speedLF, int speedRF, int speedLB, int speedRB) {
#ifdef ROBOT_HAS_MOTOR_MAIN
    motorLF.setSpeed(speedLF);
    motorRF.setSpeed(speedRF);
    motorLB.setSpeed(speedLB);
    motorRB.setSpeed(speedRB);
#endif
}

void Robot::autoStart() {
    if (!autoTaskHandle) {
        xTaskCreate(autoTask, "robot_auto_task", 4096, NULL, 1, &autoTaskHandle);
    }
}

void Robot::autoStop() {
    if (autoTaskHandle) {
        print("[Robot] auto stop\n");
        vTaskDelete(autoTaskHandle);
        autoTaskHandle = nullptr;
        autoEnd();
    }
}

void Robot::autoEnd() {
    print("[Robot] auto end\n");
}

void Robot::updateSpeed() {
#ifdef ROBOT_HAS_CONTROLLER
    ControllerState_t state = controller.getState();

    int ly = (int)4 * state.LY;
    int lx = (int)4 * state.LX;
    int rx = (int)3 * state.RX;
    int ry = (int)-3 * state.RY;

    if (abs(ry) > abs(rx) && ((ry > 0 && ly < 0) || (ry < 0 && ly > 0))) {
        // Разворот
        int ly = (int)3 * state.LY;
        int ry = (int)3 * state.RY;
        setSpeed(ly, ry, ly, ry);
    } else {
        // Обычное
        setSpeed(ly + lx + rx, ly - lx - rx, ly - lx + rx, ly + lx - rx);
    }
#endif
}

void Robot::updateOther() {
#ifdef ROBOT_HAS_CONTROLLER
    ControllerState_t state = controller.getState();
#ifdef ROBOT_HAS_MOTOR_5
    motor5.setSpeed(state.RA * 16);
#endif
#endif
}

void Robot::updateServo() {
    updateCount();
}

void Robot::updateCount() {
}

void Robot::needUpdateSpeed() {
    RobotUpdate_t value = ROBOT_UPDATE_SPEED;
    xQueueSend(taskQueue, &value, 0);
}

void Robot::needUpdateOther() {
    RobotUpdate_t value = ROBOT_UPDATE_OTHER;
    xQueueSend(taskQueue, &value, 0);
}

void Robot::needUpdateServo() {
    RobotUpdate_t value = ROBOT_UPDATE_SERVO;
    xQueueSend(taskQueue, &value, 0);
}

void Robot::needUpdateAutoStart() {
    RobotUpdate_t value = ROBOT_UPDATE_START;
    xQueueSend(taskQueue, &value, 0);
}

void Robot::needUpdateAutoStop() {
    RobotUpdate_t value = ROBOT_UPDATE_STOP;
    xQueueSend(taskQueue, &value, 0);
}

void Robot::stop() {
    setSpeed(0, 0, 0, 0);
}

void Robot::task() {
#ifdef ROBOT_HAS_MOTOR_MAIN
    motorLF.begin();
    motorRF.begin();
    motorLB.begin();
    motorRB.begin();
#endif

#ifdef ROBOT_HAS_MOTOR_SECONDARY
#ifdef ROBOT_HAS_MOTOR_SECONDARY_UART
    motorSerial.begin(115200);
#else
#ifdef ROBOT_HAS_MOTOR_SECONDARY_PWM_UART
    motorSerial.begin(115200);
#endif
#endif
#ifdef ROBOT_HAS_MOTOR_5
    motor5.begin();
#endif
#ifdef ROBOT_HAS_MOTOR_6
    motor6.begin();
#endif
#ifdef ROBOT_HAS_MOTOR_SECONDARY_PWM_UART
    char data[6] = {0};
    while (true) {
        while (motorSerial.available() > 0 && motorSerial.peek() != 'M') {
            motorSerial.read();
        }
        while (motorSerial.available() < 5) {
            vTaskDelayMS(1);
        }
        motorSerial.readBytes(data, 5);
        char name = data[1];
        int speed = 0;
        if ('0' <= data[3] && data[3] <= '9') {
            speed += 16 * (data[3] - '0');
        } else if ('a' <= data[3] && data[3] <= 'f') {
            speed += 16 * (data[3] - 'a' + 10);
        } else if ('A' <= data[3] && data[3] <= 'F') {
            speed += 16 * (data[3] - 'A' + 10);
        }
        if ('0' <= data[4] && data[4] <= '9') {
            speed += data[4] - '0';
        } else if ('a' <= data[4] && data[4] <= 'f') {
            speed += data[4] - 'a' + 10;
        } else if ('A' <= data[4] && data[4] <= 'F') {
            speed += data[4] - 'A' + 10;
        }
        if (data[2] == '-') {
            speed = -speed;
        }
        switch (name) {
#ifdef ROBOT_HAS_MOTOR_5
            case '5':
                motor5.setSpeed(speed);
                break;
#endif
#ifdef ROBOT_HAS_MOTOR_6
            case '6':
                motor6.setSpeed(speed);
                break;
#endif
            default:
                break;
        }
        snprintf(data, sizeof(data), "M%c%s%02x", name, speed < 0 ? "-" : "+", speed < 0 ? -speed : speed);
        motorSerial.printf("OK %s\n", data);
    }
#endif
#endif

    while (true) {
        RobotUpdate_t update;
        if (xQueueReceiveMS(taskQueue, &update, 50) == pdTRUE) {
            switch (update) {
                case ROBOT_UPDATE_STOP:
                    autoStop();
                    break;
                case ROBOT_UPDATE_START:
                    autoStart();
                    break;
                case ROBOT_UPDATE_SPEED:
                    updateSpeed();
                    break;
                case ROBOT_UPDATE_SERVO:
                    updateServo();
                    break;
                case ROBOT_UPDATE_OTHER:
                    updateOther();
                    break;
            }
        } else {
            updateCount();
        }
#ifdef ROBOT_HAS_MOTOR_SECONDARY_UART
        while (motorSerial.available() > 0) {
            print("[Motor UART] %c\n", motorSerial.read());
        }
#endif
    }
}

void Robot::task(void* arg) {
    robot.task();
}

void Robot::autoTask() {
    print("[Robot] auto start\n");
}

void Robot::autoTask(void* arg) {
    robot.autoTask();
}


#include <Arduino.h>

#include "config.h"

#include "robot.h"

#include "controller.h"
#include "motor.h"
#include "servo.h"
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
#ifdef ROBOT_HAS_MOTOR5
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
#ifdef ROBOT_HAS_MOTOR5
    motor5.begin();
#endif
#ifdef ROBOT_HAS_MOTOR6
    motor6.begin();
#endif
#ifdef ROBOT_HAS_MOTOR7
    motor7.begin();
#endif
#ifdef ROBOT_HAS_MOTOR8
    motor8.begin();
#endif
#endif

#ifdef ROBOT_HAS_SERVO
#ifdef ROBOT_HAS_SERVO1
    servo1.begin();
#endif
#ifdef ROBOT_HAS_SERVO2
    servo2.begin();
#endif
#ifdef ROBOT_HAS_SERVO3
    servo3.begin();
#endif
#ifdef ROBOT_HAS_SERVO4
    servo4.begin();
#endif
#ifdef ROBOT_HAS_SERVO5
    servo5.begin();
#endif
#ifdef ROBOT_HAS_SERVO6
    servo6.begin();
#endif
#ifdef ROBOT_HAS_SERVO7
    servo7.begin();
#endif
#ifdef ROBOT_HAS_SERVO8
    servo8.begin();
#endif
#endif

#ifdef ROBOT_HAS_MOTOR_SECONDARY_PWM_UART
    char data[6] = {0};
    char type = '\0';
    char name = '\0';
    while (true) {
        while (motorSerial.available() > 0) {
            type = motorSerial.peek();
            if (type != 'M' && type != 'm' && type != 'S' && type != 's') {
                motorSerial.read();
            }
        }
        while (motorSerial.available() < 5) {
            vTaskDelayMS(1);
        }
        motorSerial.readBytes(data, 5);
        name = data[1];
        int value = 0;
        if ('0' <= data[3] && data[3] <= '9') {
            value += 16 * (data[3] - '0');
        } else if ('a' <= data[3] && data[3] <= 'f') {
            value += 16 * (data[3] - 'a' + 10);
        } else if ('A' <= data[3] && data[3] <= 'F') {
            value += 16 * (data[3] - 'A' + 10);
        }
        if ('0' <= data[4] && data[4] <= '9') {
            value += data[4] - '0';
        } else if ('a' <= data[4] && data[4] <= 'f') {
            value += data[4] - 'a' + 10;
        } else if ('A' <= data[4] && data[4] <= 'F') {
            value += data[4] - 'A' + 10;
        }
        if (data[2] == '-') {
            value = -value;
        }
        switch (type) {
            case 'M':
            case 'm':
                switch (name) {
#ifdef ROBOT_HAS_MOTOR5
                    case '5':
                        motor5.setSpeed(value);
                        break;
#endif
#ifdef ROBOT_HAS_MOTOR6
                    case '6':
                        motor6.setSpeed(value);
                        break;
#endif
#ifdef ROBOT_HAS_MOTOR7
                    case '7':
                        motor7.setSpeed(value);
                        break;
#endif
#ifdef ROBOT_HAS_MOTOR8
                    case '8':
                        motor8.setSpeed(value);
                        break;
#endif
                    default:
                        break;
                }
                break;
            case 'S':
            case 's':
                switch (name) {
                    case '1':
#ifdef ROBOT_HAS_SERVO1
                        servo1.setAngle(value);
#endif
                        break;
                    case '2':
#ifdef ROBOT_HAS_SERVO2
                        servo2.setAngle(value);
#endif
                        break;
                    case '3':
#ifdef ROBOT_HAS_SERVO3
                        servo3.setAngle(value);
#endif
                        break;
                    case '4':
#ifdef ROBOT_HAS_SERVO4
                        servo4.setAngle(value);
#endif
                        break;
                    case '5':
#ifdef ROBOT_HAS_SERVO5
                        servo5.setAngle(value);
#endif
                        break;
                    case '6':
#ifdef ROBOT_HAS_SERVO6
                        servo6.setAngle(value);
#endif
                        break;
                    case '7':
#ifdef ROBOT_HAS_SERVO7
                        servo7.setAngle(value);
#endif
                        break;
                    case '8':
#ifdef ROBOT_HAS_SERVO8
                        servo8.setAngle(value);
#endif
                        break;
                }
                break;
        }
        snprintf(data, sizeof(data), "%c%c%s%02x", type, name, value < 0 ? "-" : "+", value < 0 ? -value : value);
        motorSerial.printf("OK %s\n", data);
    }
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


#include <Arduino.h>

#include "config.h"

#include "motor.h"

#include "print.h"

#ifdef ROBOT_HAS_MOTOR_MAIN
#ifdef ROBOT_HAS_MOTOR_MAIN_MCPWM
MotorMCPWM motorLF = MotorMCPWM("LF", MOTOR_LF_PIN1, MOTOR_LF_PIN2);
MotorMCPWM motorRF = MotorMCPWM("RF", MOTOR_RF_PIN1, MOTOR_RF_PIN2);
MotorMCPWM motorLB = MotorMCPWM("LB", MOTOR_LB_PIN1, MOTOR_LB_PIN2);
MotorMCPWM motorRB = MotorMCPWM("RB", MOTOR_RB_PIN1, MOTOR_RB_PIN2);
#else
#ifdef ROBOT_HAS_MOTOR_MAIN_PWM
MotorPWM motorLF = MotorPWM("LF", MOTOR_LF_PIN1, MOTOR_LF_PIN2);
MotorPWM motorRF = MotorPWM("RF", MOTOR_RF_PIN1, MOTOR_RF_PIN2);
MotorPWM motorLB = MotorPWM("LB", MOTOR_LB_PIN1, MOTOR_LB_PIN2);
MotorPWM motorRB = MotorPWM("RB", MOTOR_RB_PIN1, MOTOR_RB_PIN2);
#else
Motor motorLF = Motor("LF");
Motor motorRF = Motor("RF");
Motor motorLB = Motor("LB");
Motor motorRB = Motor("RB");
#endif
#endif
#endif

#ifdef ROBOT_HAS_MOTOR_SECONDARY
#ifdef ROBOT_HAS_MOTOR_SECONDARY_MCPWM
#ifdef ROBOT_HAS_MOTOR5
MotorMCPWM motor5 = MotorMCPWM("5", MOTOR5_PIN1, MOTOR5_PIN2);
#endif
#ifdef ROBOT_HAS_MOTOR6
MotorMCPWM motor6 = MotorMCPWM("6", MOTOR6_PIN1, MOTOR6_PIN2);
#endif
#ifdef ROBOT_HAS_MOTOR7
MotorMCPWM motor7 = MotorMCPWM("7", MOTOR7_PIN1, MOTOR7_PIN2);
#endif
#ifdef ROBOT_HAS_MOTOR8
MotorMCPWM motor8 = MotorMCPWM("8", MOTOR8_PIN1, MOTOR8_PIN2);
#endif
#else
#ifdef ROBOT_HAS_MOTOR_SECONDARY_PWM
#ifdef ROBOT_HAS_MOTOR_SECONDARY_PWM_UART
Uart motorSerial(MOTOR_SECONDARY_RX_PIN, MOTOR_SECONDARY_TX_PIN);
#endif
#ifdef ROBOT_HAS_MOTOR5
MotorPWM motor5 = MotorPWM("5", MOTOR5_PIN1, MOTOR5_PIN2);
#endif
#ifdef ROBOT_HAS_MOTOR6
MotorPWM motor6 = MotorPWM("6", MOTOR6_PIN1, MOTOR6_PIN2);
#endif
#ifdef ROBOT_HAS_MOTOR7
MotorPWM motor7 = MotorPWM("7", MOTOR7_PIN1, MOTOR7_PIN2);
#endif
#ifdef ROBOT_HAS_MOTOR8
MotorPWM motor8 = MotorPWM("8", MOTOR8_PIN1, MOTOR8_PIN2);
#endif
#else
#ifdef ROBOT_HAS_MOTOR_SECONDARY_UART
Uart motorSerial(MOTOR_SECONDARY_RX_PIN, MOTOR_SECONDARY_TX_PIN);
#ifdef ROBOT_HAS_MOTOR5
MotorUart motor5 = MotorUart("5");
#endif
#ifdef ROBOT_HAS_MOTOR6
MotorUart motor6 = MotorUart("6");
#endif
#ifdef ROBOT_HAS_MOTOR7
MotorUart motor7 = MotorUart("7");
#endif
#ifdef ROBOT_HAS_MOTOR8
MotorUart motor8 = MotorUart("8");
#endif
#endif
#endif
#endif
#endif

Motor::Motor(const char* _name) {
    name = _name;
}

void Motor::begin() {}

const char* Motor::getName() {
    return name;
}

void Motor::setMinSpeed(uint value) {
    minSpeed = value;
}

void Motor::setMaxSpeed(uint value) {
    maxSpeed = value;
}

int Motor::getEncoderSpeed() {
    return encoderSpeed;
}

void Motor::setEncoderSpeed(int value) {
    encoderSpeed = value;
    if (value) {
        encoderWorks = true;
    }
}

void Motor::setSpeed(int value) {
    bool back = value < 0;
    uint absSpeed = back ? -value : value;
    if (absSpeed) {
        if (minSpeed < maxSpeed) {
            if (absSpeed < minSpeed) {
                absSpeed = minSpeed;
            } else if (absSpeed > maxSpeed) {
                absSpeed = maxSpeed;
            }
        }
    }
    int newSpeed = back ? -absSpeed : absSpeed;
    if (speed != newSpeed) {
        speed = newSpeed;
        print("[Motor %s] %d\n", name, speed);
    }
}

MotorPWM::MotorPWM(const char* _name, uint8_t _pwmPin1, uint8_t _pwmPin2) : Motor(_name) {
    pwmPin1 = _pwmPin1;
    pwmPin2 = _pwmPin2;
}

void MotorPWM::begin() {
#ifdef ARDUINO_ARCH_ESP32
    if (pwmPin1) {
        ledcAttach(pwmPin1, 25000, 8);
    }
    if (pwmPin2) {
        ledcAttach(pwmPin2, 25000, 8);
    }
#endif
#ifdef ARDUINO_ARCH_STM32
    minSpeed = 0;
    maxSpeed = 100;
    if (pwmPin1) {
        pwmTimer1 = new HardwareTimer((TIM_TypeDef*)pinmap_peripheral(digitalPinToPinName(pwmPin1), PinMap_PWM));
        pwmChannel1 = STM_PIN_CHANNEL(pinmap_function(digitalPinToPinName(pwmPin1), PinMap_PWM));
    }
    if (pwmPin2) {
        pwmTimer2 = new HardwareTimer((TIM_TypeDef*)pinmap_peripheral(digitalPinToPinName(pwmPin2), PinMap_PWM));
        pwmChannel2 = STM_PIN_CHANNEL(pinmap_function(digitalPinToPinName(pwmPin2), PinMap_PWM));
    }
#endif
}

void MotorPWM::setSpeed(int value) {
    bool back = value < 0;
    uint absSpeed = back ? -value : value;
    if (absSpeed) {
        if (minSpeed < maxSpeed) {
            if (absSpeed < 0xff) {
                absSpeed = minSpeed + absSpeed * (maxSpeed - minSpeed) / 0xff;
            } else {
                absSpeed = maxSpeed;
            }
        }
    }
    int newSpeed = back ? -absSpeed : absSpeed;
    if (speed != newSpeed) {
        speed = newSpeed;
#ifdef ARDUINO_ARCH_ESP32
        if (pwmPin1) {
            ledcWrite(pwmPin1, back ? 0 : absSpeed);
        }
        if (pwmPin2) {
            ledcWrite(pwmPin2, back ? absSpeed : 0);
        }
#endif
#ifdef ARDUINO_ARCH_STM32
        if (pwmTimer1) {
            pwmTimer1->setPWM(pwmChannel1, pwmPin1, 25000, back ? 0 : absSpeed);
        }
        if (pwmTimer2) {
            pwmTimer2->setPWM(pwmChannel2, pwmPin2, 25000, back ? absSpeed : 0);
        }
#endif
        print("[Motor %s] %d\n", name, speed);
    }
}

#ifdef ROBOT_HAS_MOTOR_SECONDARY_UART

MotorUart::MotorUart(const char* _name) : Motor(_name) {
}

void MotorUart::begin() {
}

void MotorUart::setSpeed(int value) {
    bool back = value < 0;
    uint absSpeed = back ? -value : value;
    if (absSpeed) {
        if (minSpeed < maxSpeed) {
            if (absSpeed < 0xff) {
                absSpeed = minSpeed + absSpeed * (maxSpeed - minSpeed) / 0xff;
            } else {
                absSpeed = maxSpeed;
            }
        }
    }
    int newSpeed = back ? -absSpeed : absSpeed;
    if (speed != newSpeed) {
        speed = newSpeed;
        char data[6] = {0};
        snprintf(data, sizeof(data), "M%s%s%02x", name, back ? "-" : "+", absSpeed);
        data[sizeof(data) - 1] = '\n';
        motorSerial.write(data, sizeof(data));
        data[sizeof(data) - 1] = '\0';
        print("[Motor %s] %d %s\n", name, speed, data);
    }
}

#endif

#ifdef ARDUINO_ARCH_ESP32

MotorMCPWM::MotorMCPWM(const char* _name, uint8_t _pwmPin1, uint8_t _pwmPin2) : MotorPWM(_name, _pwmPin1, _pwmPin2) {
    if (strlen(name) > 1) {
        isLeft = name[0] == 'L';
        isRight = name[0] == 'R';
        isFront = name[1] == 'F';
        isBack = name[1] == 'B';
    }
}

void MotorMCPWM::begin() {
    int group = isFront ? 0 : 1;
    mcpwm_timer_config_t timerConfig = {
        .group_id = group,
        .clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT,
        .resolution_hz = 1000000,
        .count_mode = MCPWM_TIMER_COUNT_MODE_UP,
        .period_ticks = 1000000 / 25000,
    };
    minSpeed = 0.0f * timerConfig.period_ticks;
    maxSpeed = 1.0f * timerConfig.period_ticks;
    mcpwm_new_timer(&timerConfig, &mcpwmTimer);
    mcpwm_operator_config_t operatorConfig = {
        .group_id = group,
    };
    mcpwm_new_operator(&operatorConfig, &mcpwmOperator);
    mcpwm_operator_connect_timer(mcpwmOperator, mcpwmTimer);
    mcpwm_comparator_config_t comparatorConfig = {};
    mcpwm_new_comparator(mcpwmOperator, &comparatorConfig, &mcpwmComparator1);
    mcpwm_new_comparator(mcpwmOperator, &comparatorConfig, &mcpwmComparator2);
    mcpwm_comparator_set_compare_value(mcpwmComparator1, 0);
    mcpwm_comparator_set_compare_value(mcpwmComparator2, 0);
    mcpwm_generator_config_t generatorConfig = {};
    generatorConfig.gen_gpio_num = pwmPin1 ? pwmPin1 : -1;
    mcpwm_new_generator(mcpwmOperator, &generatorConfig, &mcpwmGenerator1);
    generatorConfig.gen_gpio_num = pwmPin2 ? pwmPin2 : -1;
    mcpwm_new_generator(mcpwmOperator, &generatorConfig, &mcpwmGenerator2);
    mcpwm_generator_set_action_on_timer_event(mcpwmGenerator1, MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH));
    mcpwm_generator_set_action_on_compare_event(mcpwmGenerator1, MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, mcpwmComparator1, MCPWM_GEN_ACTION_LOW));
    mcpwm_generator_set_action_on_timer_event(mcpwmGenerator2, MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH));
    mcpwm_generator_set_action_on_compare_event(mcpwmGenerator2, MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, mcpwmComparator2, MCPWM_GEN_ACTION_LOW));
    mcpwm_timer_enable(mcpwmTimer);
    mcpwm_timer_start_stop(mcpwmTimer, MCPWM_TIMER_START_NO_STOP);
    mcpwm_generator_set_force_level(mcpwmGenerator1, 0, true);
    mcpwm_generator_set_force_level(mcpwmGenerator2, 0, true);
}

void MotorMCPWM::setSpeed(int value) {
    uint absSpeed = value < 0 ? -value : value;
    if (absSpeed) {
        if (minSpeed < maxSpeed) {
            if (absSpeed < 0xff) {
                absSpeed = minSpeed + absSpeed * (maxSpeed - minSpeed) / 0xff;
            } else {
                absSpeed = maxSpeed;
            }
        }
    }
    int newSpeed = value < 0 ? -absSpeed : absSpeed;
    if (speed != newSpeed) {
        mcpwm_generator_set_force_level(isLeft ? mcpwmGenerator1 : mcpwmGenerator2, value < 0 ? -1 : 0, true);
        mcpwm_generator_set_force_level(isLeft ? mcpwmGenerator2 : mcpwmGenerator1, value > 0 ? -1 : 0, true);
        speed = newSpeed;
        mcpwm_comparator_set_compare_value(mcpwmComparator1, absSpeed);
        mcpwm_comparator_set_compare_value(mcpwmComparator2, absSpeed);
        print("[Motor %s] %d\n", name, speed);
    }
}

#endif

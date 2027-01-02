
#pragma once

#include <Arduino.h>

#ifdef ARDUINO_ARCH_ESP32
#include <driver/mcpwm_prelude.h>
#endif

class Motor {
   public:
    Motor(const char* name);
    virtual ~Motor() = default;

    void begin();

    const char* getName();

    void setMinSpeed(uint value);
    void setMaxSpeed(uint value);

    int getEncoderSpeed();
    void setEncoderSpeed(int value);

    void setSpeed(int value);

   protected:
    const char* name = "";
    int encoderSpeed = 0;
    bool encoderWorks = false;
    int increaseSpeed = 0;
    uint minSpeed = 0;
    uint maxSpeed = 255;
    int speed = 0;
};

class MotorPWM : Motor {
   public:
    MotorPWM(const char* name, uint8_t pwmPin1, uint8_t pwmPin2);
    virtual ~MotorPWM() = default;

    void begin();

    using Motor::getName;

    using Motor::getEncoderSpeed;
    using Motor::setEncoderSpeed;

    using Motor::setMaxSpeed;
    using Motor::setMinSpeed;

    void setSpeed(int value);

   protected:
    using Motor::encoderSpeed;
    using Motor::encoderWorks;
    using Motor::increaseSpeed;
    using Motor::maxSpeed;
    using Motor::minSpeed;
    using Motor::name;
    using Motor::speed;
    uint8_t pwmPin1 = 0;
    uint8_t pwmPin2 = 0;
#ifdef ARDUINO_ARCH_STM32
    HardwareTimer* pwmTimer1 = nullptr;
    HardwareTimer* pwmTimer2 = nullptr;
    uint32_t pwmChannel1 = 0;
    uint32_t pwmChannel2 = 0;
#endif
};

#ifdef ROBOT_HAS_MOTOR_SECONDARY_UART
class MotorUart : Motor {
   public:
    MotorUart(const char* name);
    virtual ~MotorUart() = default;

    void begin();

    using Motor::getName;

    void setSpeed(int value);

   protected:
    using Motor::name;
    using Motor::speed;
};
#endif

#ifdef ARDUINO_ARCH_ESP32
class MotorMCPWM : MotorPWM {
   public:
    MotorMCPWM(const char* name, uint8_t pwmPin1, uint8_t pwmPin2);
    virtual ~MotorMCPWM() = default;

    void begin();

    using MotorPWM::getName;

    using MotorPWM::getEncoderSpeed;
    using MotorPWM::setEncoderSpeed;

    using MotorPWM::setMaxSpeed;
    using MotorPWM::setMinSpeed;

    void setSpeed(int value);

   protected:
    using MotorPWM::encoderSpeed;
    using MotorPWM::encoderWorks;
    using MotorPWM::increaseSpeed;
    using MotorPWM::maxSpeed;
    using MotorPWM::minSpeed;
    using MotorPWM::name;
    using MotorPWM::pwmPin1;
    using MotorPWM::pwmPin2;
    using MotorPWM::speed;

    bool isLeft = false;
    bool isRight = false;
    bool isFront = false;
    bool isBack = false;

    mcpwm_timer_handle_t mcpwmTimer = nullptr;
    mcpwm_oper_handle_t mcpwmOperator = nullptr;
    mcpwm_cmpr_handle_t mcpwmComparator1 = nullptr;
    mcpwm_cmpr_handle_t mcpwmComparator2 = nullptr;
    mcpwm_gen_handle_t mcpwmGenerator1 = nullptr;
    mcpwm_gen_handle_t mcpwmGenerator2 = nullptr;
};
#endif

#ifdef ROBOT_HAS_MOTOR_MAIN
#ifdef ROBOT_HAS_MOTOR_MAIN_MCPWM
extern MotorMCPWM motorLF;
extern MotorMCPWM motorRF;
extern MotorMCPWM motorLB;
extern MotorMCPWM motorRB;
#else
#ifdef ROBOT_HAS_MOTOR_MAIN_PWM
extern MotorPWM motorLF;
extern MotorPWM motorRF;
extern MotorPWM motorLB;
extern MotorPWM motorRB;
#else
extern Motor motorLF;
extern Motor motorRF;
extern Motor motorLB;
extern Motor motorRB;
#endif
#endif
#endif

#ifdef ROBOT_HAS_MOTOR_SECONDARY
#ifdef ROBOT_HAS_MOTOR_SECONDARY_MCPWM
#ifdef ROBOT_HAS_MOTOR5
extern MotorMCPWM motor5;
#endif
#ifdef ROBOT_HAS_MOTOR6
extern MotorMCPWM motor6;
#endif
#ifdef ROBOT_HAS_MOTOR7
extern MotorMCPWM motor7;
#endif
#ifdef ROBOT_HAS_MOTOR8
extern MotorMCPWM motor8;
#endif
#else
#ifdef ROBOT_HAS_MOTOR_SECONDARY_PWM
#ifdef ROBOT_HAS_MOTOR_SECONDARY_PWM_UART
extern Uart motorSerial;
#endif
#ifdef ROBOT_HAS_MOTOR5
extern MotorPWM motor5;
#endif
#ifdef ROBOT_HAS_MOTOR6
extern MotorPWM motor6;
#endif
#ifdef ROBOT_HAS_MOTOR7
extern MotorPWM motor7;
#endif
#ifdef ROBOT_HAS_MOTOR8
extern MotorPWM motor8;
#endif
#else
#ifdef ROBOT_HAS_MOTOR_SECONDARY_UART
extern Uart motorSerial;
#ifdef ROBOT_HAS_MOTOR5
extern MotorUart motor5;
#endif
#ifdef ROBOT_HAS_MOTOR6
extern MotorUart motor6;
#endif
#ifdef ROBOT_HAS_MOTOR7
extern MotorUart motor7;
#endif
#ifdef ROBOT_HAS_MOTOR8
extern MotorUart motor8;
#endif
#endif
#endif
#endif
#endif

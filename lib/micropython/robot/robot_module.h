
#include "py/runtime.h"

/* delay */

extern mp_obj_t mp_robot_delay(mp_obj_t ms_obj);
extern mp_obj_t mp_robot_delayMicroseconds(mp_obj_t us_obj);

/* Robot */

typedef struct {
    mp_obj_base_t base;
} mp_robot_robot_obj_t;

extern mp_obj_t mp_robot_robot_init(mp_obj_t self_obj);

/* Camera */

typedef struct {
    mp_obj_base_t base;
} mp_robot_camera_obj_t;

extern mp_obj_t mp_robot_camera_init(mp_obj_t self_obj);

/* Controller */

typedef struct {
    mp_obj_base_t base;
} mp_robot_controller_obj_t;

extern mp_obj_t mp_robot_controller_init(mp_obj_t self_obj);
extern mp_obj_t mp_robot_controller_getState(mp_obj_t self_obj);

/* Display */

typedef struct {
    mp_obj_base_t base;
} mp_robot_display_obj_t;

extern mp_obj_t mp_robot_display_init(mp_obj_t self_obj);

/* IMU */

typedef struct {
    mp_obj_base_t base;
} mp_robot_imu_obj_t;

extern mp_obj_t mp_robot_imu_init(mp_obj_t self_obj);
extern mp_obj_t mp_robot_imu_getState(mp_obj_t self_obj);

/* Lidar */

typedef struct {
    mp_obj_base_t base;
} mp_robot_lidar_obj_t;

extern mp_obj_t mp_robot_lidar_init(mp_obj_t self_obj);

/* Motor */

typedef struct {
    mp_obj_base_t base;
} mp_robot_motor_obj_t;

extern mp_obj_t mp_robot_motor_init(mp_obj_t self_obj);
extern mp_obj_t mp_robot_motor_getName(mp_obj_t self_obj);
extern mp_obj_t mp_robot_motor_getSpeed(mp_obj_t self_obj);
extern mp_obj_t mp_robot_motor_setSpeed(mp_obj_t self_obj, mp_obj_t value_obj);

/* Servo */

typedef struct {
    mp_obj_base_t base;
} mp_robot_servo_obj_t;

extern mp_obj_t mp_robot_servo_init(mp_obj_t self_obj);
extern mp_obj_t mp_robot_servo_getName(mp_obj_t self_obj);
extern mp_obj_t mp_robot_servo_getAngle(mp_obj_t self_obj);
extern mp_obj_t mp_robot_servo_setAngle(mp_obj_t self_obj, mp_obj_t value_obj);

/* Settings */

typedef struct {
    mp_obj_base_t base;
} mp_robot_settings_obj_t;

extern mp_obj_t mp_robot_settings_init(mp_obj_t self_obj);

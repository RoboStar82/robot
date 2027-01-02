
#include "py/runtime.h"
#include "py/obj.h"

#include "robot_module.h"

/* delay */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_delay_obj, mp_robot_delay);

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_delayMicroseconds_obj, mp_robot_delayMicroseconds);

/* Robot */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_robot_init_obj, mp_robot_robot_init);

static const mp_rom_map_elem_t mp_robot_robot_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_robot_init_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_robot_locals_dict, mp_robot_robot_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_robot_type,
    MP_QSTR_Robot,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_robot_locals_dict);

static mp_robot_robot_obj_t mp_robot_robot_instance = {
    .base = {&mp_robot_robot_type},
};

/* Camera */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_camera_init_obj, mp_robot_camera_init);

static const mp_rom_map_elem_t mp_robot_camera_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_camera_init_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_camera_locals_dict, mp_robot_camera_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_camera_type,
    MP_QSTR_Camera,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_camera_locals_dict);

static mp_robot_camera_obj_t mp_robot_camera_instance = {
    .base = {&mp_robot_camera_type},
};

/* Controller */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_controller_init_obj, mp_robot_controller_init);
static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_controller_getState_obj, mp_robot_controller_getState);

static const mp_rom_map_elem_t mp_robot_controller_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_controller_init_obj)},
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_controller_getState_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_controller_locals_dict, mp_robot_controller_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_controller_type,
    MP_QSTR_Controller,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_controller_locals_dict);

static mp_robot_controller_obj_t mp_robot_controller_instance = {
    .base = {&mp_robot_controller_type},
};

/* Display */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_display_init_obj, mp_robot_display_init);

static const mp_rom_map_elem_t mp_robot_display_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_display_init_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_display_locals_dict, mp_robot_display_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_display_type,
    MP_QSTR_Display,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_display_locals_dict);

static mp_robot_display_obj_t mp_robot_display_instance = {
    .base = {&mp_robot_display_type},
};

/* IMU */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_imu_init_obj, mp_robot_imu_init);
static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_imu_getState_obj, mp_robot_imu_getState);

static const mp_rom_map_elem_t mp_robot_imu_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_imu_init_obj)},
    {MP_ROM_QSTR(MP_QSTR_getState), MP_ROM_PTR(&mp_robot_imu_getState_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_imu_locals_dict, mp_robot_imu_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_imu_type,
    MP_QSTR_IMU,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_imu_locals_dict);

static mp_robot_imu_obj_t mp_robot_imu_instance = {
    .base = {&mp_robot_imu_type},
};

/* Lidar */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_lidar_init_obj, mp_robot_lidar_init);

static const mp_rom_map_elem_t mp_robot_lidar_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_lidar_init_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_lidar_locals_dict, mp_robot_lidar_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_lidar_type,
    MP_QSTR_Lidar,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_lidar_locals_dict);

static mp_robot_lidar_obj_t mp_robot_lidar_instance = {
    .base = {&mp_robot_lidar_type},
};

/* Motor */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_motor_init_obj, mp_robot_motor_init);
static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_motor_getName_obj, mp_robot_motor_getName);
static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_motor_getSpeed_obj, mp_robot_motor_getSpeed);
static MP_DEFINE_CONST_FUN_OBJ_2(mp_robot_motor_setSpeed_obj, mp_robot_motor_setSpeed);

static const mp_rom_map_elem_t mp_robot_motor_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_motor_init_obj)},
    {MP_ROM_QSTR(MP_QSTR_getName), MP_ROM_PTR(&mp_robot_motor_getName_obj)},
    {MP_ROM_QSTR(MP_QSTR_getSpeed), MP_ROM_PTR(&mp_robot_motor_getSpeed_obj)},
    {MP_ROM_QSTR(MP_QSTR_setSpeed), MP_ROM_PTR(&mp_robot_motor_setSpeed_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_motor_locals_dict, mp_robot_motor_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_motor_type,
    MP_QSTR_Motor,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_motor_locals_dict);

static mp_robot_motor_obj_t mp_robot_motorLF_instance = {
    .base = {&mp_robot_motor_type},
};

static mp_robot_motor_obj_t mp_robot_motorRF_instance = {
    .base = {&mp_robot_motor_type},
};

static mp_robot_motor_obj_t mp_robot_motorLB_instance = {
    .base = {&mp_robot_motor_type},
};

static mp_robot_motor_obj_t mp_robot_motorRB_instance = {
    .base = {&mp_robot_motor_type},
};

static mp_robot_motor_obj_t mp_robot_motor5_instance = {
    .base = {&mp_robot_motor_type},
};

static mp_robot_motor_obj_t mp_robot_motor6_instance = {
    .base = {&mp_robot_motor_type},
};

static mp_robot_motor_obj_t mp_robot_motor7_instance = {
    .base = {&mp_robot_motor_type},
};

static mp_robot_motor_obj_t mp_robot_motor8_instance = {
    .base = {&mp_robot_motor_type},
};

/* Servo */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_servo_init_obj, mp_robot_servo_init);
static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_servo_getName_obj, mp_robot_servo_getName);
static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_servo_getAngle_obj, mp_robot_servo_getAngle);
static MP_DEFINE_CONST_FUN_OBJ_2(mp_robot_servo_setAngle_obj, mp_robot_servo_setAngle);

static const mp_rom_map_elem_t mp_robot_servo_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_servo_init_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_servo_locals_dict, mp_robot_servo_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_servo_type,
    MP_QSTR_Servo,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_servo_locals_dict);

static mp_robot_servo_obj_t mp_robot_servo1_instance = {
    .base = {&mp_robot_servo_type},
};

static mp_robot_servo_obj_t mp_robot_servo2_instance = {
    .base = {&mp_robot_servo_type},
};

static mp_robot_servo_obj_t mp_robot_servo3_instance = {
    .base = {&mp_robot_servo_type},
};

static mp_robot_servo_obj_t mp_robot_servo4_instance = {
    .base = {&mp_robot_servo_type},
};

static mp_robot_servo_obj_t mp_robot_servo5_instance = {
    .base = {&mp_robot_servo_type},
};

static mp_robot_servo_obj_t mp_robot_servo6_instance = {
    .base = {&mp_robot_servo_type},
};

static mp_robot_servo_obj_t mp_robot_servo7_instance = {
    .base = {&mp_robot_servo_type},
};

static mp_robot_servo_obj_t mp_robot_servo8_instance = {
    .base = {&mp_robot_servo_type},
};

/* Settings */

static MP_DEFINE_CONST_FUN_OBJ_1(mp_robot_settings_init_obj, mp_robot_settings_init);

static const mp_rom_map_elem_t mp_robot_settings_locals_dict_table[] = {
    {MP_ROM_QSTR(MP_QSTR___init__), MP_ROM_PTR(&mp_robot_settings_init_obj)},
};

static MP_DEFINE_CONST_DICT(mp_robot_settings_locals_dict, mp_robot_settings_locals_dict_table);

MP_DEFINE_CONST_OBJ_TYPE(
    mp_robot_settings_type,
    MP_QSTR_Settings,
    MP_TYPE_FLAG_NONE,
    locals_dict, &mp_robot_settings_locals_dict);

static mp_robot_settings_obj_t mp_robot_settings_instance = {
    .base = {&mp_robot_settings_type},
};

/* globals */

static const mp_rom_map_elem_t mp_robot_module_globals_table[] = {
    {MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(MP_QSTR_robot)},
    {MP_ROM_QSTR(MP_QSTR_delay), MP_ROM_PTR(&mp_robot_delay_obj)},
    {MP_ROM_QSTR(MP_QSTR_delayMicroseconds), MP_ROM_PTR(&mp_robot_delayMicroseconds_obj)},
    {MP_ROM_QSTR(MP_QSTR_camera), MP_ROM_PTR(&mp_robot_camera_instance)},
    {MP_ROM_QSTR(MP_QSTR_controller), MP_ROM_PTR(&mp_robot_controller_instance)},
    {MP_ROM_QSTR(MP_QSTR_display), MP_ROM_PTR(&mp_robot_display_instance)},
    {MP_ROM_QSTR(MP_QSTR_imu), MP_ROM_PTR(&mp_robot_imu_instance)},
    {MP_ROM_QSTR(MP_QSTR_lidar), MP_ROM_PTR(&mp_robot_lidar_instance)},
    {MP_ROM_QSTR(MP_QSTR_motorLF), MP_ROM_PTR(&mp_robot_motorLF_instance)},
    {MP_ROM_QSTR(MP_QSTR_motorRF), MP_ROM_PTR(&mp_robot_motorRF_instance)},
    {MP_ROM_QSTR(MP_QSTR_motorLB), MP_ROM_PTR(&mp_robot_motorLB_instance)},
    {MP_ROM_QSTR(MP_QSTR_motorRB), MP_ROM_PTR(&mp_robot_motorRB_instance)},
    {MP_ROM_QSTR(MP_QSTR_motor5), MP_ROM_PTR(&mp_robot_motor5_instance)},
    {MP_ROM_QSTR(MP_QSTR_motor6), MP_ROM_PTR(&mp_robot_motor6_instance)},
    {MP_ROM_QSTR(MP_QSTR_motor7), MP_ROM_PTR(&mp_robot_motor7_instance)},
    {MP_ROM_QSTR(MP_QSTR_motor8), MP_ROM_PTR(&mp_robot_motor8_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo1), MP_ROM_PTR(&mp_robot_servo1_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo2), MP_ROM_PTR(&mp_robot_servo2_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo3), MP_ROM_PTR(&mp_robot_servo3_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo4), MP_ROM_PTR(&mp_robot_servo4_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo5), MP_ROM_PTR(&mp_robot_servo5_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo6), MP_ROM_PTR(&mp_robot_servo6_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo7), MP_ROM_PTR(&mp_robot_servo7_instance)},
    {MP_ROM_QSTR(MP_QSTR_servo8), MP_ROM_PTR(&mp_robot_servo8_instance)},
    {MP_ROM_QSTR(MP_QSTR_robot), MP_ROM_PTR(&mp_robot_robot_instance)},
    {MP_ROM_QSTR(MP_QSTR_settings), MP_ROM_PTR(&mp_robot_settings_instance)},
};

static MP_DEFINE_CONST_DICT(mp_robot_module_globals, mp_robot_module_globals_table);

const mp_obj_module_t mp_robot_module = {
    .base = {&mp_type_module},
    .globals = (mp_obj_dict_t*)&mp_robot_module_globals,
};

MP_REGISTER_MODULE(MP_QSTR_robot, mp_robot_module);

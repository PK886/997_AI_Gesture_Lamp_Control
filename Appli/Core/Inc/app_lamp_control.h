/**
 ****************************************************************************************************
 * @file        app_lamp_control.h
 * @brief       Gesture command to lamp control adapter.
 ****************************************************************************************************
 */

#ifndef __APP_LAMP_CONTROL_H
#define __APP_LAMP_CONTROL_H

#include <stdint.h>
#include "app_gesture.h"

#define APP_LAMP_COUNT 2U

typedef struct {
    uint8_t active_lamp;
    uint8_t is_on[APP_LAMP_COUNT];
    uint8_t brightness[APP_LAMP_COUNT];
} app_lamp_status_t;

void app_lamp_control_init(void);
void app_lamp_control_apply(app_control_cmd_t command);
app_lamp_status_t app_lamp_control_get_status(void);

#endif

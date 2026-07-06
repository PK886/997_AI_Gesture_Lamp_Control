/**
 ****************************************************************************************************
 * @file        app_gesture.h
 * @brief       Hand gesture semantic parser.
 ****************************************************************************************************
 */

#ifndef __APP_GESTURE_H
#define __APP_GESTURE_H

#include <stdint.h>
#include "ld.h"

typedef enum {
    APP_GESTURE_NONE = 0,
    APP_GESTURE_PINCH,
    APP_GESTURE_SWIPE_LEFT,
    APP_GESTURE_SWIPE_RIGHT,
    APP_GESTURE_SWIPE_UP,
    APP_GESTURE_SWIPE_DOWN,
    APP_GESTURE_ADJUST_UP,
    APP_GESTURE_ADJUST_DOWN,
} app_gesture_type_t;

typedef enum {
    APP_CONTROL_NONE = 0,
    APP_CONTROL_SELECT,
    APP_CONTROL_RELEASE,
    APP_CONTROL_PREVIOUS,
    APP_CONTROL_NEXT,
    APP_CONTROL_SCROLL_UP,
    APP_CONTROL_SCROLL_DOWN,
    APP_CONTROL_VALUE_UP,
    APP_CONTROL_VALUE_DOWN,
} app_control_cmd_t;

typedef struct {
    app_gesture_type_t gesture;
    app_control_cmd_t command;
    uint8_t is_pinching;
    float pinch_distance;
    float motion_x;
    float motion_y;
} app_gesture_result_t;

typedef struct {
    uint8_t initialized;
    uint8_t is_pinching;
    uint32_t last_event_ms;
    uint32_t pinch_start_ms;
    ld_point_t ref_point;
    ld_point_t prev_point;
} app_gesture_state_t;

void app_gesture_init(app_gesture_state_t *state);
void app_gesture_reset(app_gesture_state_t *state);
app_gesture_result_t app_gesture_update(app_gesture_state_t *state,
                                        const ld_point_t landmarks[LD_LANDMARKS_NB],
                                        uint32_t now_ms);
const char *app_gesture_name(app_gesture_type_t gesture);
const char *app_control_cmd_name(app_control_cmd_t command);

#endif

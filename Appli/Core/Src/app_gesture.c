/**
 ****************************************************************************************************
 * @file        app_gesture.c
 * @brief       Hand landmark gesture semantic parser.
 ****************************************************************************************************
 */

#include "app_gesture.h"
#include <math.h>
#include <string.h>

#define GESTURE_EVENT_COOLDOWN_MS       350U
#define GESTURE_PINCH_HOLD_MS           140U
#define GESTURE_MIN_PALM_SCALE          20.0f
#define GESTURE_PINCH_ON_RATIO          0.42f
#define GESTURE_PINCH_OFF_RATIO         0.60f
#define GESTURE_SWIPE_RATIO             0.85f
#define GESTURE_ADJUST_RATIO            0.65f

static float app_gesture_distance(ld_point_t a, ld_point_t b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    return sqrtf(dx * dx + dy * dy);
}

static ld_point_t app_gesture_control_point(const ld_point_t landmarks[LD_LANDMARKS_NB])
{
    ld_point_t point;

    point.x = (landmarks[4].x + landmarks[8].x) * 0.5f;
    point.y = (landmarks[4].y + landmarks[8].y) * 0.5f;

    return point;
}

static float app_gesture_palm_scale(const ld_point_t landmarks[LD_LANDMARKS_NB])
{
    float scale = app_gesture_distance(landmarks[0], landmarks[9]);

    if (scale < GESTURE_MIN_PALM_SCALE)
    {
        scale = GESTURE_MIN_PALM_SCALE;
    }

    return scale;
}

void app_gesture_init(app_gesture_state_t *state)
{
    memset(state, 0, sizeof(*state));
}

void app_gesture_reset(app_gesture_state_t *state)
{
    state->initialized = 0;
    state->is_pinching = 0;
    state->pinch_start_ms = 0;
}

app_gesture_result_t app_gesture_update(app_gesture_state_t *state,
                                        const ld_point_t landmarks[LD_LANDMARKS_NB],
                                        uint32_t now_ms)
{
    app_gesture_result_t result;
    ld_point_t point = app_gesture_control_point(landmarks);
    float palm_scale = app_gesture_palm_scale(landmarks);
    float pinch_distance = app_gesture_distance(landmarks[4], landmarks[8]);
    float pinch_on = GESTURE_PINCH_ON_RATIO * palm_scale;
    float pinch_off = GESTURE_PINCH_OFF_RATIO * palm_scale;
    float dx;
    float dy;
    uint8_t can_emit;

    memset(&result, 0, sizeof(result));
    result.pinch_distance = pinch_distance;

    if (state->initialized == 0)
    {
        state->initialized = 1;
        state->ref_point = point;
        state->prev_point = point;
    }

    if (state->is_pinching == 0)
    {
        if (pinch_distance < pinch_on)
        {
            state->is_pinching = 1;
            state->pinch_start_ms = now_ms;
            state->ref_point = point;
            result.gesture = APP_GESTURE_PINCH;
            result.command = APP_CONTROL_SELECT;
        }
    }
    else if (pinch_distance > pinch_off)
    {
        state->is_pinching = 0;
        state->ref_point = point;
        result.command = APP_CONTROL_RELEASE;
    }

    dx = point.x - state->ref_point.x;
    dy = point.y - state->ref_point.y;
    result.motion_x = dx;
    result.motion_y = dy;
    result.is_pinching = state->is_pinching;

    can_emit = (uint8_t)((now_ms - state->last_event_ms) > GESTURE_EVENT_COOLDOWN_MS);

    if ((state->is_pinching != 0) &&
        ((now_ms - state->pinch_start_ms) > GESTURE_PINCH_HOLD_MS) &&
        (can_emit != 0))
    {
        if (dy < -GESTURE_ADJUST_RATIO * palm_scale)
        {
            result.gesture = APP_GESTURE_ADJUST_UP;
            result.command = APP_CONTROL_VALUE_UP;
            state->ref_point = point;
            state->last_event_ms = now_ms;
        }
        else if (dy > GESTURE_ADJUST_RATIO * palm_scale)
        {
            result.gesture = APP_GESTURE_ADJUST_DOWN;
            result.command = APP_CONTROL_VALUE_DOWN;
            state->ref_point = point;
            state->last_event_ms = now_ms;
        }
    }
    else if ((state->is_pinching == 0) && (can_emit != 0))
    {
        if (dx > GESTURE_SWIPE_RATIO * palm_scale)
        {
            result.gesture = APP_GESTURE_SWIPE_RIGHT;
            result.command = APP_CONTROL_NEXT;
            state->ref_point = point;
            state->last_event_ms = now_ms;
        }
        else if (dx < -GESTURE_SWIPE_RATIO * palm_scale)
        {
            result.gesture = APP_GESTURE_SWIPE_LEFT;
            result.command = APP_CONTROL_PREVIOUS;
            state->ref_point = point;
            state->last_event_ms = now_ms;
        }
        else if (dy < -GESTURE_SWIPE_RATIO * palm_scale)
        {
            result.gesture = APP_GESTURE_SWIPE_UP;
            result.command = APP_CONTROL_SCROLL_UP;
            state->ref_point = point;
            state->last_event_ms = now_ms;
        }
        else if (dy > GESTURE_SWIPE_RATIO * palm_scale)
        {
            result.gesture = APP_GESTURE_SWIPE_DOWN;
            result.command = APP_CONTROL_SCROLL_DOWN;
            state->ref_point = point;
            state->last_event_ms = now_ms;
        }
    }

    state->prev_point = point;

    return result;
}

const char *app_gesture_name(app_gesture_type_t gesture)
{
    switch (gesture)
    {
    case APP_GESTURE_PINCH:
        return "Pinch";
    case APP_GESTURE_SWIPE_LEFT:
        return "Swipe L";
    case APP_GESTURE_SWIPE_RIGHT:
        return "Swipe R";
    case APP_GESTURE_SWIPE_UP:
        return "Swipe U";
    case APP_GESTURE_SWIPE_DOWN:
        return "Swipe D";
    case APP_GESTURE_ADJUST_UP:
        return "Adjust +";
    case APP_GESTURE_ADJUST_DOWN:
        return "Adjust -";
    default:
        return "None";
    }
}

const char *app_control_cmd_name(app_control_cmd_t command)
{
    switch (command)
    {
    case APP_CONTROL_SELECT:
        return "Select";
    case APP_CONTROL_RELEASE:
        return "Release";
    case APP_CONTROL_PREVIOUS:
        return "Previous";
    case APP_CONTROL_NEXT:
        return "Next";
    case APP_CONTROL_SCROLL_UP:
        return "Scroll Up";
    case APP_CONTROL_SCROLL_DOWN:
        return "Scroll Down";
    case APP_CONTROL_VALUE_UP:
        return "Value +";
    case APP_CONTROL_VALUE_DOWN:
        return "Value -";
    default:
        return "Idle";
    }
}

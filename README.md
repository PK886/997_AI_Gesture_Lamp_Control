# STM32N6 Gesture Lamp Control

This project extends the STM32N6 hand-landmark AI demo into an end-side gesture lamp-control application.

The base vision pipeline performs camera capture, palm detection, hand landmark inference, and LCD overlay rendering on an ALIENTEK STM32N647 development board. This fork adds an application-layer semantic parser that maps 21 hand landmarks into gesture events, then applies those commands to the board LEDs as a lamp-control demo.

## Features

- Runs on the STM32N647 visual AI inference pipeline.
- Uses the existing palm detection and hand landmark models.
- Parses 21 hand landmarks into gesture semantics.
- Recognizes pinch, release, horizontal swipe, vertical swipe, and pinch-drag adjustment.
- Converts gestures into control commands such as select, previous, next, scroll, and value adjustment.
- Maps gesture commands to LED0/LED1 lamp control.
- Displays the current gesture and command on the LCD overlay.
- Displays active lamp, on/off state, and brightness level on the LCD overlay.

## Gesture Module

The main custom logic is in:

- `Appli/Core/Inc/app_gesture.h`
- `Appli/Core/Src/app_gesture.c`

The parser receives decoded screen-space landmarks from `app.c` and emits:

- `APP_CONTROL_SELECT`
- `APP_CONTROL_RELEASE`
- `APP_CONTROL_PREVIOUS`
- `APP_CONTROL_NEXT`
- `APP_CONTROL_SCROLL_UP`
- `APP_CONTROL_SCROLL_DOWN`
- `APP_CONTROL_VALUE_UP`
- `APP_CONTROL_VALUE_DOWN`

Common tuning parameters are in `app_gesture.c`:

```c
#define GESTURE_PINCH_ON_RATIO
#define GESTURE_PINCH_OFF_RATIO
#define GESTURE_SWIPE_RATIO
#define GESTURE_ADJUST_RATIO
#define GESTURE_EVENT_COOLDOWN_MS
```

## Hardware

- ALIENTEK STM32N647 development board
- STM32N6 MCU
- IMX335 camera module
- LCD connected as supported by the original demo
- ST-LINK or equivalent debug/programming connection

## Lamp Control

The lamp-control adapter is in:

- `Appli/Core/Inc/app_lamp_control.h`
- `Appli/Core/Src/app_lamp_control.c`

The first hardware target is the board LED pair:

- LED0: `GPIOG`, `GPIO_PIN_10`
- LED1: `GPIOE`, `GPIO_PIN_10`

The board LEDs are active-low in the ALIENTEK BSP: driving the pin low turns the LED on.

Default command mapping:

| Gesture command | Lamp action |
| --- | --- |
| `APP_CONTROL_SELECT` | Toggle current lamp on/off |
| `APP_CONTROL_PREVIOUS` | Select previous lamp |
| `APP_CONTROL_NEXT` | Select next lamp |
| `APP_CONTROL_VALUE_UP` / `APP_CONTROL_SCROLL_UP` | Increase brightness level |
| `APP_CONTROL_VALUE_DOWN` / `APP_CONTROL_SCROLL_DOWN` | Decrease brightness level |

The current brightness value is a logical level for the LED demo. For a real external lamp, connect this layer to a PWM output, MOSFET driver, relay module, or isolated SSR depending on the lamp type.

## Build

Import the CubeIDE project from:

```text
STM32CubeIDE
```

The application project is:

```text
997_AI_Gesture_Lamp_Control_Appli
```

The FSBL project is:

```text
997_AI_Gesture_Lamp_Control_FSBL
```

Build the `Appli` project after importing.

The source code in this project differs from the copied base demo, so rebuild `Appli` before flashing. The build post-step regenerates:

```text
Binary/appli.hex
```

## Flashing

Use STM32CubeProgrammer and the external loader for the board flash. Program the generated or provided images in this order:

1. `Binary/fsbl.hex`
2. `Binary/appli.hex` generated after rebuilding `Appli`
3. `Binary/network-data.hex`

Then reset or power-cycle the board.

## Third-Party Code And Models

This repository is based on STM32N6/ALIENTEK demo material and includes third-party source, middleware references, model artifacts, and generated code. See `NOTICE.md` for licensing and attribution notes. Preserve all original copyright headers when redistributing or modifying the project.

## License

New code added for the gesture parser is released under the MIT License. Third-party files remain under their original licenses and terms.

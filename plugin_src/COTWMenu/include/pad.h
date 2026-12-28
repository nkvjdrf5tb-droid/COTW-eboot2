#pragma once
#include <stdint.h>
typedef enum {
    SCE_PAD_BUTTON_L3 = 0x00000002,
    SCE_PAD_BUTTON_R3 = 0x00000004,
    SCE_PAD_BUTTON_OPTIONS = 0x00000008,
    SCE_PAD_BUTTON_UP = 0x00000010,
    SCE_PAD_BUTTON_RIGHT = 0x00000020,
    SCE_PAD_BUTTON_DOWN = 0x00000040,
    SCE_PAD_BUTTON_LEFT = 0x00000080,
    SCE_PAD_BUTTON_L2 = 0x00000100,
    SCE_PAD_BUTTON_R2 = 0x00000200,
    SCE_PAD_BUTTON_L1 = 0x00000400,
    SCE_PAD_BUTTON_R1 = 0x00000800,
    SCE_PAD_BUTTON_TRIANGLE = 0x00001000,
    SCE_PAD_BUTTON_CIRCLE = 0x00002000,
    SCE_PAD_BUTTON_CROSS = 0x00004000,
    SCE_PAD_BUTTON_SQUARE = 0x00008000,
    SCE_PAD_BUTTON_TOUCH_PAD = 0x00100000
} ScePadButtonDataOffset;
typedef struct { uint8_t x, y; } ScePadAnalogStick;
typedef struct { uint8_t l2, r2, padding[2]; } ScePadAnalogButtons;
typedef struct {
    uint32_t buttons;
    ScePadAnalogStick leftStick, rightStick;
    ScePadAnalogButtons analogButtons;
    uint8_t reserved[100];
} ScePadData;
int scePadRead(int32_t handle, ScePadData* data, int32_t count);

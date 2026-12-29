// The pad, the touch screen and the gyroscope (docs/ocarina.md, docs/motion.md).
#ifndef MM3D_Z3DINPUT_H
#define MM3D_Z3DINPUT_H

#include "types.h"

// Input.buttonsHeld: the HID module's debug bit, which no 3DS button sets.
#define PAD_DEBUG 0x1000
// The item buttons the pad has, and with them the ocarina's five notes from low to high: L, R, Y,
// X, A (docs/ocarina.md).
#define PAD_A 0x1
// The 3DS HID pad's B, Start (the notebook's back and close, docs/ui.md).
#define PAD_B 0x2
#define PAD_SELECT 0x4
#define PAD_START 0x8
#define PAD_R 0x100
#define PAD_L 0x200
#define PAD_X 0x400
#define PAD_Y 0x800
// The item screens' cursor moves on the D-pad's or the Circle Pad's direction, each in
// buttonsPressed or buttonsPressed2 (ItemScreen's browsing update 0x5C1498).
#define PAD_MENU_UP 0x40000040
#define PAD_MENU_DOWN 0x80000080
#define PAD_MENU_LEFT 0x20000020
#define PAD_MENU_RIGHT 0x10000010
// gTouchButtonsHeld and gTouchButtonsPressed: the main touch screen's item buttons.
#define TOUCH_BUTTON_I 0x1
#define TOUCH_BUTTON_II 0x2
#define TOUCH_BUTTON_OCARINA 0x8

// The game state's pad input (GameState.input, play + 0x28; Play_Main keeps these 0x6C bytes aside around Play_Draw,
// docs/ui.md); mm's Input, as far as known.
typedef struct Input {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ uint32_t buttonsHeld;     // pad bits; bit 12 passes through from the pad
    /* 0x0C */ uint32_t buttonsPressed;  // pressed this frame; bit 3 is Start
    /* 0x10 */ uint32_t buttonsReleased; // let go this frame
    /* 0x14 */ char unk_14[0x50];
    /* 0x64 */ uint32_t buttonsPressed2; // the notebook's list reads it ORed with buttonsPressed (docs/ui.md)
    /* 0x68 */ char unk_68[0x4];
} Input; // size = 0x6C

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/controller.h and include/z64game.h.
#define CHECK_BTN_ALL(state, combo) (~((state) | ~(combo)) == 0)
#define CHECK_BTN_ANY(state, combo) (((state) & (combo)) != 0)
#define CONTROLLER1(gameState) (&(gameState)->input[0])

// The game's view of the gyroscope (docs/motion.md). Angles are degrees since the last reset.
typedef struct MotionState {
    /* 0x00 */ void* reader; // the SDK's GyroscopeReader, GYRO_READER_*
    /* 0x04 */ float pitch;
    /* 0x08 */ float yaw;
    /* 0x0C */ float roll;         // always 0
    /* 0x10 */ float direction[3]; // pitch, yaw, roll of the reader's direction matrix
    /* 0x1C */ float unwrapped[3];
    /* 0x28 */ float previous[3];
    /* 0x34 */ float reference[3];
    /* 0x40 */ float yawScale;    // 2.1: view degrees per degree of the 3DS
    /* 0x44 */ float pitchScale;  // 1.46
    /* 0x48 */ uint8_t reset;     // asks Motion_Update for a new reference
    /* 0x49 */ uint8_t resetDone; // for the frame the reference was taken
    /* 0x4A */ uint8_t valid;
} MotionState; // size = 0x4C

// MotionState.reader. Speeds are in units of 360 degrees a second.
#define GYRO_READER_SPEED 0x7E0         // float[3]
#define GYRO_READER_ANGLE 0x7EC         // float[3], turns
#define GYRO_READER_DIRECTION 0x7F8     // float[9], rows are the 3DS's axes
#define GYRO_READER_ZERO_PLAY_ON 0x854  // u8
#define GYRO_READER_ZERO_DRIFT_ON 0x855 // u8
#define GYRO_READER_REVISE_ON 0x856     // u8: the accelerometer pulls the direction toward gravity
#define GYRO_READER_ZERO_PLAY 0x858     // float
#define GYRO_READER_DRIFT_RADIUS 0x85C  // float: samples this near the newest are averaged with it; negative, none is
#define GYRO_READER_SCALE 0x888         // double[3]: the HID sample times this, rounded, is the reader's raw unit
#define GYRO_READER_DRIFT_BIAS 0x8A0    // float[3], raw units

#ifdef __cplusplus
extern "C" {
#endif
MotionState* Motion_Get(void);           // 0x1F57B8: gMotionState (0x006B1DF8), its function-local static
void Motion_Reset(MotionState* motion);  // 0x228C4C
void Motion_Update(MotionState* motion); // 0x219400
#ifdef __cplusplus
}
#endif

// The game's stylus read (Input_ReadTouch): it calls the SDK's touch panel reader (0x122650) at
// INPUT_READ_TOUCH_CALL into a TouchPanelStatus and keeps it in its input at +0x14.
typedef struct TouchPanelStatus {
    /* 0x0 */ uint16_t x; // the touch screen's pixel, 0 to 319
    /* 0x2 */ uint16_t y;
    /* 0x4 */ uint8_t touched;
    /* 0x5 */ char unk_5[0x3];
} TouchPanelStatus; // size = 0x8

// The touch part of the input, kept by Input_ReadTouch. The masks have bit 0 for the stylus.
typedef struct TouchInput {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ void* reader; // the SDK's TouchPanelReader
    /* 0x14 */ TouchPanelStatus status;
    /* 0x1C */ uint16_t held;
    /* 0x1E */ uint16_t pressed;
    /* 0x20 */ uint16_t released;
    /* 0x22 */ uint16_t holdTimer;   // reads held for, up to 12
    /* 0x24 */ uint16_t repeatTimer; // then counts the 3 reads between repeats
    /* 0x26 */ uint16_t repeat;      // pressed, then held again at each repeat
} TouchInput;                        // size = 0x28
#define INPUT_READ_TOUCH_CALL 0x14
#ifdef __cplusplus
extern "C" {
#endif
// One load each, so armlink's --inline put the load at every call (symbols/removed.csv).
uint16_t TouchInput_GetHeld(const TouchInput* self);
uint16_t TouchInput_GetPressed(const TouchInput* self);
uint16_t TouchInput_GetReleased(const TouchInput* self);
#ifdef __cplusplus
}
#endif
// Pad buttons ORed into the next pad update's held word, then cleared (docs/ocarina.md).
extern uint32_t gPadInjected; // 0x0072A0DC
// The touch item buttons as the pad update leaves them: held, and pressed this frame.
extern uint8_t gTouchButtonsHeld;    // 0x0072A0ED
extern uint8_t gTouchButtonsPressed; // 0x0072A0EE

#endif

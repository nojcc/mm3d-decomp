// Scene transitions' instances (z_fbdemo_*.cpp, src/game/fbdemos/). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64transition.h, as far as it is used; TransitionFade is in z3Dplay.h with the TransitionContext.
#ifndef MM3D_Z3DTRANSITION_H
#define MM3D_Z3DTRANSITION_H

#include "types.h"

// A setType argument with this bit sets the instance's parameters instead of its direction.
#define TC_SET_PARAMS (1 << 7)

typedef enum {
    /* 1 */ TRANS_INSTANCE_TYPE_FILL_OUT = 1,
    /* 2 */ TRANS_INSTANCE_TYPE_FILL_IN
} TransitionInstanceType;

#define TRANS_INSTANCE_TYPE_FADE_FLASH 3

#define FBDEMO_CIRCLE_GET_MASK_TYPE(type) ((type) & 1)

typedef struct TransitionCircle {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ f32 referenceRadius; // Reference for where to transition to
    /* 0x08 */ f32 stepValue;       // How fast the Transition is
    /* 0x0C */ f32 startingRadius;  // Radius value where transition will begin
    /* 0x10 */ f32 targetRadius;    // Final radius of transition circle
    /* 0x14 */ u8 direction;        // Direction the circle is transitioning ( In / Out )
    /* 0x15 */ u8 maskType;         // Positive / Negative mask type. Value of 0 will create a black circle
    /* 0x16 */ u8 isDone;           // Signals when Transition is done updating
} TransitionCircle;                 // size = 0x17 (at least)

#endif

/* armcc 5.04 b82 matched TU. */
/* The classes at vtables 0x63B3A8 and 0x63B3BC (include/grezzo/class_0063b3a8.h): the destructor
 * and slot 2 of each, and of the classes at 0x63B430, 0x63B480 and 0x63B494. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b3a8.h"

Unk63B3A8::~Unk63B3A8() {
}

void Unk63B3A8::vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t) {
    s32 index = t * 96.0f;

    if (index > 96) {
        index = 96;
    } else if (index < 0) {
        index = 0;
    }
    *out = D_00631334[index];
}

Unk63B3BC::~Unk63B3BC() {
}

void Unk63B3BC::vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t) {
    s32 index = t * 111.0f;

    if (index > 111) {
        index = 111;
    } else if (index < 0) {
        index = 0;
    }
    *out = D_00630ED4[index];
}

Unk63B430::~Unk63B430() {
}

void Unk63B430::vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t) {
    s32 index = (2.0f - t) * t * 121.0f;

    if (index > 121) {
        index = 121;
    } else if (index < 0) {
        index = 0;
    }
    *out = D_006316FE[index];
}

Unk63B480::~Unk63B480() {
}

void Unk63B480::vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t) {
    s32 index = (2.0f - t) * t * 92.0f;

    if (index > 92) {
        index = 92;
    } else if (index < 0) {
        index = 0;
    }
    *out = D_00631BC2[index];
}

Unk63B494::~Unk63B494() {
}

void Unk63B494::vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t) {
    s32 index = (2.0f - t) * t * 92.0f;

    if (index > 92) {
        index = 92;
    } else if (index < 0) {
        index = 0;
    }
    *out = D_00631F64[index];
}

// The lighter skeleton classes, whose vtable address points are 0x63A3B8 (header at 0x63A3B0) and 0x63A514 (header at
// 0x63A50C). The bees, the treasure chest's light and about forty more functions animate through one instead of a
// SkelAnime (include/z3Dactor.h): it takes an animation by its index in the object's
// archive, and keeps its joints as matrices. The names are SkelAnime's where the same thing is done with the field.
// No assert string names the classes.
#ifndef MM3D_CLASS_0063A3B8_H
#define MM3D_CLASS_0063A3B8_H

#include "grezzo/class_0063a9a4.h"

// The constructor (0x5A9478) also clears limbCallback's fields; actors build one in place (0x3C5CE8).
struct Unk63A3B8 {
    Unk63A3B8();             // 0x5A9478
    virtual ~Unk63A3B8();    // [0] and [1] 0
    virtual void vfunc_08(); // [2] 0x5A89A4: clears the fields, as the constructor does
    virtual void vfunc_0C(struct PlayState* play, struct Actor* actor, s32 cmbIndex, s32 animation,
                          Unk63A9A4Joint* jointTable, Unk63A9A4Joint* morphTable,
                          s32 arg6); // [3] 0x5A88B4: slot 5 with the object's archive, its CMB and actor->unk_17C
    virtual void vfunc_10(struct PlayState* play, struct Actor* actor, void* cmb, void* arg3, s32 animation,
                          Unk63A9A4Joint* jointTable, Unk63A9A4Joint* morphTable,
                          s32 arg7); // [4] 0x5A8828: slot 5 with the object's archive
    virtual void vfunc_14(struct PlayState* play, struct Actor* actor, struct ZARInfo* zarInfo, void* cmb, void* arg4,
                          s32 animation, Unk63A9A4Joint* jointTable, Unk63A9A4Joint* morphTable,
                          s32 arg8); // [5] 0x5A86C4: makes the model and starts the animation; arg8 is not read
    virtual void vfunc_18();         // [6] 0x5A9430 (FUN_005a9430): frees the model

    /* 0x04 */ struct ZARInfo* zarInfo;
    /* 0x08 */ struct ZARInfo* animZarInfo; // the archive the animations come from: slot 5 stores the same one
    /* 0x0C */ struct Model* model;
    /* 0x10 */ Unk63A9A4Joint* jointTable; // Unk63A9A4Joints::joints: limbCallback is given this object as its joints
    /* 0x14 */ Unk63A9A4Joint* morphTable; // what a morph starts from
    /* 0x18 */ Unk63A9A4* limbCallbackPtr; // &limbCallback once the model is made
    /* 0x1C */ Unk63A9A4 limbCallback;
    /* 0x34 */ u32 limbCount;
    /* 0x38 */ s32 animation;  // the index
    /* 0x3C */ f32 startFrame; // the partial loops wrap to it; 0x5A901C takes the old playSpeed off the one it is given
    /* 0x40 */ f32 endFrame;   // the update stops or wraps here
    /* 0x44 */ f32 playSpeed;  // the update adds 2 * playSpeed * unk_4C to curFrame
    /* 0x48 */ f32 curFrame;
    /* 0x4C */ f32 unk_4C;      // 0.5f; the update also takes 2 * morphRate * unk_4C off morphWeight
    /* 0x50 */ f32 morphWeight; // 1 when a morph starts
    /* 0x54 */ f32 morphRate;   // 1 / morphFrames
    /* 0x58 */ u8 mode;         // ANIMMODE_*
    /* 0x59 */ u8 unk_59;       // the limb that 0x5A89FC always poses with flags 7
    /* 0x5A */ u8 unk_5A;       // 1; a morph poses its first frame at once if it is 0
    /* 0x5B */ u8 unk_5B;       // 1; if it is 0, 0x5A89FC poses every limb so
    /* 0x5C */ u8 unk_5C;       // the update rounds the frame to a whole one if it is 1
}; // size = 0x60 with its padding

extern "C" {
// Animation_Change by index: the five floats as FUN_005a9350 takes them (functions.h).
void FUN_005a901c(Unk63A3B8* skelAnime, s32 animation, f32 loopStart, f32 endFrame, f32 startFrame, f32 playSpeed,
                  f32 morphFrames);                                                            // 0x5A901C
void FUN_005a89fc(Unk63A3B8* skelAnime, Unk63A9A4Joint* jointTable, s32 animation, f32 frame); // 0x5A89FC: the pose
void FUN_005a8d70(Unk63A3B8* skelAnime, Unk63A9A4Joint* jointTable, Unk63A9A4Joint* morphTable,
                  u32 limbCount); // 0x5A8D70: the morph
}

// Slot 2 (0x5B62BC) constructs the object again and clears unk_5D; its change of animation is 0x5B62E8.
struct Unk63A514 : Unk63A3B8 {
    void vfunc_08(); // [2] 0x5B62BC
    void vfunc_18(); // [6] 0x5B63EC: the base's

    /* 0x5D */ u8 unk_5D; // the change of animation's mode argument
}; // size = 0x60: the actor 0x47368C initialises has one at 0x20C and its next field at 0x26C

#endif

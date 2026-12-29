// The skeletons' limb callback objects. The class at 0x63BDE4 (header at 0x63BDDC) is their base: four slots, the
// first, third and fourth empty. The class at 0x63A7D4 (header at 0x63A7CC) is the one a SkelAnime holds at +0x0C (the
// SkelAnime constructor at 0x5A476C builds it in place): it runs the skeleton's limb callbacks with the actor and
// argument it keeps. The class at 0x63A7B8 (header at 0x63A7B0) is the player's: 0x1F5C78 and 0x3A8A3C build it. No
// assert string names them.
#ifndef MM3D_CLASS_0063A7D4_H
#define MM3D_CLASS_0063A7D4_H

#include "global.h"

struct Player;

// A limb callback that returns a value (slot 0 keeps unk_10's); the others are SkelAnimePostLimbDrawMtx.
typedef s32 (*SkelLimbCallback)(void* arg, s32 limbIndex, MtxF* mtx, struct Actor* actor);

// Slot 0 takes a third argument, a position the class at 0x63A9A4 fills from its joints; the others ignore it.
struct Unk63BDE4 {
    virtual void vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos); // [0] 0x5EBA4C: empty
    virtual void vfunc_04();                                     // [1] 0x5EB818
    virtual void vfunc_08(s32 limbIndex, MtxF* mtx);             // [2] 0x5EBA50: empty
    virtual void vfunc_0C();                                     // [3] 0x5EBA54: empty
};

struct Unk63A7D4 : Unk63BDE4 {
    void vfunc_00(s32 limbIndex, MtxF* mtx,
                  Vec3f* pos); // [0] 0x5BFBA4: the limb's matrix from the model's slot 9, then unk_10
    void vfunc_08(s32 limbIndex,
                  MtxF* mtx); // [2] 0x5BFC10: the second callback unless the first said stop, then the third

    /* 0x04 */ struct Actor* actor;
    /* 0x08 */ void* arg;
    /* 0x0C */ void* model; // slot 0 (0x5BFBA4) takes the limbs' matrices from it through its slot 9
    /* 0x10 */ SkelLimbCallback unk_10;
    /* 0x14 */ SkelAnimePostLimbDrawMtx unk_14;
    /* 0x18 */ SkelAnimePostLimbDrawMtx unk_18;
    /* 0x1C */ s32 unk_1C; // what slot 0 got back from unk_10; slot 2 skips unk_14 unless it is 0
};

struct Unk63A7B8 : Unk63BDE4 {
    void vfunc_00(s32 limbIndex, MtxF* mtx,
                  Vec3f* pos); // [0] 0x5BFA6C: the limb's matrix from the player's joint table, then unk_10
    void vfunc_08(s32 limbIndex, MtxF* mtx); // [2] 0x5BFAC0: the limb's body part position, then unk_18

    /* 0x04 */ struct Player* player;
    /* 0x08 */ void* arg;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ SkelLimbCallback unk_10;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ SkelAnimePostLimbDrawMtx unk_18;
    /* 0x1C */ s32 unk_1C; // EnTest3_Init's value-initialization zeroes it with the rest
};

// The player's limb to body part table, one row per Player::unk_12051 (-1: none); 0x5BFAC0 reads it.
extern s32 D_0068EE68[][28];

#endif

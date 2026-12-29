// The player's skeleton (Player.skelAnime at +0x334): a SkelAnime followed by a pointer back to its player, at
// Player +0x3C0. FUN_0022dd70 and FUN_00223a44 read it there. Its class name is not known. Its vtable address point is
// 0x63A4D8; the slots not listed are SkelAnime's.
#ifndef MM3D_GREZZO_PLAYER_SKEL_ANIME_H
#define MM3D_GREZZO_PLAYER_SKEL_ANIME_H

#include "global.h"

struct PlayerSkelAnime : SkelAnime {
    PlayerSkelAnime();                                                        // 0x223D74
    virtual void vfunc_14();                                                  // [5] 0x1FD144
    virtual struct CsabResource* vfunc_18(struct AnimationHeader* animation); // [6] 0x21B430
    virtual void vfunc_1C(struct PlayState* play, struct AnimationHeader* animation, uint8_t mode, float playSpeed,
                          float startFrame, float endFrame, float morphFrames);                    // [7] 0x22D3B4
    virtual int32_t vfunc_20(struct PlayState* play);                                              // [8] 0x229154
    virtual void vfunc_30(struct AnimationHeader* animation, uint8_t limbCount, SkelJoint* table); // [12] 0x223A44

    /* 0x8C */ Player* player;
    /* 0x90 */ SkelJoint* unk_90; // slot 10 (0x5B62B4) returns it
    /* 0x94 */ u32 unk_94;        // what FUN_0022dd70 gives for the animation last started; the top bit is tested
    /* 0x98 */ u8 unk_98;         // 1 when a morph goes from an animation with that bit to one without
    /* 0x9C */ u32 unk_9C;
};

// The player's animation tables, indexed by animation id: the default, one for each Player.unk_12051 from 1 to 5, and
// one for the Giant's Mask.
extern u32 D_00650328[]; // default (unk_12051 0 or 6 and up)
extern u32 D_00651064[]; // unk_12051 4
extern u32 D_00651DA0[]; // unk_12051 3
extern u32 D_00652ADC[]; // unk_12051 1
extern u32 D_00653818[]; // unk_12051 2
extern u32 D_00654554[]; // unk_12051 5
extern u32 D_00655290[]; // PLAYER_MASK_GIANT

extern "C" u32 FUN_0022dd70(PlayerSkelAnime* skelAnime, u32 animId); // 0x22DD70
// FUN_0022dd70 of the skeleton's playing animation.
extern "C" u32 FUN_0022dd68(PlayerSkelAnime* skelAnime); // 0x22DD68

#endif

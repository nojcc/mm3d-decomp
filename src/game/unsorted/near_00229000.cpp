/* armcc 5.04 b82 matched TU. */
/* Small functions from the resource code around 0x229000. No assert string names the file, so the
 * name is a placeholder, and each function is FUN_ until a caller or a table names it. */
#include "global.h"

extern "C" {

void FUN_00229888(void) {
}

float FUN_0022a38c(char* self) {
    return *(s16*)(self + 0x28);
}

float FUN_0022a39c(char* self) {
    return *(s16*)(self + 0x26);
}

// mm's Player_CheckHostileLockOn.
uint32_t FUN_0022af58(Player* self) {
    return self->stateFlags3 & PLAYER_STATE3_HOSTILE_LOCK_ON;
}

// mm's Player_FriendlyLockOnOrParallel.
s32 FUN_0022b62c(Player* self) {
    return self->stateFlags1 &
           (PLAYER_STATE1_FRIENDLY_ACTOR_FOCUS | PLAYER_STATE1_PARALLEL | PLAYER_STATE1_LOCK_ON_FORCED_TO_RELEASE);
}

extern uint8_t D_00775354[];

void FUN_0022af3c(uint32_t index) {
    D_00775354[gItemSlots[index]] = index;
}

void FUN_0022ed3c(void);

void FUN_0022a96c(PlayState* play, Player* self) {
    FUN_001d2ec8(play, self, (void*)FUN_0022ed3c, 0);
}

f32 FUN_0022dd30(SkelAnime* skelAnime, f32 frame) {
    return skelAnime->unk_3C.curFrame - frame;
}

u32 FUN_0022ccbc(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId) {
    return (SurfaceType_GetData(colCtx, poly, bgId, 1) >> 17) & 1;
}

struct FUN_0022d6e4_Slot {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
};

struct FUN_0022d6e4_Holder {
    /* 0x00 */ char pad[0x94];
    /* 0x94 */ FUN_0022d6e4_Slot* obj;
};

void FUN_0022d6e4(FUN_0022d6e4_Holder* self) {
    if (self->obj != NULL) {
        self->obj->vfunc_1C();
    }
}
}

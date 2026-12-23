/* armcc 5.04 b82 matched TU. */
/* FUN_00510cc4 (0x510CC4): sets its skeleton up once its object is loaded. FUN_00515828 (0x515828): sets its
 * skeleton up once its object is loaded. Written from the game's code. */
#include "global.h"

struct Unk510CC4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ZARInfo* zarInfo;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char jointTable[0x514];
    /* 0x79C */ char morphTable[0x514];
    /* 0xCB0 */ char unk_CB0[0x254];
    /* 0xF04 */ s8 newObjectSlot;
};

struct Unk515828 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ZARInfo* zarInfo;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char jointTable[0x514];
    /* 0x79C */ char morphTable[0x514];
    /* 0xCB0 */ char unk_CB0[0x254];
    /* 0xF04 */ s8 newObjectSlot;
};

extern "C" {

void FUN_00510cc4(Actor* thisx, PlayState* play) {
    Unk510CC4* self = (Unk510CC4*)thisx;

    if (Object_IsLoaded(&play->objectCtx, self->newObjectSlot)) {
        thisx->objectSlot = self->newObjectSlot;
        Actor_SetObjectDependency(play, thisx);
        thisx->update = FUN_004e2bf0;
        thisx->draw = (ActorFunc)FUN_004e2980;
        self->zarInfo = Actor_GetObjectZARInfo(thisx, play);
        FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 1, 1), thisx->unk_17C,
                     (struct AnimationHeader*)-1, (SkelJoint*)self->jointTable, (SkelJoint*)self->morphTable, 10);
        FUN_00512ba4(&self->skelAnime, 1);
    }
}

void FUN_00515828(Actor* thisx, PlayState* play) {
    Unk515828* self = (Unk515828*)thisx;

    if (Object_IsLoaded(&play->objectCtx, self->newObjectSlot)) {
        thisx->objectSlot = self->newObjectSlot;
        Actor_SetObjectDependency(play, thisx);
        thisx->update = FUN_00506804;
        thisx->draw = FUN_005067d8;
        self->zarInfo = Actor_GetObjectZARInfo(thisx, play);
        FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 1, 1), thisx->unk_17C,
                     (struct AnimationHeader*)-1, (SkelJoint*)self->jointTable, (SkelJoint*)self->morphTable, 10);
        FUN_00512ba4(&self->skelAnime, 3);
    }
}
}

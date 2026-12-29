/* armcc 5.04 b82 matched TU. */
/* FUN_0026f51c (0x26F51C): sets the logo's first material animation, then stops it at its start, plays it from its
 * start or plays it from its frame count. EnMag_Update calls it with 0 and 1 (0x39F374, 0x39F3D4); mm has no
 * counterpart. The archive is looked up before unk_220 is read (0x26F524 to 0x26F558). Written from the game's code. */
#include "game/actors/En_Mag/z_en_mag.h"

extern "C" {

void FUN_0026f51c(EnMag* self, PlayState* play, s32 arg2) {
    ZARInfo* zarInfo = Actor_GetObjectZARInfo(&self->actor, play);

    self->unk_220->SetAnim(FUN_001f269c(zarInfo, 0));

    switch (arg2) {
        case -1:
            self->unk_220->vfunc_3C(0.0f);
            self->unk_220->SetLoop(0);
            self->unk_220->Pause();
            break;
        case 0:
            self->unk_220->vfunc_3C(0.0f);
            self->unk_220->SetLoop(0);
            self->unk_220->Resume();
            break;
        case 1:
            self->unk_220->vfunc_3C(self->unk_220->vfunc_40());
            self->unk_220->SetLoop(0);
            self->unk_220->Resume();
            break;
    }
}
}

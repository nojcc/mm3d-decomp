/* armcc 5.04 b82 matched TU. */
/* FUN_0034f880 (0x34F880): as mm's DmNb_Update: runs its action, updates the skeleton and checks the floor. Written
 * from the game's code. */
#include "game/actors/Dm_Nb/z_dm_nb.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_0034f880(Actor* thisx, PlayState* play) {
    DmNb* self = (DmNb*)thisx;

    self->actionFunc(self, play);
    SkelAnime_Update(&self->skelAnime);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 12.0f, 0.0f, 4);
}
#endif

// 0x2D94B0, mm's DmNb_Destroy by the destroy slot of the actor's profile (0x669EAC); mm's is empty, MM3D's frees the
// skeleton.
void FUN_002d94b0(Actor* thisx, PlayState* play) {
    DmNb* self = (DmNb*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}

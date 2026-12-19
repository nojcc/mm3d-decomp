/* armcc 5.04 b82 matched TU. */
/* The player's second limb callback object (include/grezzo/class_0063a45c.h). No assert string names the file, so
 * the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Its key function (slot 0, 0x5B5998)
 * is not defined here, so this file emits no vtable. */
#include "grezzo/class_0063a45c.h"
#include "z3Dplayer.h"

#ifdef NON_MATCHING
// Registers only: the game moves mtx into r0 first and walks to the matrix in r1; armcc walks in r0, then moves.
void Unk63A45C::vfunc_08(s32 limbIndex, MtxF* mtx) {
    if (limbIndex == 1) {
        FUN_001fe8a0(mtx, &((Unk63A45CModel*)player->skelAnime.model)->joints->mtx[12]);
    } else if (limbIndex == 2) {
        FUN_001fe8a0(mtx, &((Unk63A45CModel*)player->skelAnime.model)->joints->mtx[13]);
    }
}
#endif

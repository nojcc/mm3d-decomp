/* armcc 5.04 b82 matched TU. */
/* Unk63BF7C's SetFrame (include/grezzo/anim_player_factories.h): it stores the frame and falls into the frame clamp
 * FUN_005ec4d4, the branch to it turned into a NOP by armlink's --branchnop. The clamp is not a function entry of
 * config/us/functions.csv (the row at 0x5EC4CC covers both), so it has no C here; it would be 9 words off (run 21
 * notes). No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret
 * counterpart. */
#include "grezzo/anim_player_factories.h"

#ifdef NON_MATCHING
// The build does not place it: the branch into the clamp stays a branch, where the game has the NOP.
void Unk63BF7C::SetFrame(f32 frame) {
    this->frame = frame;
    FUN_005ec4d4();
}
#endif

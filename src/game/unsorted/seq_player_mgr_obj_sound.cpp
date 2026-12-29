/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/audio/code_8019AF00.c. No assert string names this file, so its name is a placeholder.
 * SeqPlayerMgr::FUN_005a9650 is mm's Audio_PlayObjSoundBgm, with Audio_SetObjSoundProperties inlined. MM3D's:
 * - it takes the player, where mm always uses the main one (0x5A966C), and does not look for a queued command
 * - whole ids are compared (0x5A96D0), and a sequence starts through FUN_001dc1c0 (0x5A96F8, 0x5A9774, 0x5A9858)
 * - unk_90C is compared with 1 (0x5A9680), where mm tests it
 * - all four calls of the inlined setter pass 100, 1500, 0.9 and 0.55 (0x5A9738, 0x5A97BC, 0x5A97F4, 0x5A9828); mm has
 *   a least volume of 0 for the first and distances of 0 and 600 for the others
 * - FUN_001dc1c0's third argument is FUN_001f7488(0, 45) (0x5A975C), where mm puts a random 1 to 30 in the command and
 *   adds 0x7F00 to the id
 * - without a position, sequence 0x3B replaces 0x3A with 15 frames and no channels are set (0x5A9848)
 * The ids are mm's plus 0x1000000: 0x57 Final Hours, 0x55 the Song of Soaring, 0x3A the Astral Observatory, 0x56 and
 * 0x3C the Milk Bar, 0x3B the cavern.
 * CopyVec3f copies the position through core registers, as the game does (0x5A9714 to 0x5A9730). */
#include "global.h"
#include "copy_vec3f.h"
#include "sound/seq_player_mgr.h"

extern "C" {

static inline void Audio_SetObjSoundProperties(SeqPlayerMgr* mgr, s32 playerIndex, Vec3f* pos, s16 flags, f32 minDist,
                                               f32 maxDist, f32 maxVolume, f32 minVolume) {
    mgr->unk_910 = playerIndex;
    CopyVec3f(&mgr->unk_914, pos);
    mgr->unk_920 = flags;
    mgr->unk_924 = minDist;
    mgr->unk_928 = maxDist;
    mgr->unk_92C = maxVolume;
    mgr->unk_930 = minVolume;
}

void SeqPlayerMgr::FUN_005a9650(s32 playerIndex, u32 seqId, Vec3f* pos) {
    u32 seqId0 = FUN_001e0f84(playerIndex);

    if (seqId0 == 0x1000057 || unk_90C == 1) {
        unk_90C = 1;
        return;
    }

    if (seqId0 == 0x1000055) {
        unk_90C = 1;
    }

    if (pos != NULL) {
        if (seqId == 0x100003A) {
            if (seqId != seqId0 && unk_900 == 0) {
                FUN_001dc1c0(playerIndex, seqId, 0, 15);
                unk_908 = seqId;
            } else if (seqId == seqId0 && unk_908 == 0) {
                unk_908 = seqId;
            }

            Audio_SetObjSoundProperties(this, playerIndex, pos, 0x20, 100.0f, 1500.0f, 0.9f, 0.55f);
        } else {
            if (unk_908 == 0) {
                FUN_001dc1c0(playerIndex, seqId, FUN_001f7488(0, 45), 15);
                unk_908 = seqId;
            }

            if (seqId == 0x1000056) {
                Audio_SetObjSoundProperties(this, playerIndex, pos, 0x1E3, 100.0f, 1500.0f, 0.9f, 0.55f);
            } else if (seqId == 0x100003C) {
                Audio_SetObjSoundProperties(this, playerIndex, pos, 0x1FF, 100.0f, 1500.0f, 0.9f, 0.55f);
            } else {
                Audio_SetObjSoundProperties(this, playerIndex, pos, 0x3F, 100.0f, 1500.0f, 0.9f, 0.55f);
            }
        }
    } else {
        if (unk_908 == 0x100003A) {
            FUN_001dc1c0(playerIndex, 0x100003B, 15, 15);
        } else {
            StopSequence(playerIndex, 5, 1);
        }

        unk_908 = 0;
    }
}
}

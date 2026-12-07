/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Thiefbird/z_en_thiefbird.h"

extern "C" {

static s16 D_80C13664[] = {
    ITEM00_ARROWS_10, ITEM00_BOMBS_B, ITEM00_RUPEE_GREEN, ITEM00_RUPEE_BLUE, ITEM00_RUPEE_RED, ITEM00_RUPEE_PURPLE,
};

void func_80C11338(EnThiefbird* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnItem00* item = NULL;
    f32 phi_f20 = 5000.0f;
    s32 i;
    f32 temp_f0;

    self->unk_3EC = NULL;

    do {
        item = (EnItem00*)SubS_FindActor(play, &item->actor, ACTORCAT_MISC, ACTOR_EN_ITEM00);
        if (item != NULL) {
            if (item->unk152 > 0) {
                if (Actor_WorldDistXZToActor(&player->actor, &item->actor) > 10.0f) {
                    for (i = 0; i < ARRAY_COUNT(D_80C13664); i++) {
                        if (item->actor.params == D_80C13664[i]) {
                            break;
                        }
                    }

                    if (i != ARRAY_COUNT(D_80C13664)) {
                        temp_f0 = Actor_WorldDistXYZToActor(&self->actor, &item->actor);
                        if (temp_f0 < phi_f20) {
                            self->unk_3EC = item;
                            phi_f20 = temp_f0;
                        }
                    }
                }
            }
            item = (EnItem00*)item->actor.next;
        }
    } while (item != NULL);
}

void func_80C126D8(EnThiefbird* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    Math_ApproachS(&self->actor.shape.rot.x, 0x3000, 6, 0x1000);
    if (self->actor.playerHeightRel > 100.0f) {
        Actor_Kill(&self->actor);
    }
}
}

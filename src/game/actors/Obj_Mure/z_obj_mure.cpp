/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Mure/z_obj_mure.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d
 * (ObjMure_SetChildToFollowPlayer has no other change), and MM3D's:
 * - ObjMure_GroupBehavior0 scales each unk_19C timer to 30 frames a second and rounds it, mm's
 *   `(s32)(Rand_ZeroOne() * 5.5f) + 4` (and the 40.5f and 10.5f ones) times 3.0f / 2.0f, plus 0.5f.
 * - ObjMure_ActiveState tests fabsf(projectedPos.z) >= sZClip + 40.0f where mm tests sZClip + 40.0f <=
 *   fabsf(projectedPos.z). ObjMure_CheckChildren, inlined into it, tests type == 101 where mm tests 0x90, and
 *   childrenStates is s8 (the game loads it signed) where mm has u8.
 * ObjMure_GetMaxChildSpawns, ObjMure_KillActorsImpl, ObjMure_KillActors and ObjMure_CheckChildren are static: MM3D
 * inlines them. The file's tables are the game's, at their addresses (z_obj_mure.h, symbols/data.csv). */
#include "game/actors/Obj_Mure/z_obj_mure.h"

extern "C" {

typedef enum {
    /* 0 */ OBJMURE_CHILD_STATE_0,
    /* 1 */ OBJMURE_CHILD_STATE_DEAD,
    /* 2 */ OBJMURE_CHILD_STATE_2
} ObjMureChildState;

static s32 ObjMure_GetMaxChildSpawns(ObjMure* self) {
    if (self->chNum == 0) {
        return sObjMureMaxChildSpawns[self->ptn];
    }
    return self->chNum;
}

static void ObjMure_KillActorsImpl(ObjMure* self, PlayState* play) {
    s32 maxChildren = ObjMure_GetMaxChildSpawns(self);
    s32 i;

    for (i = 0; i < maxChildren; i++) {
        switch (self->childrenStates[i]) {
            case OBJMURE_CHILD_STATE_DEAD:
                self->children[i] = NULL;
                break;

            case OBJMURE_CHILD_STATE_2:
                if (self->children[i] != NULL) {
                    Actor_Kill(self->children[i]);
                    self->children[i] = NULL;
                }
                break;

            default:
                if (self->children[i] != NULL) {
                    if (Actor_HasParent(self->children[i], play)) {
                        self->children[i] = NULL;
                    } else {
                        Actor_Kill(self->children[i]);
                        self->children[i] = NULL;
                    }
                }
                break;
        }
    }
}

static void ObjMure_KillActors(ObjMure* self, PlayState* play) {
    ObjMure_KillActorsImpl(self, play);
}

static void ObjMure_CheckChildren(ObjMure* self, PlayState* play) {
    s32 maxChildren = ObjMure_GetMaxChildSpawns(self);
    s32 i;

    for (i = 0; i < maxChildren; i++) {
        if (self->children[i] != NULL) {
            if (self->childrenStates[i] == OBJMURE_CHILD_STATE_0) {
                if (self->children[i]->update != NULL) {
                    if ((self->type == 101) && (((ObjMureChild*)self->children[i])->unk_197 != 0)) {
                        self->childrenStates[i] = OBJMURE_CHILD_STATE_2;
                    }
                } else {
                    self->childrenStates[i] = OBJMURE_CHILD_STATE_DEAD;
                    self->children[i] = NULL;
                }
            } else if ((self->childrenStates[i] == OBJMURE_CHILD_STATE_2) && (self->children[i]->update == NULL)) {
                self->childrenStates[i] = OBJMURE_CHILD_STATE_DEAD;
                self->children[i] = NULL;
            }
        }
    }
}

/**
 * Selects a child that will follow after the player
 * `idx1` is the index + 1 of the child that will follow the player. If `idx1` is zero, no actor will follow the player
 */
void ObjMure_SetChildToFollowPlayer(ObjMure* self, s32 idx1) {
    s32 maxChildren = ObjMure_GetMaxChildSpawns(self);
    s32 i;
    s32 i2;
    s32 j;

    for (i = 0, i2 = 0; i < maxChildren; i++) {
        if (self->children[i] != NULL) {
            if (i2 < idx1) {
                i2++;
                self->children[i]->child = self->children[i];
                for (j = 0; j < maxChildren; j++) {
                    if ((i != j) && (self->children[j]->child == self->children[i])) {
                        self->children[j]->child = NULL;
                    }
                }
            } else if (self->children[i]->child == self->children[i]) {
                self->children[i]->child = NULL;
            }
        }
    }
}

// Fish, Bugs
void ObjMure_GroupBehavior0(ObjMure* self, PlayState* play) {
    if (self->unk_19C <= 0) {
        if (self->unk_19E) {
            self->unk_19E = false;
            ObjMure_SetFollowTargets(self, (Rand_ZeroOne() * 0.5f) + 0.1f);
            if (self->actor.xzDistToPlayer < 60.0f) {
                self->unk_19C = ((s32)(Rand_ZeroOne() * 5.5f) + 4) * 3.0f / 2.0f + 0.5f;
            } else {
                self->unk_19C = ((s32)(Rand_ZeroOne() * 40.5f) + 4) * 3.0f / 2.0f + 0.5f;
            }
        } else {
            self->unk_19E = true;
            if (self->actor.xzDistToPlayer < 60.0f) {
                self->unk_19C = ((s32)(Rand_ZeroOne() * 10.5f) + 4) * 3.0f / 2.0f + 0.5f;
                ObjMure_SetFollowTargets(self, (Rand_ZeroOne() * 0.2f) + 0.8f);
            } else {
                self->unk_19C = ((s32)(Rand_ZeroOne() * 10.5f) + 4) * 3.0f / 2.0f + 0.5f;
                ObjMure_SetFollowTargets(self, (Rand_ZeroOne() * 0.2f) + 0.6f);
            }
        }
    }
    if (self->actor.xzDistToPlayer < 120.0f) {
        self->unk_1A0++;
    } else {
        self->unk_1A0 = 0;
    }
    if (self->unk_1A0 >= 80) {
        ObjMure_SetChildToFollowPlayer(self, 1);
    } else {
        ObjMure_SetChildToFollowPlayer(self, 0);
    }
}

void ObjMure_ActiveState(ObjMure* self, PlayState* play) {
    ObjMure_CheckChildren(self, play);
    if (fabsf(self->actor.projectedPos.z) >= (sObjMureZClip[self->type] + 40.0f)) {
        self->actionFunc = ObjMure_CulledState;
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        ObjMure_KillActors(self, play);
    } else if (sObjMureTypeGroupBehaviorFunc[self->type] != NULL) {
        sObjMureTypeGroupBehaviorFunc[self->type](self, play);
    }
}
}

/* armcc 5.04 b82 matched TU. */
/* FUN_0043f760 (0x43F760): changes to animation 19, then to 15 once it is done; returns whether it did the last.
 * FUN_004ad154 (0x4AD154): changes to animation 22, then to 10 with its blink once it is done; returns whether it
 * did the last. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Gm/z_en_gm.h"

typedef struct Unk43F760 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCDC];
    /* 0xED4 */ s16 unk_ED4;
    /* 0xED6 */ s16 unk_ED6;
    /* 0xED8 */ s16 unk_ED8;
    /* 0xEDA */ char unk_EDA[0x12];
    /* 0xEEC */ s16 step;
    /* 0xEEE */ s16 timer;
    /* 0xEF0 */ void* actionFunc;
    /* 0xEF4 */ char unk_EF4[0x34];
    /* 0xF28 */ void* unk_F28;
} Unk43F760;

extern "C" {

s32 FUN_0043f760(Unk43F760* self, PlayState* play) {
    s32 done = false;

    switch (self->step) {
        case 0:
            EnGm_ChangeAnim((EnGm*)self, play, 19);
            self->step++;
            break;
        case 1:
            if (self->unk_F28 != NULL) {
                EnGm_ChangeAnim((EnGm*)self, play, 15);
                self->step = 0;
                done = true;
            }
            break;
    }
    return done;
}

s32 FUN_004ad154(Unk43F760* self, PlayState* play) {
    s32 done = false;

    switch (self->step) {
        case 0:
            EnGm_ChangeAnim((EnGm*)self, play, 22);
            self->step++;
            break;
        case 1:
            if (self->unk_F28 != NULL) {
                EnGm_ChangeAnim((EnGm*)self, play, 10);
                self->step = 0;
                self->unk_ED4 = 3;
                self->unk_ED6 = 3;
                self->unk_ED8 = 12;
                done = true;
            }
            break;
    }
    return done;
}
}

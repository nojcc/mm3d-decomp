/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * FUN_003b93f4 is mm's func_80B50410: the next text of the Goron Elder's son. `this` is `self`.
 * MM3D's: the text in the Goron race is picked by switches where mm has ifs (0x3B95A8 for 0xE88, 0x3B9584 for 0xE8D
 * and 0xE98): the game compares as it does for mm's switch at 0x3B9618. The text ids, flags and scenes are mm's. */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

u16 FUN_003b93f4(EnGk* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (play->sceneNum == SCENE_17SETUGEN2) {
        if (player->transformation == PLAYER_FORM_GORON) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_40_80)) {
                switch (self->unk_31C) {
                    case 0xE7A:
                        return 0xE7B;

                    case 0xE7B:
                        return 0xE7C;

                    case 0xE7C:
                        return 0xE7D;

                    case 0xE7D:
                        return 0xE7E;

                    case 0xE7E:
                        return 0xE7F;

                    case 0xE7F:
                        SET_WEEKEVENTREG(WEEKEVENTREG_40_80);
                        self->unk_4E4 |= 1;
                        return 0xE80;

                    default:
                        return 0xE7A;
                }
            } else {
                self->unk_4E4 |= 1;
                return 0xE81;
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_41_01)) {
            switch (self->unk_31C) {
                case 0xE82:
                    return 0xE83;

                case 0xE83:
                    return 0xE7D;

                case 0xE7D:
                    return 0xE7E;

                case 0xE7E:
                    return 0xE7F;

                case 0xE7F:
                    SET_WEEKEVENTREG(WEEKEVENTREG_41_01);
                    self->unk_4E4 |= 1;
                    return 0xE80;

                default:
                    return 0xE82;
            }
        } else {
            self->unk_4E4 |= 1;
            return 0xE81;
        }
    } else if (play->sceneNum == SCENE_GORONRACE) {
        if (player->transformation == PLAYER_FORM_GORON) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_41_04)) {
                switch (self->unk_31C) {
                    case 0xE88:
                        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_GORON_RACE_BOTTLE) ||
                            Inventory_HasEmptyBottle()) {
                            return 0xE89;
                        }
                        SET_WEEKEVENTREG(WEEKEVENTREG_41_04);
                        self->unk_4E4 |= 1;
                        return 0xE94;

                    default:
                        return 0xE88;
                }
            }

            switch (self->unk_31C) {
                case 0xE8D:
                case 0xE98:
                    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_GORON_RACE_BOTTLE) || Inventory_HasEmptyBottle()) {
                        return 0xE89;
                    }
                    SET_WEEKEVENTREG(WEEKEVENTREG_41_04);
                    self->unk_4E4 |= 1;
                    return 0xE94;

                default:
                    break;
            }

            if (self->unk_4E4 & 0x10) {
                return 0xE8D;
            }
            return 0xE98;
        }

        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_41_02)) {
            switch (self->unk_31C) {
                case 0xE85:
                    return 0xE86;

                case 0xE86:
                    SET_WEEKEVENTREG(WEEKEVENTREG_41_02);
                    self->unk_4E4 |= 1;
                    return 0xE87;

                default:
                    return 0xE85;
            }
        } else {
            self->unk_4E4 |= 1;
            return 0xE87;
        }
    }

    return 0;
}
}

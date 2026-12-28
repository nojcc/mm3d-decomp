/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and for the animation
 * change, which in MM3D goes through FUN_00315444 rather than SubS_ChangeAnimationByInfoS;
 * MM3D sets the velocity before unk_34C and tests the height the other way round. In func_80BEEB20 MM3D tests the
 * end of the animation with FUN_0022dc60(skel, endFrame, 2/3), endFrame being FUN_00240c08's s32 (mm keeps the
 * current frame in an s16 and compares), sets shape.shadowDraw to ActorShadow_DrawCircle after the changes to
 * animations 3 and 2 and to NULL after the change to 17, waits Rand_ZeroOne() * 10 frames scaled to 30 a second
 * (* 3 / 2, rounded) and FUN_001f7488(40, 40) where mm's is Rand_S16Offset(40, 40).
 * func_80BECF6C, func_80BED140, func_80BED208, func_80BED27C and func_80BED2FC are static here because MM3D inlines
 * them. In func_80BED680, func_80BEDB88 and func_80BEE070 MM3D closes the message window with
 * FUN_001d17fc(MessageMgr_Get()->window, 1) where mm sets msgMode to MSGMODE_TEXT_CLOSING and stateTimer to 4,
 * reads the inventory through func_001F3D5C where mm has INV_CONTENT, and the ammo through Inventory_GetAmmo where
 * mm has AMMO. func_80BEF770 sets unk_33A to 75 (mm's 50, scaled by 3 / 2 for 30 frames a second) after velocity.y
 * and gravity (mm sets it before them), and calls FUN_0049a2e8, mm's func_800B14D4.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * func_80BEE274 opens no message for text 0xFF: it changes the touch screen to gUiScreens[UI_SCREEN_9] through
 * UiScreenMgr::Get().ChangeScreen() (include/z3Dui.h); its inlined func_80BED35C is mm's.
 * FUN_004776b8 is mm's EnAkindonuts_Destroy; MM3D also frees the skeleton (FUN_001fd148, 0x4776DC). */
#include "game/actors/En_Akindonuts/z_en_akindonuts.h"

extern "C" {

void func_80BEF9F0(EnAkindonuts* self, PlayState* play) {
    self->unk_352 += self->unk_362;
    if (self->unk_34C >= 1.0f) {
        self->actor.velocity.y = 5.0f;
        self->unk_34C = 1.0f;
    } else {
        self->actor.velocity.y = 5.0f;
        self->unk_34C += 0.1f;
    }

    if (self->actor.world.pos.y > (self->actor.home.pos.y + 200.0f)) {
        Math_ApproachF(&self->actor.velocity.y, 0.0f, 0.2f, 1.0f);
        self->animIndex = ENAKINDONUTS_ANIM_10;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, self->animIndex);
        if (ENAKINDONUTS_GET_3(&self->actor) == ENAKINDONUTS_3_2) {
            self->unk_32C |= 0x2;
        }
        self->unk_356 = 0;
        self->actionFunc = func_80BEFAF0;
    }
}

void func_80BEEB20(EnAkindonuts* self, PlayState* play) {
    s32 endFrame = FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);
    s16 phi_v0;

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);

    if ((self->actor.playerHeightRel < 50.0f) && (self->actor.playerHeightRel > -50.0f)) {
        phi_v0 = true;
    } else {
        phi_v0 = false;
    }

    if (phi_v0) {
        if (self->actor.xzDistToPlayer < 200.0f) {
            phi_v0 = true;
        } else {
            phi_v0 = false;
        }

        if (phi_v0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
            self->actionFunc = func_80BEEDC0;
            self->animIndex = ENAKINDONUTS_ANIM_3;
            self->collider.dim.height = 64;
            FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_3);
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
            return;
        }
    }

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        if ((self->animIndex == ENAKINDONUTS_ANIM_4) || (self->animIndex == ENAKINDONUTS_ANIM_18)) {
            self->animIndex = ENAKINDONUTS_ANIM_17;
            self->collider.dim.height = 0;
            Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
            FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_17);
            self->actor.shape.shadowDraw = NULL;
        } else if (self->animIndex == ENAKINDONUTS_ANIM_2) {
            self->animIndex = ENAKINDONUTS_ANIM_16;
            self->collider.dim.height = 32;
            Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
            FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_16);
        } else if (self->animIndex == ENAKINDONUTS_ANIM_17) {
            phi_v0 = DECR(self->unk_33A);
            if (phi_v0 == 0) {
                self->unk_33A = Rand_ZeroOne() * 10.0f * 3.0f / 2.0f + 0.5f;
                self->animIndex = ENAKINDONUTS_ANIM_2;
                self->collider.dim.height = 32;
                FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_2);
                self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
            }
        } else if (self->animIndex == ENAKINDONUTS_ANIM_16) {
            phi_v0 = DECR(self->unk_33A);
            if (phi_v0 == 0) {
                self->unk_33A = FUN_001f7488(40, 40);
                self->animIndex = ENAKINDONUTS_ANIM_18;
                self->collider.dim.height = 32;
                FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_18);
            }
        }
    }
}

static s16 func_80BECF6C(Path* path) {
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f sp28;
    Vec3f sp1C;

    Math_Vec3s_ToVec3f(&sp28, &points[0]);
    Math_Vec3s_ToVec3f(&sp1C, &points[1]);

    return Math_Vec3f_Yaw(&sp28, &sp1C);
}

static s32 func_80BED140(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->transformation == PLAYER_FORM_DEKU) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_63_08) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_63_10)) {
            return true;
        }
    } else if (player->transformation == PLAYER_FORM_ZORA) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_63_08) && CHECK_WEEKEVENTREG(WEEKEVENTREG_63_10)) {
            return true;
        }
    } else if (player->transformation == PLAYER_FORM_GORON) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_63_08) && CHECK_WEEKEVENTREG(WEEKEVENTREG_63_10)) {
            return true;
        }
    } else if (player->transformation == PLAYER_FORM_HUMAN) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_63_08) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_63_10)) {
            return true;
        }
    }

    return false;
}

static s32 func_80BED208(EnAkindonuts* self) {
    if ((u32)func_001F3D5C(ITEM_MAGIC_BEANS) != ITEM_MAGIC_BEANS) {
        return 0;
    }

    if (gCommonData.save.rupees < 10) {
        return 1;
    }

    if (Inventory_GetAmmo(ITEM_MAGIC_BEANS) >= 20) {
        return 2;
    }

    self->unk_364 = -10;
    self->unk_366 = 10;
    return 3;
}

static s32 func_80BED27C(EnAkindonuts* self) {
    if (GET_CUR_UPG_VALUE(UPGRADE_BOMB_BAG) == 3) {
        return 2;
    }

    if (GET_CUR_UPG_VALUE(UPGRADE_BOMB_BAG) < 2) {
        return 0;
    }

    if (gCommonData.save.rupees < 200) {
        return 1;
    }

    self->unk_364 = -200;
    self->unk_366 = 88;
    return 3;
}

static s32 func_80BED2FC(EnAkindonuts* self) {
    if (!Inventory_HasEmptyBottle()) {
        return 2;
    }

    if (gCommonData.save.rupees < 40) {
        return 1;
    }

    self->unk_364 = -40;
    self->unk_366 = 20;
    return 3;
}

void func_80BED680(EnAkindonuts* self, PlayState* play) {
    switch (self->unk_33C) {
        case 0:
            if (func_80BED140(play) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_61_40)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_61_40);
                self->unk_33C = 0x15F0;
                break;
            }

            self->unk_33C = 0x15F2;
            break;

        case 0x15F0:
            self->unk_33C = 0x15F1;
            break;

        case 0x15F1:
        case 0x15F2:
            self->unk_33C = 0x15F3;
            break;

        case 0x15F3:
            self->unk_33C = 0x15EA;
            break;

        case 0x15EA:
            self->unk_32C |= 1;
            if (self->unk_32C & 8) {
                self->unk_32C &= ~8;

                switch (func_80BED208(self)) {
                    case 0:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x15EC;
                        break;

                    case 1:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x15ED;
                        break;

                    case 2:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x15EE;
                        break;

                    case 3:
                        Audio_PlaySfx_MessageDecide();
                        self->unk_32C |= 0x40;
                        self->unk_32C &= ~0x1;
                        FUN_001d17fc(MessageMgr_Get()->window, 1);
                        self->unk_33C = 0x15EF;
                        self->actionFunc = func_80BEF360;
                        return;

                    default:
                        break;
                }
            } else if (self->unk_32C & 0x10) {
                self->unk_32C &= ~0x10;
                self->unk_33C = 0x15EB;
                break;
            }
            break;

        case 0x15EF:
            self->unk_32C |= 1;
            break;

        default:
            break;
    }

    Message_StartTextbox(play, self->unk_33C, &self->actor);
}

void func_80BEDB88(EnAkindonuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    switch (self->unk_33C) {
        case 0:
            if ((player->transformation == PLAYER_FORM_DEKU) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_62_02)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_62_02);
                self->unk_33C = 0x15F0;
                break;
            }
            self->unk_33C = 0x15F2;
            break;

        case 0x15F0:
            self->unk_33C = 0x1605;
            break;

        case 0x15F2:
        case 0x1605:
            self->unk_33C = 0x1606;
            break;

        case 0x1606:
            self->unk_33C = 0x15EA;
            break;

        case 0x15EA:
            self->unk_32C |= 0x1;
            if (self->unk_32C & 8) {
                self->unk_32C &= ~8;

                switch (func_80BED27C(self)) {
                    case 2:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x1601;
                        break;

                    case 0:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x1602;
                        break;

                    case 1:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x1603;
                        break;

                    case 3:
                        Audio_PlaySfx_MessageDecide();
                        self->unk_32C |= 0x40;
                        self->unk_32C &= ~0x1;
                        FUN_001d17fc(MessageMgr_Get()->window, 1);
                        self->unk_33C = 0x15EF;
                        self->actionFunc = func_80BEF360;
                        return;

                    default:
                        break;
                }
            } else if (self->unk_32C & 0x10) {
                self->unk_32C &= ~0x10;
                self->unk_33C = 0x15EB;
                break;
            }
            break;

        case 0x15EF:
            self->unk_32C |= 1;
            break;

        default:
            break;
    }

    Message_StartTextbox(play, self->unk_33C, &self->actor);
}

void func_80BEE070(EnAkindonuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    switch (self->unk_33C) {
        case 0:
            if ((player->transformation == PLAYER_FORM_GORON) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_62_10)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_62_10);
                self->unk_33C = 0x1614;
                break;
            }
            self->unk_33C = 0x1616;
            break;

        case 0x1614:
            self->unk_33C = 0x1615;
            break;

        case 0x1615:
        case 0x1616:
            self->unk_33C = 0x1617;
            break;

        case 0x1617:
            self->unk_33C = 0x1618;
            break;

        case 0x1618:
            self->unk_32C |= 0x1;
            if (self->unk_32C & 0x8) {
                self->unk_32C &= ~8;

                switch (func_80BED2FC(self)) {
                    case 2:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x1613;
                        break;

                    case 1:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x15ED;
                        break;

                    case 3:
                        Audio_PlaySfx_MessageDecide();
                        self->unk_32C |= 0x40;
                        self->unk_32C &= ~0x1;
                        FUN_001d17fc(MessageMgr_Get()->window, 1);
                        self->unk_33C = 0x161A;
                        self->actionFunc = func_80BEF360;
                        return;

                    default:
                        break;
                }
            } else if (self->unk_32C & 0x10) {
                self->unk_32C &= ~0x10;
                self->unk_33C = 0x1619;
                break;
            }
            break;

        case 0x161A:
            self->unk_32C |= 1;
            break;

        default:
            break;
    }

    Message_StartTextbox(play, self->unk_33C, &self->actor);
}

void func_80BEF770(EnAkindonuts* self, PlayState* play) {
    f32 sp24 = self->unk_358 - self->actor.world.pos.y;
    Vec3f sp18;

    self->unk_352 += self->unk_362;
    if (!(self->unk_35C & 3)) {
        CopyF32(&sp18.x, &self->actor.world.pos.x);
        sp18.y = self->unk_358;
        CopyF32(&sp18.z, &self->actor.world.pos.z);
        FUN_0049a2e8(play, 20.0f, &sp18);
    }

    if (sp24 > 5.0f) {
        self->actor.velocity.y = 0.0f;
        self->actor.gravity = 0.0f;
        self->unk_33A = 75;
        self->unk_368 = func_80BECF6C(self->path);
        self->actionFunc = func_80BEF83C;
    }
}

static s32 func_80BED35C(EnAkindonuts* self) {
    if (!Inventory_HasEmptyBottle()) {
        return 2;
    }

    if (gCommonData.save.rupees < 100) {
        return 1;
    }

    self->unk_364 = -100;
    self->unk_366 = 21;
    return 3;
}

void func_80BEE274(EnAkindonuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    switch (self->unk_33C) {
        case 0:
            if (player->transformation == PLAYER_FORM_ZORA) {
                self->unk_33C = 0x161B;
                break;
            }
            self->unk_33C = 0x1624;
            break;

        case 0x161B:
            self->unk_33C = 0x161C;
            break;

        case 0x161C:
            self->unk_33C = 0x15E2;
            break;

        case 0x15E2:
            self->unk_33C = 0xFF;
            break;

        case 0x1624:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_62_40)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_62_40);
                self->unk_33C = 0x1625;
                break;
            }
            self->unk_33C = 0x1627;
            break;

        case 0x1625:
        case 0x1627:
            self->unk_33C = 0x1626;
            break;

        case 0x1626:
            self->unk_33C = 0x15EA;
            break;

        case 0x15EA:
            self->unk_32C |= 0x1;
            if (self->unk_32C & 0x8) {
                self->unk_32C &= ~8;

                switch (func_80BED35C(self)) {
                    case 2:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x1613;
                        break;

                    case 1:
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x15ED;
                        break;

                    case 3:
                        Audio_PlaySfx_MessageDecide();
                        self->unk_32C |= 0x40;
                        self->unk_32C &= ~0x1;
                        FUN_001d17fc(MessageMgr_Get()->window, 1);
                        self->unk_33C = 0x1629;
                        self->actionFunc = func_80BEF360;
                        return;

                    default:
                        break;
                }
            } else if (self->unk_32C & 0x10) {
                self->unk_32C &= ~0x10;
                self->unk_33C = 0x1628;
                break;
            }
            break;

        case 0x1621:
            self->unk_33C = 0x1622;
            self->unk_32C |= 1;
            break;

        case 0x1622:
            self->unk_33C = 0x1623;
            SET_WEEKEVENTREG(WEEKEVENTREG_62_20);
            self->unk_32C |= 0x20;
            break;

        case 0x1629:
            self->unk_32C |= 1;
            break;

        default:
            break;
    }

    if (self->unk_33C == 0xFF) {
        UiScreenMgr::Get().ChangeScreen(gUiScreens[UI_SCREEN_9]);
    } else {
        Message_StartTextbox(play, self->unk_33C, &self->actor);
    }
}

void FUN_004776b8(Actor* thisx, PlayState* play) {
    EnAkindonuts* self = (EnAkindonuts*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}

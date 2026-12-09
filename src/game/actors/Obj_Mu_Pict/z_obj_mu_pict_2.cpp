/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Mu_Pict/z_obj_mu_pict.c:
 * func_80C06B70, func_80C06C68 and func_80C06CD8. A unit of its own: MM3D inlines func_80C06B5C into ObjMuPict_Init
 * (z_obj_mu_pict.cpp) but func_80C06CD8 calls it. Bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's: csId is tested against 0 (`< 0`, `>= 0`) where mm's tests it against CS_ID_NONE, and
 * MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1). func_80C06C54,
 * func_80C06CC4, func_80C06DC8 and func_80C06E88 are static because MM3D inlines them.
 */
#include "game/actors/Obj_Mu_Pict/z_obj_mu_pict.h"

extern "C" {

static void func_80C06C54(ObjMuPict* self);
static void func_80C06CC4(ObjMuPict* self);
static void func_80C06DC8(ObjMuPict* self, PlayState* play);
static void func_80C06E88(ObjMuPict* self, PlayState* play);

void func_80C06B70(ObjMuPict* self, PlayState* play) {
    s16 yawDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->actor.csId < 0) {
            func_80C06DC8(self, play);
            func_80C06CC4(self);
        } else {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            CutsceneManager_Queue(self->actor.csId, 1);
            func_80C06DC8(self, play);
            func_80C06C54(self);
        }
    } else if (ABS_ALT(yawDiff) < 0x2AAA) {
        Actor_OfferTalk(&self->actor, play, 80.0f);
    }
}

static void func_80C06C54(ObjMuPict* self) {
    self->actionFunc = func_80C06C68;
}

void func_80C06C68(ObjMuPict* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        func_80C06CC4(self);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}

static void func_80C06CC4(ObjMuPict* self) {
    self->actionFunc = func_80C06CD8;
}

void func_80C06CD8(ObjMuPict* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
        case TEXT_STATE_CHOICE:
            break;

        case TEXT_STATE_EVENT:
            func_80C06E88(self, play);
            break;

        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                func_80C06B5C(self);
                if (self->actor.csId >= 0) {
                    CutsceneManager_Stop(self->actor.csId);
                }
            }
            break;
    }
    Math_SmoothStepToS(&self->actor.parent->world.rot.y, self->actor.parent->yawTowardsPlayer, 0xA, 0x71C, 0xB6);
    self->actor.parent->shape.rot.y = self->actor.parent->world.rot.y;
}

static void func_80C06DC8(ObjMuPict* self, PlayState* play) {
    if (self->unk14A == 0) {
        if (self->unk148 == 0) {
            self->unk148 = 1;
            Message_StartTextbox(play, 0x159A, &self->actor);
            self->textId = 0x159A;
        } else {
            Message_StartTextbox(play, 0x159D, &self->actor);
            self->textId = 0x159D;
        }
    } else if (self->unk148 == 0) {
        self->unk148 = 1;
        Message_StartTextbox(play, 0x15A0, &self->actor);
        self->textId = 0x15A0;
    } else {
        Message_StartTextbox(play, 0x15A3, &self->actor);
        self->textId = 0x15A3;
    }
}

static void func_80C06E88(ObjMuPict* self, PlayState* play) {
    if (Message_ShouldAdvance(play)) {
        switch (self->textId) {
            case 0x159A:
                Message_StartTextbox(play, 0x159B, &self->actor);
                self->textId = 0x159B;
                break;

            case 0x159B:
                Message_StartTextbox(play, 0x159C, &self->actor);
                self->textId = 0x159C;
                break;

            case 0x159D:
                Message_StartTextbox(play, 0x159E, &self->actor);
                self->textId = 0x159E;
                break;

            case 0x159E:
                Message_StartTextbox(play, 0x159F, &self->actor);
                self->textId = 0x159F;
                break;

            case 0x15A0:
                Message_StartTextbox(play, 0x15A1, &self->actor);
                self->textId = 0x15A1;
                break;

            case 0x15A1:
                Message_StartTextbox(play, 0x15A2, &self->actor);
                self->textId = 0x15A2;
                break;

            case 0x15A3:
                Message_StartTextbox(play, 0x15A4, &self->actor);
                self->textId = 0x15A4;
                break;
        }
    }
}
}

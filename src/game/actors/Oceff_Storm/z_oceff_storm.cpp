/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Oceff_Storm/z_oceff_storm.c: OceffStorm_Destroy, named by the destroy slot of the
 * actor's profile (0x68D1B8). `this` is `self`. After mm's Magic_Reset, MM3D frees the model, the object at +0x210,
 * the objects at +0x218 and +0x21C (two removed calls each, 0x439AE8-0x439B20) and the one at +0x214, and tail calls
 * FUN_001c10f0 on the camera at +0x20C. */
#include "game/actors/Oceff_Storm/z_oceff_storm.h"

extern "C" {

void OceffStorm_Destroy(Actor* thisx, PlayState* play) {
    OceffStorm* self = (OceffStorm*)thisx;

    Magic_Reset(play);
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
    if (self->unk_210 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_210);
        self->unk_210 = NULL;
    }
    if (self->unk_218 != NULL) {
        RemovedCall(self->unk_218);
        RemovedCall(self->unk_218);
        FUN_001dace8(D_0072F7F0, self->unk_218);
        self->unk_218 = NULL;
    }
    if (self->unk_21C != NULL) {
        RemovedCall(self->unk_21C);
        RemovedCall(self->unk_21C);
        FUN_001dace8(D_0072F7F0, self->unk_21C);
        self->unk_21C = NULL;
    }
    if (self->unk_214 != NULL) {
        FUN_001c449c(self->unk_214);
        FUN_001c4514(self->unk_214);
        FUN_001dace8(D_0072F7F0, self->unk_214);
        self->unk_214 = NULL;
    }
    FUN_001c10f0(self->unk_20C);
}
}

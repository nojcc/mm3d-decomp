/* armcc 5.04 b82 matched TU. */
/* Grezzo's model class at vtable 0x63BBB4 (include/grezzo/class_0063bbb4.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063bbb4.h"
#include "grezzo/class_0063be00.h"

void Unk63BBB4::vfunc_0C() {
    FUN_005e4f24(this, 0);
}

void Unk63BBB4::vfunc_40(u8 arg) {
    unk_19 = arg;
}

void Unk63BBB4::vfunc_2C() {
    unk_160 = false;
}

void Unk63BBB4::FUN_005e3a9c(s32 index) {
    if (index < jointCount) {
        jointShown[index] = true;
    }
}

void Unk63BBB4::FUN_005e4084(s32 index) {
    if (index < jointCount) {
        jointShown[index] = false;
    }
}

void Unk63BBB4::vfunc_34(void* arg) {
    unk_08 = (Unk5EDC08*)arg;
}

void Unk63BBB4::vfunc_3C(void* arg) {
    unk_14 = (Unk140E10*)arg;
}

void Unk63BBB4::vfunc_28(Unk63BBB4Resource* res) {
    if (this->res != NULL) {
        this->res->useCount--;
    }
    this->res = res;
    if (res != NULL) {
        res->useCount++;
    }
}

void Unk63BBB4::vfunc_38(void* arg) {
    unk_0C = arg;
}

void Unk63BBB4::vfunc_58() {
    if (res->GetUnk05()) {
        FUN_005e6948(unk_14, res->GetUnk68());
        FUN_005e6600(unk_14);
    }
}

// The model's matrix, and a copy of it for its resource and its skeleton.
static inline const MtxF* GetWorldMtx(const Unk63BBB4* self) {
    return &self->unk_14->mtx;
}

static inline void SetResourceMtx(const Unk63BBB4* self, MtxF* mtx) {
    FUN_005e7d34(self->res, mtx);
}

static inline void SetSkeletonMtx(const Unk63BBB4* self, MtxF* mtx) {
    FUN_005edc08(self->unk_08, mtx);
}

void Unk63BBB4::vfunc_50() {
    MtxF mtx;
    MtxF first;

    if (!unk_160) {
        FUN_005e44bc(this);
        SetResourceMtx(this, FUN_00140960(&mtx, GetWorldMtx(this)));
        if (unk_1B) {
            FUN_005e3ab8(this);
        }
        FUN_005e4364(this);
        SetSkeletonMtx(this, FUN_00140960(&mtx, GetWorldMtx(this)));
        if (res->unk_4F4) {
            Unk63BCE4Shapes* shapes = unk_04->shapes;

            for (s32 i = 0; i < FUN_0015a9bc(unk_04); i++) {
                s32 joint = res->unk_4FC;

                if (shapes->jointSets[i].list->count > joint && shapes->jointSets[i].GetJoint(joint)->kind == 4) {
                    FUN_001fe8a0(&unk_38[i].joints[joint], &res->unk_540);
                }
            }
        }
        if (res->unk_4F1) {
            FUN_00140960(&first, &res->unk_4E4->unk_44);

            Unk63BCE4Shapes* shapes = unk_04->shapes;

            for (s32 i = 0; i < FUN_0015a9bc(unk_04); i++) {
                if (shapes->jointSets[i].list->count > 0) {
                    FUN_001fe8a0(&unk_38[i].joints[0], &first);
                }
            }
        }
        unk_160 = true;
    }
}

void Unk63BBB4::vfunc_64(Unk63BBB4Shape* shape) {
    flags &= ~0xC;
    flags |= ((shape->data->count > 1 && shape->data->type == 1) || shape->data->type == 2) ? 4 : 0;
    flags |= (shape->data->type == 2) ? 8 : 0;
    FUN_00157328(unk_14, flags);
}

// Sets D_006A3A1E to the resource's, if it has one, and keeps the old one.
static inline bool SetResourceUnk570(void* model, const Unk63BBB4Resource* res, u16* old) {
    *old = D_006A3A1E;
    if (res->unk_570 == 0) {
        return false;
    }
    FUN_005e6638(model, res->unk_570);
    return true;
}

void Unk63BBB4::vfunc_68(Unk63BBB4Shape* shape, s32 index) {
    FUN_001578bc(unk_14);

    Unk5E373CEntry* entry = &unk_34[index];
    s8 saved = entry->GetState()->GetUnk04();

    if (res->unk_06) {
        entry->GetState()->SetUnk04(1);
    }
    FUN_00167970(unk_14, (Unk167970*)entry->GetState());
    entry->GetState()->SetUnk04(saved);

    bool depthWrite = !res->unk_06 ? shape->data->depthWrite : res->unk_4F6;

    FUN_005ecb30(unk_14, shape->data->depthTest, shape->data->unk_136, depthWrite);
    FUN_005ec9ec(unk_14, FUN_00610810(res));
    FUN_005ecd3c(unk_14, 0x6030);
    FUN_005e6818((struct Unk5E6818*)unk_14);
    if (res->unk_06) {
        FUN_001570a4(unk_14, 0, shape->data->unk_131 * (1.0f / 255.0f), shape->data->unk_132);
    }

    u16 old;

    if (SetResourceUnk570(unk_14, res, &old)) {
        FUN_00140d18(unk_14, shape->data->unk_004 != 3, FUN_006103f8(shape));
        FUN_005e6638(unk_14, old);
    }
}

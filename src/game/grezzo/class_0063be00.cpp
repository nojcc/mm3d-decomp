/* armcc 5.04 b82 matched TU. */
/* Grezzo's model class at vtable 0x63BE00 (include/grezzo/class_0063be00.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063be00.h"
#include "grezzo/combiner_stages.h"

void Unk63BE00::vfunc_50() {
    if (!unk_160) {
        unk_160 = true;
    }
    unk_18C = false;
}

void Unk63BE00::vfunc_64(Unk63BBB4Shape* shape) {
    flags &= ~0xC;
    flags |= ((shape->data->count > 1 && shape->data->type == 1) || shape->data->type == 2) ? 4 : 0;
    flags |= (shape->data->type == 2) ? 8 : 0;
    FUN_00157328(unk_14, flags);
}

static inline f32 GetNearRatio(f32 far, f32 bias, f32 near) {
    f32 top = near * bias;

    return top / (far - near);
}

void Unk63BE00::vfunc_54(Unk63BBB4Shape* shape, s32 index) {
    if (!unk_18C) {
        Unk157364 combiner;

        FUN_00141d58(combiner.stages, 0, NULL);
        FUN_00157364(unk_14, &combiner);
        vfunc_6C(shape);
        FUN_001677d0(unk_14, 0, 0, 0);

        Unk610AB0* depth = res->unk_4E4;

        if (depth != NULL) {
            f32 ratio = FUN_00610ab0(depth);

            FUN_005ecbc0(unk_14, depth->unk_85, GetNearRatio(depth->unk_38, depth->unk_3C, depth->unk_34), ratio);
        }
        FUN_001578fc(unk_14, 8, 2, D_006A4128);
        FUN_001578fc(unk_14, 0x59, 1, D_007BBF18);
        FUN_001578fc(unk_14, 0x5C, 1, D_007BBF08);
        FUN_00157860(unk_14, 0);
        FUN_005e6600(unk_14);
        unk_18C = true;
    }
}

void Unk63BE00::vfunc_6C(Unk63BBB4Shape* shape) {
    FUN_001578bc(unk_14);

    Unk167970 state;

    FUN_005ec03c(&state);
    state.SetUnk04(0);
    FUN_00167970(unk_14, &state);
    FUN_00140d18(unk_14, shape->data->unk_004 != 3, FUN_006103f8(shape));
    FUN_005ecb30(unk_14, 0, 0x201, 1);
    FUN_001570a4(unk_14, 0, shape->data->unk_131 * (1.0f / 255.0f), shape->data->unk_132);

    Unk610AB0* depth = res->unk_4E4;
    f32 ratio = depth->unk_85 ? FUN_00610ab0(depth) : 1.0f;

    FUN_005ecd3c(unk_14, 0x6048);
    FUN_005ecda4(unk_14, ratio);
    FUN_005e6818((Unk5E6818*)unk_14);

    f32 bias = shape->data->unk_006;

    FUN_005e63a4(unk_14, bias, shape->data->unk_005);
}

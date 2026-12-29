// The object LayoutDrawManager_Get returns (0x6B35B0, vtable 0x63CD08) and what draws its queues, as FUN_0011644c and
// LayoutDrawManager_DrawQueue read them. No assert string names the types, so the names are placeholders.
#ifndef MM3D_UNK_6B35B0_H
#define MM3D_UNK_6B35B0_H

#include "global.h"

// The stereo camera (FUN_0012308c).
struct Unk12308C {
    /* 0x00 */ f32 unk_00[6]; // the view's edges, two and two, then near and far
    /* 0x18 */ Vec3f position;
    /* 0x24 */ Vec3f axes[3]; // right, up and forward
    /* 0x48 */ char unk_48[0x4];
    /* 0x4C */ f32 width;
    /* 0x50 */ f32 unk_50; // FUN_001230dc stores its first float here
    /* 0x54 */ char unk_54[0x8];
    /* 0x5C */ f32 height;
}; // size = 0x60

struct Unk1272C4Ratio {
    /* 0x0 */ f32 ratio;
    /* 0x4 */ f32 height;
    /* 0x8 */ f32 width;
};

// What a command list kept of a drawing, as FUN_0013735c and FUN_00129ad0 take it.
struct Unk129AD0 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ s32 used;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u32 unk_C;
}; // size = 0x10

struct Unk6B35B0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* heap; // the queues come from it; set once they exist
    /* 0x008 */ LayoutDrawList* queues[6];
    /* 0x020 */ u32 numQueued;
    /* 0x024 */ Unk12308C camera;
    /* 0x084 */ char unk_084[0x18];
    /* 0x09C */ f32 unk_09C;
    /* 0x0A0 */ f32 unk_0A0;
    /* 0x0A4 */ f32 unk_0A4;
    /* 0x0A8 */ f32 unk_0A8;
    /* 0x0AC */ Unk129AD0 before; // drawn before a queue
    /* 0x0BC */ Unk129AD0 after;
    /* 0x0CC */ u32 list;
    /* 0x0D0 */ Unk129AD0 drawn[6]; // by queue
    /* 0x130 */ u32 cmdlists[2];
    /* 0x138 */ s32 cmdlistIndex;
    /* 0x13C */ u8 topOn;
    /* 0x13D */ u8 touchOn;
};

// A place in a draw list, by order and index in the order.
struct LayoutDrawIterator {
    /* 0x0 */ LayoutDrawList* list;
    /* 0x4 */ u8 order;
    /* 0x5 */ u8 index;
}; // size = 0x8

// What FUN_0011630c returns, as far as the C reads it.
struct Unk11630C {
    /* 0x000 */ char unk_000[0x20];
    /* 0x020 */ u32 unk_20; // the size of the block at +0x1C, which FUN_001099d8 copies
    /* 0x024 */ char unk_024[0xC];
    /* 0x030 */ void* unk_30;
    /* 0x034 */ u32 unk_34; // the size of unk_30's block
    /* 0x038 */ char unk_038[0xC4C];
    /* 0xC84 */ MtxF viewMtx;
};

extern "C" {
Unk11630C* FUN_0011630c(void);
u8* FUN_001099d8(Unk11630C* self, u8* dest);          // 0x1099D8: copies the block at +0x1C
u8* FUN_001099ac(Unk11630C* self, u8* dest);          // 0x1099AC: copies the block at +0x30
u32 FUN_00116ea8(struct Unk114280* self, void* data); // 0x116EA8
void FUN_00107f08(struct Unk114280* self, void* data, u32 arg2, s32 arg3, void* buf); // 0x107F08
u8* FUN_0010a244(struct Unk114280* self, u8* dest);                                   // 0x10A244
u8* FUN_00109a40(u8* dest, s32 size);                                                 // 0x109A40
void FUN_00114e44(Unk12308C* camera);                                                 // 0x114E44
void FUN_0012639c(Unk11630C* self, s32 screen, bool arg2);
void FUN_00126294(Unk11630C* self, void* layout);
void FUN_001262e0(Unk11630C* self);
void FUN_0012632c(Unk11630C* self, s32 arg1);
void FUN_00126314(Unk11630C* self, f32 arg1, f32 arg2, f32 arg3);
u32 FUN_00135000(Unk11630C* self, u32 commands);
void FUN_001266cc(Unk6B35B0* self, s32 screen);
void FUN_00126578(Unk6B35B0* self);
void FUN_0012308c(Unk12308C* self, MtxF* viewMtx);
void FUN_001230dc(Unk12308C* camera, f32 (*projection)[4], f32 (*view)[4], f32 (*other)[4], f32 (*inverse)[4],
                  bool arg5, f32 arg6, f32 arg7);
Unk1272C4Ratio FUN_001272c4(Unk12308C* self);
void FUN_0012734c(LayoutDrawIterator* self, LayoutDrawList* list); // the list's first
void FUN_00127338(LayoutDrawIterator* self, LayoutDrawList* list); // past its last
bool FUN_001273b4(LayoutDrawIterator* a, LayoutDrawIterator* b);   // whether they differ
void* FUN_00127394(LayoutDrawIterator* self);                      // the layout there
void FUN_00126b88(LayoutDrawIterator* self);                       // on to the next
}

#endif

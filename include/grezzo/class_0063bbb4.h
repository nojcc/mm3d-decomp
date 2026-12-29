// The class whose vtable address point is 0x63BBB4 (header at 0x63BBAC): a model with a shown flag per joint. No assert
// string names it. The class at 0x63BE00 derives from it. Slot 2 is 0 (--vfe).
#ifndef MM3D_CLASS_0063BBB4_H
#define MM3D_CLASS_0063BBB4_H

#include "global.h"
#include "grezzo/gpu_command_buffer.h"
#include "unk_141b0c.h"

// A resource's +0x4E4. FUN_00610ab0 returns unk_40 / unk_38 while unk_85 is set, else 1.
struct Unk610AB0 {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ MtxF unk_44;
    /* 0x74 */ char unk_74[0x11];
    /* 0x85 */ s8 unk_85;
};

struct Unk610810 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void* vfunc_08();

    s8 GetUnk04() const;

    /* 0x4 */ s8 unk_4;
    /* 0x5 */ char unk_5[0x7];
}; // size = 0xC

// What a model's +0x10 points to: something its models share, with a count of them.
struct Unk63BBB4Resource {
    /* 0x000 */ char unk_000[0x5];
    /* 0x005 */ s8 unk_05; // vfunc_58 does its work only while it is set
    /* 0x006 */ u8 unk_06; // FUN_0061867c builds the model's unk_A0 (slot 3) only while it is clear
    /* 0x007 */ u8 unk_07; // with unk_06, FUN_005e4f24 takes meshCount meshes, or none in mode 0
    /* 0x008 */ char unk_008[0x60];
    /* 0x068 */ void* unk_68;
    /* 0x06C */ char unk_06C[0x3];
    /* 0x06F */ u8 unk_6F; // Unk63BCE4's slot 11 clears it
    /* 0x070 */ char unk_070[0x474];
    /* 0x4E4 */ Unk610AB0* unk_4E4;
    /* 0x4E8 */ char unk_4E8[0x9];
    /* 0x4F1 */ u8 unk_4F1; // slot 20 gives each shape's first joint unk_4E4's matrix while it is set
    /* 0x4F2 */ char unk_4F2[0x2];
    /* 0x4F4 */ u8 unk_4F4; // slot 20 gives joint unk_4FC the matrix unk_540 while it is set
    /* 0x4F5 */ u8 useCount;
    /* 0x4F6 */ bool unk_4F6; // for each shape's depthWrite while unk_06 is set
    /* 0x4F7 */ u8 unk_4F7;   // FUN_005e4f24 builds the commands only while it is clear
    /* 0x4F8 */ char unk_4F8[0x4];
    /* 0x4FC */ s32 unk_4FC;
    /* 0x500 */ char unk_500[0x40];
    /* 0x540 */ MtxF unk_540;
    /* 0x570 */ u16 unk_570; // for D_006A3A1E while a shape is drawn, unless 0
    /* 0x572 */ char unk_572[0x2];
    /* 0x574 */ Unk610810 unk_574; // FUN_00610810 returns its address

    // One instruction each, so armlink's --inline put the instruction at every call and --remove dropped them.
    s8 GetUnk05(); // vfunc_58's test
    void* GetUnk68();
};

// What slot 25 is handed: the shape's data comes first.
struct Unk63BBB4ShapeData {
    /* 0x000 */ char unk_000[0x2];
    /* 0x002 */ u8 unk_002; // slot 18 of Unk63BCE4 hands it on with the resource's unk_05
    /* 0x003 */ char unk_003[0x1];
    /* 0x004 */ u8 unk_004; // 3 is told apart (Unk63BE00's slot 27)
    /* 0x005 */ s8 unk_005;
    /* 0x006 */ s16 unk_006;
    /* 0x008 */ char unk_008[0x4];
    /* 0x00C */ u16 type;
    /* 0x00E */ s16 count;
    /* 0x010 */ char unk_010[0x120];
    /* 0x130 */ s8 unk_130;
    /* 0x131 */ u8 unk_131; // out of 255
    /* 0x132 */ u16 unk_132;
    /* 0x134 */ bool depthTest;  // FUN_005ecb30's
    /* 0x135 */ bool depthWrite; // its too
    /* 0x136 */ u16 unk_136;
};

struct Unk63BBB4Shape {
    /* 0x00 */ Unk63BBB4ShapeData* data;
};

// What a model keeps for each shape's index, two objects in a row. FUN_00167970 reads the first as an Unk167970
// (include/grezzo/class_0063be00.h). The accessors are one instruction each, so armlink's --inline put the instruction,
// or a NOP, at every call (symbols/removed.csv).
struct Unk5E373CState {
    s8 GetUnk04() const;
    void SetUnk04(s8 value);

    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s8 unk_4;
    /* 0x5 */ char unk_5[0x1];
    /* 0x6 */ u8 unk_6; // FUN_005ec030 sets it and the next
    /* 0x7 */ u8 unk_7;
    /* 0x8 */ char unk_8[0x8];
}; // size = 0x10

struct Unk5E373CEntry {
    Unk5E373CState* GetState();
    Unk610810* GetUnk10();

    /* 0x00 */ Unk5E373CState state;
    /* 0x10 */ Unk610810 unk_10;
}; // size = 0x1C

// A joint of a shape, and what a shape's joints start with.
struct Unk63BBB4Joint {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u8 kind; // slot 20 tells 4 apart
    /* 0x03 */ char unk_03[0x15];
}; // size = 0x18

struct Unk63BBB4JointList {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 jointCount;
    /* 0x10 */ char unk_10[0x48];
    /* 0x58 */ Unk63BBB4Joint joints[1];
};

struct Unk63BBB4JointSet {
    const Unk63BBB4Joint* GetJoint(s32 index) const {
        return index < list->jointCount ? &list->joints[index] : NULL;
    }

    /* 0x0 */ const Unk63BBB4JointList* list;
    /* 0x4 */ char unk_4[0x8];
}; // size = 0xC

// What a model keeps for each of its materials' joints.
struct Unk63BBB4Pose {
    /* 0x00 */ char unk_00[0xAC];
    /* 0xAC */ MtxF joints[3];
}; // size = 0x13C

// What a model's +0x04 points to. FUN_0020eac4 reads the count of materials at the first word's +0x08.
struct Unk63BCE4Materials {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 count;
};

struct Unk63BCE4Shapes {
    /* 0x0 */ Unk63BCE4Materials* materials;
    /* 0x4 */ char unk_4[0x4];
    /* 0x8 */ Unk63BBB4JointSet* jointSets; // FUN_0015a9bc says how many
};

// The header of a model file's mesh chunk, as far as FUN_005e4f24 reads it.
struct Unk63BBB4MeshChunk {
    /* 0x0 */ char unk_00[0x8];
    /* 0x8 */ s32 count;
    /* 0xC */ s16 opaqueCount; // the meshes mode 0 draws; mode 1 draws the rest
};

struct Unk63BBB4Mesh {
    /* 0x0 */ char unk_00[0xC];
}; // size = 0xC

struct Unk63BBB4MeshSet {
    /* 0x00 */ const Unk63BBB4MeshChunk* chunk;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ Unk63BBB4Mesh* meshes;
};

struct Unk63BBB4Model {
    /* 0x0 */ char unk_00[0xC];
    /* 0xC */ Unk63BBB4MeshSet* meshSet;
};

// What FUN_006103b0 gives for a mesh.
struct Unk6103B0Shape {
    /* 0x0 */ char unk_00[0x8];
    /* 0x8 */ u16 count;
};

struct Unk6103B0Result {
    /* 0x00 */ const Unk6103B0Shape* shape;
    /* 0x04 */ const void* unk_04;
    /* 0x08 */ u16 unk_08;
    /* 0x0C */ f32 unk_0C[9];
}; // size = 0x30

struct Unk63BCE4Owner {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ Unk63BBB4Model* model;
    /* 0x14 */ Unk63BCE4Shapes* shapes;
    /* 0x18 */ char unk_18[0x16];
    /* 0x2E */ u8 unk_2E; // set once FUN_005e4f24 or FUN_005eac24 has built the shapes
};

// A skeleton's matrices, a count of them and the model's.
struct Unk5EDC08List {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s32 count;
};

struct Unk5EDC08File {
    /* 0x0 */ Unk5EDC08List* list;
};

struct Unk5EDC08 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk5EDC08File* file;
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ MtxF* unk_1C;
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ MtxF* unk_24; // the model's matrix times each of unk_1C
};

// What Unk63BBB4 starts with: its constructor sets these before Unk63BBB4's vtable is in place (0x1563DC).
struct Unk63BBB4Base {
    Unk63BBB4Base(Unk63BCE4Owner* owner) : unk_04(owner), unk_08(NULL), unk_0C(NULL), res(NULL), unk_14(NULL) {
    }
    virtual ~Unk63BBB4Base() {
    }

    /* 0x04 */ Unk63BCE4Owner* unk_04;
    /* 0x08 */ Unk5EDC08* unk_08;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ Unk63BBB4Resource* res;
    /* 0x14 */ Unk140E10* unk_14; // what vfunc_58 hands res->unk_68
};

struct Unk63BBB4 : Unk63BBB4Base {
    Unk63BBB4(Unk63BCE4Owner* owner);              // 0x1563C0
    virtual ~Unk63BBB4();                          // [0] 0x5E526C, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08();                       // [2] 0
    virtual void vfunc_0C();                       // [3] 0x5E4F1C: FUN_005e4f24(this, 0)
    virtual void vfunc_10();                       // [4] 0x5E5260
    virtual void FUN_005e3a9c(s32 index);          // sets jointShown[index] if index < jointCount; [5] 0x5E3A9C
    virtual void FUN_005e4084(s32 index);          // clears it; [6] 0x5E4084
    virtual s8 FUN_006106fc(s32 index);            // returns it, 0 past jointCount; [7] 0x6106FC
    virtual s32 vfunc_20();                        // [8] 0x6106F4: jointCount
    virtual Unk63BBB4Resource* vfunc_24();         // [9] 0x610800 (Unk63BCE4's slot 9 too): res
    virtual void vfunc_28(Unk63BBB4Resource* res); // [10] 0x5E5ACC (Unk63BCE4's slot 10 too): swaps res, counting users
    virtual void vfunc_2C();                       // [11] 0x5E3980: clears unk_160
    virtual Unk63BCE4Owner* vfunc_30();            // [12] 0x610808: unk_04; Unk63BCE4 shares slots 12 to 15
    virtual void vfunc_34(void* arg);              // [13] 0x5E5ABC: sets unk_08
    virtual void vfunc_38(void* arg);              // [14] 0x5E5B00: sets unk_0C
    virtual void vfunc_3C(void* arg);              // [15] 0x5E5AC4: sets unk_14
    virtual void vfunc_40(u8 arg);                 // [16] 0x5E3734: sets unk_19
    virtual void vfunc_44();                       // [17] 0x610714
    virtual void vfunc_48();                       // [18] 0x5E48B8
    virtual void vfunc_4C();                       // [19] 0x5E3BAC
    virtual void vfunc_50();                       // [20] 0x5E50A0
    virtual void vfunc_54(Unk63BBB4Shape* shape, s32 index); // [21] 0x5E63E0
    virtual void vfunc_58();                                 // [22] 0x5E5060
    virtual void vfunc_5C();                                 // [23] 0x5E495C
    virtual void vfunc_60();                                 // [24] 0x5E4D5C
    virtual void vfunc_64(Unk63BBB4Shape* shape); // [25] 0x5E4EB0: sets flags bits 2 and 3 from the shape's type
    virtual void vfunc_68(Unk63BBB4Shape* shape, s32 index); // [26] 0x5E373C

    /* 0x18 */ u8 mode; // FUN_005e4f24's
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B; // slot 20 calls FUN_005e3ab8 while it is set
    /* 0x1C */ s32 unk_1C[6];
    /* 0x34 */ Unk5E373CEntry* unk_34; // by vfunc_68's index
    /* 0x38 */ Unk63BBB4Pose* unk_38;  // one per joint set
    /* 0x3C */ s32 meshCount;
    /* 0x40 */ s32 jointCount;
    /* 0x44 */ s8* jointShown; // jointCount flags
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ char unk_50[0xF0];
    /* 0x140 */ u32 flags;
    /* 0x144 */ Unk141B0C unk_144;
    /* 0x154 */ s32 unk_154[3];
    /* 0x160 */ u8 unk_160; // slot 20 reads it, Unk63BE00's sets it
    /* 0x161 */ char unk_161[0x1B];
    /* 0x17C */ s32 unk_17C[4];
};

extern "C" {
MtxF* FUN_00140960(MtxF* dest, const MtxF* src); // 0x140960: *dest = *src, returns dest
s32 FUN_0015a9bc(void* obj); // 0x15A9BC: a count read from its header (through obj + 4 and the offset at +0x2C)
void FUN_005e34b4(struct Unk63BBB4* self); // 0x5E34B4: draws
void FUN_005e3ab8(struct Unk63BBB4* self); // 0x5E3AB8
// 0x5E40A0: builds mesh index's commands; offset is the shapes before it
void FUN_005e40a0(struct Unk63BBB4* self, Unk63BBB4Mesh* mesh, s32 index, s32 offset);
Unk6103B0Result FUN_006103b0(const Unk63BBB4Mesh* mesh);   // 0x6103B0
void FUN_005e4364(struct Unk63BBB4* self);                 // 0x5E4364
void FUN_005e44bc(struct Unk63BBB4* self);                 // 0x5E44BC
void FUN_005e7d34(Unk63BBB4Resource* res, MtxF* mtx);      // 0x5E7D34
void FUN_005edc08(Unk5EDC08* self, const MtxF* mtx);       // 0x5EDC08
void FUN_005e6948(void* model, void* arg);                 // 0x5E6948
void FUN_005e6600(void* model);                            // 0x5E6600
void FUN_00157328(void* model, u32 flags);                 // 0x157328
f32 FUN_00610ab0(Unk610AB0* self);                         // 0x610AB0
void FUN_005e6638(void* model, u16 value);                 // 0x5E6638: sets D_006A3A1E
Unk610810* FUN_00610810(Unk63BBB4Resource* res);           // 0x610810
void FUN_005ec9ec(void* model, Unk610810* arg1);           // 0x5EC9EC
void FUN_005ec030(Unk5E373CState* self, u8 arg1, u8 arg2); // 0x5EC030
}

#endif

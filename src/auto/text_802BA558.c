// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* same actor as in text_802BAB80.c and text_802BAE78.c */
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54(Vec3f pos, s32 arg1);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x98 - 0x8];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x198 - 0x9C];
    /* 0x198 */ s32 unk_0x198; // actor id
    /* 0x19C */ u8 unk_0x19C[0x254 - 0x19C];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x264 - 0x258];
    /* 0x264 */ s32 unk_0x264; // kind
    /* 0x268 */ u8 unk_0x268[0x27C - 0x268];
    /* 0x27C */ s32 mTileAttribute;
    /* 0x280 */ u8 unk_0x280[0x288 - 0x280];
    /* 0x288 */ u16 mTile;
    /* 0x28A */ u8 unk_0x28A[0x290 - 0x28A];
    /* 0x290 */ u8 unk_0x290;
    /* 0x291 */ u8 unk_0x291;
};

struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
};

struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
}; // size 0x784

struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; // index of the current list
    /* 0x001 */ u8 unk_0x1; // index of the other list
    /* 0x004 */ UnkList_8020D60C mLists[2];
}; // size 0xF0C

struct UnkScene {
    /* 0x000 */ u8 unk_0x000[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20; // tile layers
};

struct UnkTypeList {
    /* 0x0 */ u32 mTypes[5];
}; // size 0x14

extern "C" {
extern const u16 lbl_8046CB88[0x400];    // tile attributes
extern const UnkTypeList lbl_8046D398;   // { 'TOMI', 'IPOT', 'WDRY', 'ICEB', 'NULL' }
extern const f32 lbl_80540B50;           // 8.0f
extern UnkStruct_8053AB10* lbl_8053AB10;

BOOL fn_801EE3C0(u16 tile);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes);
u16 fn_8022461C(const Vec3f& pos, s32 layer); // the tile attribute at a position
s32 fn_80226AE0(const Vec3f* pos, s32 layer); // the tile index at a position
void fn_80226CA8(s32 tileIndex, s32 layer, Vec3f* pos);
UnkScene* fn_802D6A9C(void);
s32 fn_802F9908(void* self, s32 layer, s32 index);
}

static inline u8 checkList(s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, ignoredTypes);
}


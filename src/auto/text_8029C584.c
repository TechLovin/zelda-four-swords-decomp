// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

typedef f32 Mtx[3][4];

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }
}; // size 0xC

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct UnkBox {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
}; // size 0x10

struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x164];
    /* 0x164 */ UnkBox unk_0x164; // visible area
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ UnkCamera* unk_0x24;
};

struct UnkActor_8029C584 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams; // bits 0-1: player
    /* 0x094 */ u8 unk_0x094[0x198 - 0x94];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mSprite;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; // player whose screen is used off layer 0
    /* 0x24C */ u8 unk_0x24C;  // selects the wider margins
};

struct UnkColor {
    UnkColor() { set(0xFFFFFFFF); }

    void set(u32 rgba) { *(u32*)&r = rgba; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    UnkPaletteMap() {
        for (u8 i = 0; i < 16; i++) {
            mEntries[i] = i;
        }
    }

    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
}; // size 0x18

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    UnkDrawParams() {
        mPaletteMap.unk_0x10.set(0xFFFFFFFF);
        mPaletteMap.unk_0x14.set(0);
        mMtx = 0;
        unk_0x1C = 0;
        unk_0x1D = 0;
        unk_0x1E = 0;
        unk_0x1F = 1;
        unk_0x20 = 1;
        unk_0x21 = 0;
        unk_0x22 = 0;
        unk_0x23 = 0;
        unk_0x24 = 0;
        unk_0x25 = 0;
        unk_0x26 = 1;
        unk_0x28 = 3;
        unk_0x2C = 1;
        unk_0x2D = 0;
        unk_0x2E = 0;
        unk_0x30 = -1;
        unk_0x34 = 0;
        unk_0x38 = 2;
    }

    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ s8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
}; // size 0x3C

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_8046C490[]; /* "enemy_both_sob.bin" */
extern const f32 lbl_80540738;    /* 28.0f */
extern const f32 lbl_8054073C;
extern const f32 lbl_80540740;
extern const f32 lbl_80540744;
extern const f32 lbl_80540748;
extern const f32 lbl_8054074C;
extern const f32 lbl_80540750;
extern const f32 lbl_80540754;
extern const f32 lbl_80540758;

void fn_8022B8EC(s32 player, UnkBox* box);
u8 fn_8022C8EC(s32 player);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_80307AC8(s32 id, s32 layer, Vec3f* pos, s32 index, s32 arg4, s32 arg5, s32 arg6);
void fn_8029C584(UnkActor_8029C584* self);
}

static inline void drawSob(s32 layer, Vec3f* pos, const char* sobName, s32 index, UnkDrawParams* params) {
    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', sobName);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, lbl_80540758, lbl_80540758, params);
    }
}

void fn_8029C584(UnkActor_8029C584* self) {
    Vec3f pos(self->mPos);
    UnkBox box;

    fn_8022B8EC(self->unk_0x248, &box);
    fn_80307AC8(self->mId, self->mLayer, &pos, self->mSprite, 1, 0, -1);
}

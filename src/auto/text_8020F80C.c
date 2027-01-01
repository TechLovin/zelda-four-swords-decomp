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
}; // size 0xC

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

union UnkColor {
    s32 value;
    GXColor rgba;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkStruct_8046A238 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C; // first animation frame
    /* 0x10 */ f32 unk_0x10;
}; // size 0x14

/* same object as in text_8020F798.c */
struct UnkActor_8020F798 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C8 */ s32 mPlayer;
    /* 0x0CC */ u8 unk_0x0CC[0x138 - 0xCC];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x198 - 0x13C];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x350 - 0x19C];
    /* 0x350 */ s32 unk_0x350; // index into lbl_8046A238
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor mColor;
    /* 0x14 */ UnkColor unk_0x14;
}; // size 0x18

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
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
extern const UnkStruct_8046A238 lbl_8046A238[4];
extern const char lbl_8046A448[]; /* "kage_sob.bin" (shadow) */
extern const char lbl_8046A458[]; /* "enemy_both_sob.bin" */
extern const f32 lbl_8053FA90; /* 0.0f */
extern const f32 lbl_8053FA94; /* 1.0f */
extern const f32 lbl_8053FA98; /* -1.0f */

void fn_801CD0D0(const Vec3f* pos, Vec3f* result);
void fn_801EF574(const char* fileName, s32 index, const Vec3f* pos, const UnkDrawParams* baseParams);
void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
u8 fn_8023BCD4(s32 player); /* alpha */
u8 fn_8023CA88(s32 player);
u8 fn_8023CB24(s32 player);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_80307AC8(s32 id, s32 layer, Vec3f* pos, s32 index, s32 arg4, s32 arg5, s32 arg6);
void fn_8020F80C(UnkActor_8020F798* self, s32 index);
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053FA90;
    mtx[0][2] = lbl_8053FA90;
    mtx[1][0] = lbl_8053FA90;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053FA90;
    mtx[2][0] = lbl_8053FA90;
    mtx[2][1] = lbl_8053FA90;
    mtx[2][2] = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->mColor.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.mColor.value = -1;
    self->mPaletteMap.unk_0x14.value = 0;
    self->mMtx = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

void fn_8020F80C(UnkActor_8020F798* self, s32 index) {
    UnkDrawParams params;
    Mtx mtx;
    s32 arg5;

    UnkDrawParams_init(&params);
    if (self->unk_0x0C4) {
        params.mPaletteMap.mColor.rgba.a = fn_8023BCD4(self->mPlayer);
        if (params.mPaletteMap.mColor.rgba.a == 0) {
            return;
        }
    }
    params.unk_0x1C = 0;
    params.unk_0x1D = 0;
    if (self->unk_0x138 == NULL) {
        fn_801EF830(self->mLayer, &self->mPos, &params, 0, lbl_8046A448, 0, 0);
    }
    arg5 = 0;
    params.unk_0x1F = 0;
    if (self->unk_0x0C4) {
        params.unk_0x20 = 0;
        params.unk_0x1C = fn_8023CA88(self->mPlayer);
        params.unk_0x1D = fn_8023CB24(self->mPlayer) + 1;
        arg5 = 2;
        Mtx_clearTranslation(mtx);
        Mtx_setScale(mtx, lbl_8053FA94, lbl_8053FA94, lbl_8053FA98);
        params.mMtx = &mtx;
        self->mPos.z -= lbl_8046A238[self->unk_0x350].unk_0x10;
    }
    if (self->mLayer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_8046A458);
        fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_8053FA94, lbl_8053FA94, &params);
    }
    if (self->mLayer == 8) {
        Vec3f pos;

        fn_801CD0D0(&self->mPos, &pos);
        fn_801EF574(lbl_8046A458, index, &pos, &params);
    }
    fn_80307AC8(self->mId, self->mLayer, &self->mPos, index, 0, arg5, -1);
}

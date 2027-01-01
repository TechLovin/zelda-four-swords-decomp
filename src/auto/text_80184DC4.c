// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

// Vec3f seen as a pair and a single
typedef struct PairedVec3f {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} PairedVec3f;

typedef struct UnkActor_80184DC4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x260 - 0x18];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x294 - 0x268];
    /* 0x294 */ Vec3f unk_0x294[9];
} UnkActor_80184DC4;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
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
} UnkDrawParams;

extern const char lbl_80466ED8[];
extern const f32 lbl_8053DF40; // 1.0f

void fn_801F06F0(UnkActor_80184DC4* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    const PairedVec3f* from = (const PairedVec3f*)src;
    PairedVec3f* to = (PairedVec3f*)dst;
    f32 z = from->z;

    to->xy = from->xy;
    to->z = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10 = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->mMtx = NULL;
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

void fn_80184DC4(UnkActor_80184DC4* self) {
    UnkDrawParams params;
    Vec3f pos;
    s32 i;

    UnkDrawParams_init(&params);
    i = 0;
    Vec3f_copy(&pos, &self->mPos);
    if (self->unk_0x260 >= 0) {
        i = 1;
    }
    for (; i < 9; i++) {
        self->mPos.x = self->unk_0x294[i].x;
        self->mPos.y = self->unk_0x294[i].y;
        self->mPos.z = self->unk_0x294[i].z;
        params.unk_0x20 = 0;
        params.unk_0x1D = -1;
        fn_801F06F0(self, lbl_80466ED8, 0x13B, 1.0f, 1.0f, &params, 7);
    }
    self->mPos.x = pos.x;
    self->mPos.y = pos.y;
    self->mPos.z = pos.z;
    params.unk_0x20 = 0;
    params.unk_0x1D = 0;
    fn_801F06F0(self, lbl_80466ED8, self->unk_0x264 + 0x134, 1.0f, 1.0f, &params, 0);
}

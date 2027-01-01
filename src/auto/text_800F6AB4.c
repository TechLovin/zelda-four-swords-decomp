// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_800F6AB4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230; // state
    /* 0x234 */ u8 unk_0x234;  // index into the frame tables
    /* 0x235 */ u8 unk_0x235;  // animation frame
    /* 0x236 */ u8 unk_0x236[0x244 - 0x236];
    /* 0x244 */ s32 mRupees;
    /* 0x248 */ u8 unk_0x248[0x260 - 0x248];
    /* 0x260 */ f32 unk_0x260; // draw offset
    /* 0x264 */ f32 unk_0x264;
} UnkActor_800F6AB4;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F02BC.
typedef struct UnkDrawParams {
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
} UnkDrawParams;

extern const char lbl_80463710[]; /* "enemy_both2_sob.bin" */
extern const char lbl_80463724[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053BF30;    // 1.0f
extern const f32 lbl_8053BF3C;    // 0.3f
extern const f32 lbl_8053BF40;    // 600.0f
extern const f32 lbl_8053BF44;    // 1.3f
extern const f32 lbl_8053BF48;    // 0.0f

// first animation frames (lbl_8049C518)
static s32 sBaseFrames0[4] = { 0x11, 0x15, 0x19, 0x1D };
static s32 sBaseFramesDefault[4] = { 0x285, 0x293, 0x28C, 0x29A };
static s32 sBaseFrames2[4] = { 0x2A1, 0x2A9, 0x2A5, 0x2AD };

void fn_801F02BC(UnkActor_800F6AB4* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = y;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = z;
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

void fn_800F6AB4(UnkActor_800F6AB4* self) {
    UnkDrawParams params;
    Mtx mtx;
    f32 scale;

    UnkDrawParams_init(&params);
    switch (self->unk_0x230) {
        case 0:
            fn_801F02BC(self, lbl_80463710, self->unk_0x235 + sBaseFrames0[self->unk_0x234], lbl_8053BF30, lbl_8053BF30, &params, 0, 0, 0);
            break;
        case 2:
            self->mPos.x += self->unk_0x260;
            self->mPos.y += self->unk_0x264;
            fn_801F02BC(self, lbl_80463724, self->unk_0x235 + sBaseFrames2[self->unk_0x234], lbl_8053BF30, lbl_8053BF30, &params, 7, 0, 0);
            self->mPos.x -= self->unk_0x260;
            self->mPos.y -= self->unk_0x264;
            break;
        default:
            // the more rupees, the wider
            scale = lbl_8053BF3C * (self->mRupees / lbl_8053BF40) + lbl_8053BF30;
            if (scale > lbl_8053BF44) {
                scale = lbl_8053BF44;
            }
            Mtx_clearTranslation(mtx);
            Mtx_setScale(mtx, scale, lbl_8053BF30, scale);
            params.mMtx = &mtx;
            fn_801F02BC(self, lbl_80463724, self->unk_0x235 + sBaseFramesDefault[self->unk_0x234], lbl_8053BF30, lbl_8053BF30, &params, 7, 0, 0);
            break;
        case 4:
            break;
    }
}

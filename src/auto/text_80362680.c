// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma readonly_strings on

typedef f32 Mtx[3][4];

typedef struct UnkActor_80362680 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 mType;
    /* 0x23C */ u8 unk_0x23C[0x258 - 0x23C];
    /* 0x258 */ s32 mFileIndex; /* which sprite file is drawn */
    /* 0x25C */ u8 unk_0x25C[0x264 - 0x25C];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ u8 unk_0x268[0x26C - 0x268];
    /* 0x26C */ s32 mTexture; /* first frame of the animation */
    /* 0x270 */ u8 unk_0x270[0x278 - 0x270];
    /* 0x278 */ u8 mMirrored;
} UnkActor_80362680;

typedef union UnkColor {
    s32 rgba;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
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
} UnkDrawParams;

extern const char lbl_80474BD4[]; /* "enemy_gc_sob.bin", then "enemy_both_sob.bin" at 0x14 */
extern const char lbl_80474BFC[]; /* "enemy_both2_sob.bin" */

// Tables of this actor's original file; its other functions use them from their own files.
/* textures by type and direction */
const s32 lbl_80474320[19][4] = {
    { 0x3AC, 0x3B0, 0x3A8, 0x3A4 },
    { 0x39C, 0x3A0, 0x398, 0x394 },
    { 0x3C0, 0x3BA, 0x3B4, 0x3C6 },
    { 0x436, 0x438, 0x434, 0x432 },
    { 0x484, 0x486, 0x482, 0x480 },
    { 0x490, 0x492, 0x48E, 0x48C },
    { 0x49C, 0x49E, 0x49A, 0x498 },
    { 0x4AA, 0x4AC, 0x4A8, 0x4A6 },
    { 0x4BC, 0x4BE, 0x4BA, 0x4B8 },
    { 0x4CA, 0x4CC, 0x4C8, 0x4C6 },
    { 0x4D8, 0x4DA, 0x4D6, 0x4D4 },
    { 0x4E6, 0x4E8, 0x4E4, 0x4E2 },
    { 0x4F4, 0x4F6, 0x4F2, 0x4F0 },
    { 0x502, 0x504, 0x500, 0x4FE },
    { 0x50E, 0x510, 0x50C, 0x50A },
    { 0x51A, 0x51C, 0x518, 0x516 },
    { 0x528, 0x52A, 0x526, 0x524 },
    { 0x534, 0x536, 0x532, 0x530 },
    { 0x382, 0x384, 0x380, 0x37E },
};
/* frame durations by type */
const s32 lbl_80474450[21][2] = {
    { 20, 2 }, { 20, 2 }, { 12, 2 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 },
    { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 },
    { 15, 0 }, { 15, 0 }, { 15, 0 }, { 20, 0 }, { 20, 0 }, { 20, 0 }, { 15, 2 },
};
const f32 lbl_804744F8[5] = { 80.0f, 80.0f, 224.0f, 80.0f, 80.0f };
const f32 lbl_8047450C[5] = { 112.0f, 80.0f, 160.0f, 80.0f, 112.0f };
const f32 lbl_80474520[5] = { 144.0f, 80.0f, 96.0f, 80.0f, 144.0f };
const f32 lbl_80474534[5] = { 176.0f, 80.0f, 32.0f, 80.0f, 176.0f };
const s32 lbl_80474548[5][4] = {
    { 0x353, 0x356, 0x350, 0x34D },
    { 0x388, 0x38B, 0x385, 0x382 },
    { 0x361, 0x364, 0x35E, 0x35B },
    { 0x36F, 0x372, 0x36C, 0x369 },
    { 0x34B, 0x388, 0x359, 0x367 },
};
const s32 lbl_80474598[4] = { 6, 9, 3, 0 };
const s32 lbl_804745A8[4] = { 0x38E, 0x391, 0x38B, 0x388 };
const s32 lbl_804745B8[150] = {
    0x3C0, 0x3BA, 0x3B4, 0x3C6,
    0x2C4, 0x2C6, 0x2C2, 0x2C0,
    0x100, 0x102, 0x0FE, 0x0FC,
    0x0F0, 0x0F2, 0x0EE, 0x0EC,
    0x0F8, 0x0FA, 0x0F6, 0x0F4,
    0x0D3, 0x0DB, 0x0CB, 0x0C3,
    0x386, 0x347, 0x3CE, 0x3D0,
    0x37A, 0x37C, 0x37F, 0x3C8,
    0x3CA, 0x3CC, 0x3D2, 0x3D4,
    0x3D7, 0x3DA, 0x398, 0x3FA,
    0x34A, 0x3F9, 0x3FB,
    0x2D6, 0x2D8, 0x2D4, 0x2D2,
    0x2EA, 0x2EC, 0x2E8, 0x2E6,
    0x087, 0x08B, 0x083, 0x07F,
    0x077, 0x07B, 0x073, 0x06F,
    0x053, 0x056, 0x050, 0x04D,
    0x436, 0x438, 0x434, 0x432,
    0x478, 0x47C,
    0x484, 0x486, 0x482, 0x480,
    0x490, 0x492, 0x48E, 0x48C,
    0x49C, 0x49E, 0x49A, 0x498,
    0x4AA, 0x4AC, 0x4A8, 0x4A6,
    0x4BC, 0x4BE, 0x4BA, 0x4B8,
    0x4CA, 0x4CC, 0x4C8, 0x4C6,
    0x4D8, 0x4DA, 0x4D6, 0x4D4,
    0x4E6, 0x4E8, 0x4E4, 0x4E2,
    0x4F4, 0x4F6, 0x4F2, 0x4F0,
    0x502, 0x504, 0x500, 0x4FE,
    0x50E, 0x510, 0x50C, 0x50A,
    0x51A, 0x51C, 0x518, 0x516,
    0x528, 0x52A, 0x526, 0x524,
    0x534, 0x536, 0x532, 0x530,
    0x120, 0x122, 0x125, 0x124, 0x126, 0x128, 0x12B, 0x12A, 0x12C, 0x132,
    0x138, 0x13A, 0x146, 0x148, 0x14A, 0x14C, 0x152, 0x154, 0x130, 0x475,
    0x382, 0x384, 0x380, 0x37E, 0x537,
};
/* animations: durations end with a negative value, each followed by its frames */
const s8 lbl_80474810[9] = { 8, 8, 8, 8, 8, 8, 8, 8, -1 };
const s8 lbl_8047481C[23] = { 5, 5, 5, 5, 5, 5, 5, 5, 10, 15, 15, 5, 5, 5, 5, 5, 5, 5, 5, 10, 15, 15, -1 };
const s8 lbl_80474834[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
const s8 lbl_80474840[23] = { 0, 1, 0, 1, 0, 1, 0, 1, 0, 3, 2, 4, 5, 4, 5, 4, 5, 4, 5, 4, 3, 2, 0 };
const s32 lbl_80474858[4] = { 0x3BF, 0x3C2, 0x3BC, 0x3B9 };
/* probably several tables, their borders are unknown */
const u8 lbl_80474868[484] = {
    0, 0, 0, 0, 13, 13, 13, 13, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 2, 2, 2, 2, 1, 3, 4, 4, 8, 5, 5, 8,
    6, 6, 8, 7, 7, 9, 10, 10, 10, 10, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 11, 11, 11, 11, 11, 11, 11, 11, 12, 12, 12, 12, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
    8, 8, 10, 10, 8, 8, 10, 10, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 0, 8, 8, 8, 8, 8, 0, 0, 0, 3, 2, 8, 4,
    2, 4, 2, 4, 2, 22, 1, 2, 4, 2, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 1, 3, 1, 1, 1, 3, 3, 1, 3, 3, 1, 3,
    3, 4, 5, 5, 5, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6,
    6, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 5, 5,
    1, 1, 5, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
    1, 1, 1, 1, 1, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 2, 2, 2, 2,
    0, 0, 0, 0,
};
const f32 lbl_80474A4C[4] = { 0.9f, 1.0f, 0.8f, 0.7f };
const s32 lbl_80474A5C[15] = { 0x38B, 0x388, 0x38E, 0, 1, 2, 1, 9, 7, 9, 7, 10, 7, 10, 7 };
const s32 lbl_80474A98[16] = { 4, 4, 6, 4, 4, 4, 6, 4, 4, 4, 6, 4, 4, 4, 6, 4 }; /* frame durations */
/* frames, by direction */
const s32 lbl_80474AD8[2][16] = {
    { 0, 1, 2, 3, 9, 6, 7, 8, 0, 1, 2, 3, 9, 6, 7, 8 },
    { 5, 6, 7, 8, 4, 1, 2, 3, 5, 6, 7, 8, 4, 1, 2, 3 },
};
const s32 lbl_80474B58[4] = { 0x3A9, 0x3B1, 0x3A1, 0x399 };
const s32 lbl_80474B68[8] = { 3, 3, 4, 3, 3, 3, 4, 3 };
const s32 lbl_80474B88[6] = { 7, 10, 10, 7, 10, 10 };
const s32 lbl_80474BA0[6] = { 0, 1, 2, 0, 3, 4 };
const f32 lbl_80474BB8[3] = { 6.0f, 8.0f, 6.0f }; /* y offsets of directions 5 to 7 */
const s32 lbl_80474BC4[4] = { 0, 1, 0, 2 };

extern const f32 lbl_80542B0C;    /* 0.0f */
extern const f32 lbl_80542B10;    /* 1.0f */
extern const f32 lbl_80542B5C;    /* -1.0f */

void fn_801F06F0(UnkActor_80362680* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = lbl_80542B0C;
    mtx[1][3] = lbl_80542B0C;
    mtx[2][3] = lbl_80542B0C;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_80542B0C;
    mtx[0][2] = lbl_80542B0C;
    mtx[1][0] = lbl_80542B0C;
    mtx[1][1] = y;
    mtx[1][2] = lbl_80542B0C;
    mtx[2][0] = lbl_80542B0C;
    mtx[2][1] = lbl_80542B0C;
    mtx[2][2] = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.rgba = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.rgba = -1;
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

void fn_80362680(UnkActor_80362680* self) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    params.unk_0x1F = 0;
    if (self->mState == 0x10 || self->mState == 8) {
        params.unk_0x1D = 1;
    }
    if (self->mState == 4) {
        if (self->mType == 0x1D || self->mType == 0x1E) {
            params.unk_0x26 = 0;
        }
        if (self->mType >= 0x26 && self->mType <= 0x29) {
            params.mPaletteMap.unk_0x10.c.a = 0x66;
        }
    }
    if (self->mMirrored == TRUE) {
        Mtx_clearTranslation(mtx);
        Mtx_setScale(mtx, lbl_80542B5C, lbl_80542B10, lbl_80542B10);
        params.mMtx = &mtx;
    }
    if (self->mFileIndex == 0) {
        fn_801F06F0(self, lbl_80474BD4, self->mTexture + self->mFrame, lbl_80542B10, lbl_80542B10, &params, 7);
    } else if (self->mFileIndex == 1) {
        fn_801F06F0(self, lbl_80474BD4 + 0x14, self->mTexture + self->mFrame, lbl_80542B10, lbl_80542B10, &params, 7);
    } else if (self->mFileIndex == 2) {
        fn_801F06F0(self, lbl_80474BFC, self->mTexture + self->mFrame, lbl_80542B10, lbl_80542B10, &params, 7);
    }
}

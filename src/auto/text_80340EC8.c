// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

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

typedef struct UnkActor_80340EC8 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 unk_0x23C; // sprite index
    /* 0x240 */ u8 unk_0x240[0x250 - 0x240];
    /* 0x250 */ f32 unk_0x250; // horizontal sprite scale
} UnkActor_80340EC8;

extern const char lbl_80471EC8[]; /* "player_sob.bin" */
extern const f32 lbl_805422B8;    /* 3.0f */
extern const f32 lbl_805422BC;    /* 2.0f */
extern const f32 lbl_805422C0;    /* 0.0f */
extern const f32 lbl_805422C4;    /* 1.0f */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void fn_801F06F0(UnkActor_80340EC8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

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

void fn_80340EC8(UnkActor_80340EC8* self) {
    if (self->mState == 8 || self->mState == 11) {
        UnkDrawParams params;
        Mtx mtx;

        UnkDrawParams_init(&params);
        fn_80046898(mtx);
        params.unk_0x2E = 0x40;
        if (self->mState == 8) {
            f32 scaleX = self->unk_0x250;
            f32 scaleY = lbl_805422B8 - lbl_805422BC * scaleX;

            Mtx_setScale(mtx, scaleX, scaleY, scaleY);
        } else {
            f32 scaleX = self->unk_0x250;
            f32 scaleY = lbl_805422BC - scaleX;

            Mtx_setScale(mtx, scaleX, scaleY, scaleY);
        }
        params.mMtx = &mtx;
        fn_801F06F0(self, lbl_80471EC8, self->unk_0x23C, lbl_805422C4, lbl_805422C4, &params, 7);
    } else if (self->mState >= 4 && self->mState <= 7) {
        fn_801F06F0(self, lbl_80471EC8, self->unk_0x23C, lbl_805422C4, lbl_805422C4, NULL, 7);
    }
}

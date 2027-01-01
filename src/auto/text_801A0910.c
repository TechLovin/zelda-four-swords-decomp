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

typedef struct UnkActor_801A0910 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x264 - 0x18];
    /* 0x264 */ s32 unk_0x264; /* index of the texture to draw */
    /* 0x268 */ u8 unk_0x268[0x26C - 0x268];
    /* 0x26C */ s32 unk_0x26C; /* shown on the volleyball screen */
    /* 0x270 */ u8 unk_0x270[0x2C4 - 0x270];
    /* 0x2C4 */ s32 mTimer; /* in frames */
    /* 0x2C8 */ u8 unk_0x2C8[0x324 - 0x2C8];
    /* 0x324 */ f32 mScaleX;
    /* 0x328 */ f32 mScaleY;
    /* 0x32C */ u8 unk_0x32C[0x33C - 0x32C];
    /* 0x33C */ f32 unk_0x33C;
} UnkActor_801A0910;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801EFD34.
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

/* see text_8044B4B8.c */
typedef struct UnkVolleyballScreen {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s16 unk_0x10;
    /* 0x12 */ u8 mSeconds;
    /* 0x13 */ u8 mHundredths;
    /* 0x14 */ u8 mFlags; /* 1: unk_0x10 was set, 2: the time was set */
} UnkVolleyballScreen;

extern const char* lbl_804A2BE4[]; /* texture names */
extern UnkVolleyballScreen* lbl_8053AF28;

void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_801EFD34(UnkActor_801A0910* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);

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

static inline void UnkVolleyballScreen_setUnk10(u8 value) {
    lbl_8053AF28->unk_0x10 = value;
    lbl_8053AF28->mFlags |= 1;
}

static inline void UnkVolleyballScreen_setTime(u8 seconds, u8 hundredths) {
    lbl_8053AF28->mSeconds = seconds;
    lbl_8053AF28->mHundredths = hundredths;
    lbl_8053AF28->mFlags |= 2;
}

void fn_801A0910(UnkActor_801A0910* self) {
    UnkDrawParams params;
    Mtx mtx;
    f32 y;

    UnkDrawParams_init(&params);
    y = self->mPos.y;
    Mtx_clearTranslation(mtx);
    Mtx_setScale(mtx, self->mScaleX, self->mScaleY, self->mScaleY);
    params.mMtx = &mtx;
    self->mPos.y = y + (self->unk_0x33C - 16.0f);
    fn_801EFD34(self, fn_804032E8('TIMG', lbl_804A2BE4[self->unk_0x264]), &params, 7, 0.0f, -2.0f, 0.0f);
    self->mPos.y = y;

    if (self->mTimer >= 0) {
        f32 frames;

        UnkVolleyballScreen_setUnk10(self->unk_0x26C);
        frames = self->mTimer % 60;
        UnkVolleyballScreen_setTime(self->mTimer / 60, 100.0f * frames / 60.0f);
    }
}

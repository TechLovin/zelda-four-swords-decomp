// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef f32 Mtx[3][4];

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x23C - 0x13C];
    /* 0x23C */ s32 unk_0x23C; // animation frame
    /* 0x240 */ u8 unk_0x240[0x250 - 0x240];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s16 mAngle;
    /* 0x256 */ u8 unk_0x256[0x274 - 0x256];
    /* 0x274 */ s32 mDirection;
} UnkActor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0 and fn_801EF830.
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

#pragma cplusplus on

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const char lbl_804742F4[];  /* "enemy_gc_sob.bin" */
extern const u16 lbl_805429F8[4];  /* angle by direction */
extern const f32 lbl_80542A00;     /* 0.0f */
extern const f32 lbl_80542A40;     /* 1.0f */
extern const f32 lbl_80542A4C;     /* 580.0f */
extern const f32 lbl_80542A50;     /* 740.0f */
extern const f32 lbl_80542A54;     /* 952.0f */

void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_80361424(UnkActor* self);
}

/* sets the 3x3 part to a rotation around the y axis */
static inline void Mtx_setRotationY(Mtx mtx, u16 angle) {
    f32 sin = lbl_8052EBC0[angle >> 5].sin;
    f32 cos = lbl_8052EBC0[angle >> 5].cos;

    mtx[1][1] = 1.0f;
    mtx[0][0] = cos;
    mtx[0][2] = sin;
    mtx[2][0] = -sin;
    mtx[2][2] = cos;
    mtx[0][1] = mtx[1][0] = mtx[1][2] = mtx[2][1] = 0.0f;
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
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

void fn_80361424(UnkActor* self) {
    UnkDrawParams params;
    Mtx mtx;
    u8 isHidden;
    s32 index;

    UnkDrawParams_init(&params);
    isHidden = FALSE;
    if (self->unk_0x250 == 1) {
        if (self->mPos.y >= lbl_80542A4C && self->mPos.y < lbl_80542A50) {
            params.unk_0x1C = 0;
            params.unk_0x1D = 1;
            isHidden = FALSE;
        } else if (self->mPos.y >= lbl_80542A50 && self->mPos.y < lbl_80542A54) {
            params.unk_0x1C = 1;
            params.unk_0x1D = 2;
            isHidden = TRUE;
        } else {
            params.unk_0x1C = 1;
            params.unk_0x1D = 2;
            isHidden = FALSE;
        }
    } else if (self->unk_0x250 == 0x10) {
        params.unk_0x1D = 2;
    } else if (self->unk_0x250 == 0) {
        params.unk_0x1C = 1;
        params.unk_0x1D = 2;
    }
    params.unk_0x1F = 0;
    Mtx_setRotationY(mtx, (u16)self->mAngle - lbl_805429F8[self->mDirection]);
    Mtx_clearTranslation(mtx);
    params.mMtx = &mtx;
    if (!isHidden) {
        fn_801F06F0(self, lbl_804742F4, self->unk_0x23C + 0x3E0, lbl_80542A40, lbl_80542A40, &params, 7);
    } else {
        fn_801F06F0(self, lbl_804742F4, self->unk_0x23C + 0x3E0, lbl_80542A40, lbl_80542A40, &params, -1);
        params.unk_0x1C = 0;
        params.unk_0x1D = -1;
        index = self->unk_0x23C + 0x3E0;
        if (self->unk_0x138 == NULL) {
            fn_801EF830(self->mLayer, &self->mPos, &params, 0x407, lbl_804742F4, index, 0);
        }
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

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

typedef struct UnkActor_8033FA00 {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ u8 unk_0x24C[0x280 - 0x24C];
    /* 0x280 */ s32 unk_0x280; // animation frame
    /* 0x284 */ u8 unk_0x284[0x2B4 - 0x284];
    /* 0x2B4 */ f32 unk_0x2B4; // scale
} UnkActor_8033FA00;

extern const char lbl_80471EB0[]; /* "enemy_gc_sob.bin" */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void fn_801BA670(UnkActor_8033FA00* self);
void fn_801F06F0(UnkActor_8033FA00* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
/* builds a scale / rotation / translation matrix */
void fn_8033FC4C(Mtx mtx, const Vec3f* scale, const Vec3f* rotation, const Vec3f* translation);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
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

void fn_8033FA00(UnkActor_8033FA00* self) {
    UnkDrawParams params;
    Mtx mtx;
    Vec3f pos;
    Vec3f scale;
    Vec3f rotation;

    fn_801BA670(self);
    UnkDrawParams_init(&params);
    params.unk_0x20 = 0;
    params.unk_0x21 = 1;
    params.unk_0x1C = 0;
    fn_80046898(mtx);
    pos.x = pos.y = pos.z = 0.0f;
    if (self->unk_0x248 != 0) {
        switch (self->unk_0x280) {
            case 0:
            case 4:
                params.unk_0x1D = 1;
                pos.z = 20.0f;
                break;
            case 1:
            case 3:
            case 5:
            case 7:
                params.unk_0x1D = 1;
                pos.z = 18.5f;
                break;
            case 2:
            case 6:
                params.unk_0x1D = 1;
                pos.z = 17.5f;
                break;
            case 8:
                params.unk_0x1D = 0;
                pos.z = 5.0f;
                break;
            default:
                if (self->unk_0x248 == 2 || self->unk_0x248 == 5) {
                    params.unk_0x1D = 0;
                } else {
                    params.unk_0x1D = -1;
                }
                break;
        }
    } else {
        params.unk_0x1D = -1;
    }
    Vec3f_set(&rotation, 0.0f, 0.0f, 0.0f);
    Vec3f_set(&scale, self->unk_0x2B4, self->unk_0x2B4, self->unk_0x2B4);
    fn_8033FC4C(mtx, &scale, &rotation, &pos);
    params.mMtx = &mtx;
    fn_801F06F0(self, lbl_80471EB0, 0x173, 1.0f, 1.0f, &params, -1);
}

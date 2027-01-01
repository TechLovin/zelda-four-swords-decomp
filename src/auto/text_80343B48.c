// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum += b;
    return sum;
}

/* same actor as in text_803450AC.c */
struct UnkActor_80343B48 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0xC];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x10];
    /* 0x254 */ s32 unk_0x254[7];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ u8 unk_0x278[0x2C];
    /* 0x2A4 */ Vec3f unk_0x2A4[7]; // [0]: position, the others are relative to it
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_801F06F0.
struct UnkDrawParams {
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
};

extern "C" {
extern const char lbl_80471FE0[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_80542350;    /* 0.0f */
extern const f32 lbl_80542354;    /* 0.1f */
extern const f32 lbl_80542358;    /* 1.0f */

void fn_801F06F0(UnkActor_80343B48* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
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
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80343B48(UnkActor_80343B48* self) {
    UnkDrawParams params;
    s32 i;

    UnkDrawParams_init(&params);
    params.unk_0x1D = -1;
    params.unk_0x1C = 1;
    if (self->unk_0x274 == 2) {
        params.unk_0x20 = 0;
    }
    if (self->unk_0x230 != 0) {
        for (i = 0; i < 7; i++) {
            if (i > 0) {
                self->mPos = self->unk_0x2A4[i] + self->unk_0x2A4[0];
            }
            if (self->mPos.z <= lbl_80542350) {
                self->mPos.z = lbl_80542354;
            }
            fn_801F06F0(self, lbl_80471FE0, self->unk_0x240 + self->unk_0x254[0] + 0x1CC, lbl_80542358, lbl_80542358, &params, 1);
        }
        self->mPos = self->unk_0x2A4[0];
        if (self->unk_0x274 == 2 && self->mPos.z <= lbl_80542350) {
            self->mPos.z = lbl_80542354;
        }
    }
}
#pragma cplusplus reset

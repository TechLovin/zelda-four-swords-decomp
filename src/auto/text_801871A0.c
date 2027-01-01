// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef f32 Mtx[3][4];

extern const char lbl_80466EF0[];
extern const char lbl_80466EFC[];
extern const char lbl_80466F08[];
extern const char lbl_80466F14[];
extern const char lbl_80466F20[];
extern const char lbl_80466F2C[];
extern const char lbl_80466F38[];
extern const char lbl_80466F48[];
extern const char lbl_80466F58[];
extern const char lbl_80466F6C[];
extern const char lbl_80466F80[];
extern const char lbl_80466F94[];
extern const char lbl_80466FA4[];
extern const char lbl_80466FB4[];
extern const char lbl_80466FC4[];
extern const char lbl_80466FD4[];
extern const char lbl_80466FE4[];
extern const char lbl_80466FF4[];
extern const char lbl_80467004[];
extern const char lbl_80467014[];
extern const char lbl_80467024[];
extern const char lbl_80467034[];
extern const char lbl_80467044[];
extern const char lbl_80467054[];

// Tables of this actor's original file.
f32 lbl_804A1960[3][4] = { { 0.0f, 255.0f, 0.0f, 255.0f }, { 0.0f, 0.0f, 0.0f, 128.0f }, { 255.0f, 200.0f, 0.0f, 200.0f } };
s32 lbl_804A1990[24] = { 4, 4, 4, 4, 2, 4, 2, 2, 2, 2, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 8, 4 };
u16 lbl_804A19F0[16] = { 0x374, 0x375, 0x378, 0x379, 0x372, 0x373, 0x376, 0x377, 0x368, 0x369, 0x36C, 0x36D, 0x366, 0x367, 0x36A, 0x36B };
// Texture names by frame, one table per animation, and the draw offsets of the second one.
const char* lbl_804A1A10[6] = { lbl_80466EF0, lbl_80466EFC, lbl_80466F08, lbl_80466F14, lbl_80466F20, lbl_80466F2C };
Vec2f lbl_804A1A28[5] = { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { -21.0f, 0.0f }, { 21.0f, 0.0f }, { 21.0f, 0.0f } };
const char* lbl_804A1A50[5] = { lbl_80466F38, lbl_80466F48, lbl_80466F58, lbl_80466F6C, lbl_80466F80 };
const char* lbl_804A1A64[8] = { lbl_80466F94, lbl_80466FA4, lbl_80466FB4, lbl_80466FC4, lbl_80466FD4, lbl_80466FE4, lbl_80466FF4, lbl_80467004 };
const char* lbl_804A1A84[5] = { lbl_80467014, lbl_80467024, lbl_80467034, lbl_80467044, lbl_80467054 };

#pragma cplusplus on

struct UnkActor_801871A0 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x26C - 0x94];
    /* 0x26C */ s32 mFrame;
    /* 0x270 */ u8 unk_0x270[0x278 - 0x270];
    /* 0x278 */ s32 mAnimation;
    /* 0x27C */ u8 unk_0x27C[0x290 - 0x27C];
    /* 0x290 */ f32 mAlpha;
    /* 0x294 */ u8 unk_0x294[0x2C8 - 0x294];
    /* 0x2C8 */ f32 mScaleX;
    /* 0x2CC */ f32 mScaleY;
    /* 0x2D0 */ u8 unk_0x2D0[0x2EE - 0x2D0];
    /* 0x2EE */ s8 unk_0x2EE;
};

union UnkColor {
    s32 value;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } rgba;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_801EFD34.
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
void fn_801EFD34(UnkActor_801871A0* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_801871A0(UnkActor_801871A0* self);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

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

    self->unk_0x10.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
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

void fn_801871A0(UnkActor_801871A0* self) {
    UnkDrawParams params;
    Mtx mtx;
    Vec3f oldPos;
    void* texture;
    f32 offsetY;
    f32 offsetX;

    UnkDrawParams_init(&params);
    offsetX = offsetY = 0.0f;
    Vec3f_copy(&oldPos, &self->mPos);
    Mtx_clearTranslation(mtx);
    params.unk_0x1F = 0;
    if (self->unk_0x90 == 0 || self->unk_0x90 == 1) {
        self->mPos.z = 0.0f;
        switch (self->mAnimation) {
            case 0:
                texture = fn_804032E8('FGAN', lbl_804A1A10[self->mFrame]);
                break;
            case 1:
                texture = fn_804032E8('FGAN', lbl_804A1A50[self->mFrame]);
                offsetX = lbl_804A1A28[self->mFrame].x;
                offsetY = lbl_804A1A28[self->mFrame].y;
                break;
            case 2:
                texture = fn_804032E8('FGAN', lbl_804A1A64[self->mFrame]);
                offsetY = -21.0f;
                break;
            case 3:
                texture = fn_804032E8('FGAN', lbl_804A1A84[self->mFrame]);
                break;
        }

        // shadow
        params.unk_0x1D = -2;
        params.unk_0x1C = 0;
        params.mPaletteMap.unk_0x10.rgba.r = 0;
        params.mPaletteMap.unk_0x10.rgba.g = 0;
        params.mPaletteMap.unk_0x10.rgba.b = 0;
        params.mPaletteMap.unk_0x10.rgba.a = 0.39f * self->mAlpha;
        Mtx_setScale(mtx, 1.0f, 0.8f, 0.8f);
        params.mMtx = &mtx;
        fn_801EFD34(self, texture, &params, -1, offsetX, offsetY, 0.0f);

        self->mPos.x = oldPos.x;
        self->mPos.y = oldPos.y;
        self->mPos.z = oldPos.z;
        params.unk_0x1D = self->unk_0x2EE;
        params.unk_0x30 = 14;
        Mtx_setScale(mtx, self->mScaleX, self->mScaleY, self->mScaleY);
        params.mMtx = &mtx;
        params.mPaletteMap.unk_0x10.rgba.r = 255;
        params.mPaletteMap.unk_0x10.rgba.g = 255;
        params.mPaletteMap.unk_0x10.rgba.b = 255;
        params.mPaletteMap.unk_0x10.rgba.a = self->mAlpha;
        fn_801EFD34(self, texture, &params, -1, offsetX, offsetY, 0.0f);
    }
}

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

typedef struct UnkEffectIds_804A1210 {
    /* 0x0 */ u16 unk_0x0;
    /* 0x2 */ u16 unk_0x2;
} UnkEffectIds_804A1210;

extern const char lbl_804668C0[];
extern const char lbl_804668CC[];
extern const char lbl_804668D8[];
extern const char lbl_804668E4[];
extern const char lbl_804668F0[];
extern const char lbl_804668FC[];
extern const char lbl_80466908[];
extern const char lbl_80466918[];
extern const char lbl_80466928[];
extern const char lbl_8046693C[];
extern const char lbl_80466950[];
extern const char lbl_80466964[];
extern const char lbl_80466974[];
extern const char lbl_80466984[];
extern const char lbl_80466994[];
extern const char lbl_804669A4[];
extern const char lbl_804669B4[];
extern const char lbl_804669C4[];
extern const char lbl_804669D4[];
extern const char lbl_804669E4[];
extern const char lbl_804669F4[];
extern const char lbl_80466A04[];
extern const char lbl_80466A14[];
extern const char lbl_80466A24[];

// Tables of this actor's original file (probably one file with text_8017E640.c).
UnkEffectIds_804A1210 lbl_804A1210[2][4] = {
    { { 0x374, 0x375 }, { 0x378, 0x379 }, { 0x372, 0x373 }, { 0x376, 0x377 } },
    { { 0x368, 0x369 }, { 0x36C, 0x36D }, { 0x366, 0x367 }, { 0x36A, 0x36B } },
};
s32 lbl_804A1230[24] = { 4, 4, 4, 4, 2, 4, 2, 2, 2, 2, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 8, 4 };
// Texture names by frame, one table per animation, and the draw offsets of the second one.
const char* lbl_804A1290[6] = { lbl_804668C0, lbl_804668CC, lbl_804668D8, lbl_804668E4, lbl_804668F0, lbl_804668FC };
Vec2f lbl_804A12A8[5] = { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { -21.0f, 0.0f }, { 21.0f, 0.0f }, { 21.0f, 0.0f } };
const char* lbl_804A12D0[5] = { lbl_80466908, lbl_80466918, lbl_80466928, lbl_8046693C, lbl_80466950 };
const char* lbl_804A12E4[8] = { lbl_80466964, lbl_80466974, lbl_80466984, lbl_80466994, lbl_804669A4, lbl_804669B4, lbl_804669C4, lbl_804669D4 };
const char* lbl_804A1304[5] = { lbl_804669E4, lbl_804669F4, lbl_80466A04, lbl_80466A14, lbl_80466A24 };

#pragma cplusplus on

struct UnkActor_8017C078 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x268 - 0x94];
    /* 0x268 */ s32 mFrame;
    /* 0x26C */ u8 unk_0x26C[0x27C - 0x26C];
    /* 0x27C */ s32 mAnimation;
    /* 0x280 */ u8 unk_0x280[0x290 - 0x280];
    /* 0x290 */ f32 mAlpha;
    /* 0x294 */ u8 unk_0x294[0x2AC - 0x294];
    /* 0x2AC */ Vec3f mScale;
    /* 0x2B8 */ u8 unk_0x2B8[0x2BA - 0x2B8];
    /* 0x2BA */ s8 unk_0x2BA;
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
void fn_801EFD34(UnkActor_8017C078* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_8017C078(UnkActor_8017C078* self);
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

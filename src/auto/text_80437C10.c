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

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_802F745C.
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

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1C4];
    /* 0x1C4 */ Vec3f unk_0x1C4[4]; // set by fn_80402FBC
    /* 0x1F4 */ u8 unk_0x1F4[0x236 - 0x1F4];
    /* 0x236 */ u8 unk_0x236; // bit per entry of unk_0x1C4 that has been set
} UnkStruct_80529DEC;

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ f32 unk_0x30; // scale of the textures and effects
    /* 0x34 */ u8 unk_0x34[0x40C - 0x34];
} UnkStruct_8050DB0C;

// Updated by fn_80437F78.
typedef struct UnkActor_80437F78 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x240 - 0x8];
    /* 0x240 */ u8 mDirections[4]; // 0: y increases, 1: y decreases, 0xFF: not chosen yet
} UnkActor_80437F78;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const char* lbl_804B16C0[4]; /* texture names, direction 0 */
extern const char* lbl_804B16D0[4]; /* texture names, direction 1 */
extern const f32 lbl_80543C08;      /* 0.0f */

f64 fn_8006FCD4(f64 x); /* cos */
f64 fn_8007023C(f64 x); /* sin */
void fn_802F745C(void* arg0, const Vec3f* pos, void* texture, UnkDrawParams* params); /* draws a texture at pos */
void* fn_804030C4(u32 type, const char* name); /* gets a resource from the archive */

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

static inline void Mtx_setTranslation(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][3] = x;
    mtx[1][3] = y;
    mtx[2][3] = z;
}

/* sets the 3x3 part to a rotation around x, y, then z, scaled */
static inline void Mtx_setRotationScale(Mtx mtx, f32 x, f32 y, f32 z, f32 scale) {
    f32 cosXcosZ, cosXsinZ, sinXsinY;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinf(x);
    sinY = sinf(y);
    sinZ = sinf(z);
    cosX = cosf(x);
    cosY = cosf(y);
    cosZ = cosf(z);
    cosXcosZ = cosX * cosZ;
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;

    mtx[0][0] = scale * (cosY * cosZ);
    mtx[1][0] = scale * (cosY * sinZ);
    mtx[2][0] = scale * -sinY;
    mtx[0][1] = scale * (sinXsinY * cosZ - cosXsinZ);
    mtx[1][1] = scale * (sinXsinY * sinZ + cosXcosZ);
    mtx[2][1] = scale * (sinX * cosY);
    mtx[0][2] = scale * (cosXcosZ * sinY + sinX * sinZ);
    mtx[1][2] = scale * (cosXsinZ * sinY - sinX * cosZ);
    mtx[2][2] = scale * (cosX * cosY);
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

static inline u8 checkFlags(const u8* flags, u8 mask) {
    return (*flags & mask) ? TRUE : FALSE;
}

static inline void clearFlags(u8* flags, u8 mask) {
    *flags &= ~mask;
}

static inline void drawTexture(UnkActor_80437F78* self, const Vec3f* pos, void* texture, UnkDrawParams* params) {
    if (self->mLayer < 8) {
        fn_802F745C(lbl_8053AB10->unk_0x20, pos, texture, params);
    }
}

void fn_80437C10(UnkActor_80437F78* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 mask = 1 << i;

        if (checkFlags(&lbl_80529DEC.unk_0x236, mask)) {
            UnkDrawParams params;
            Mtx mtx;
            void* texture;
            f32 scale;

            UnkDrawParams_init(&params);
            params.unk_0x1D = 2;
            params.unk_0x1C = 2;
            params.unk_0x2D = 1;
            scale = lbl_8050DB0C.unk_0x30;
            Mtx_setRotationScale(mtx, lbl_80543C08, lbl_80543C08, lbl_80543C08, scale);
            Mtx_setTranslation(mtx, lbl_80543C08, lbl_80543C08, lbl_80543C08);
            params.mMtx = &mtx;
            if (self->mDirections[i] == 0) {
                texture = fn_804030C4('TIMG', lbl_804B16C0[i]);
                if (self->mLayer < 8) {
                    fn_802F745C(lbl_8053AB10->unk_0x20, &lbl_80529DEC.unk_0x1C4[i], texture, &params);
                }
            } else if (self->mDirections[i] == 1) {
                texture = fn_804030C4('TIMG', lbl_804B16D0[i]);
                if (self->mLayer < 8) {
                    fn_802F745C(lbl_8053AB10->unk_0x20, &lbl_80529DEC.unk_0x1C4[i], texture, &params);
                }
            }
            clearFlags(&lbl_80529DEC.unk_0x236, mask);
        } else {
            self->mDirections[i] = 0xFF;
        }
    }
}

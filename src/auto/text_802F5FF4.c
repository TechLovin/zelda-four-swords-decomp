/* Functions from 0x802F5FF4 to 0x802F6800, found by decomp-toolkit. */
#include "common.h"

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef union UnkColor {
    u32 rgba;
    struct {
        /* 0x0 */ u8 r;
        /* 0x1 */ u8 g;
        /* 0x2 */ u8 b;
        /* 0x3 */ u8 a;
    } c;
} UnkColor; // size 0x4

// entry i is the palette drawn in place of palette i
typedef struct UnkPaletteEntries {
    /* 0x00 */ u8 mEntries[16];
} UnkPaletteEntries; // size 0x10

// Optional parameters of the sprite draw functions.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteEntries mPalettes;
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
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
} UnkDrawParams; // size 0x3C

typedef struct UnkEffect {
    /* 0x00 */ s32 mType; // 0 if the entry is free
    /* 0x04 */ Vec3f mPos;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ Vec3f mDirection;
} UnkEffect; // size 0x28

typedef struct UnkSprite {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ UnkDrawParams mParams;
    /* 0x58 */ Mtx mMtx;
} UnkSprite; // size 0x88

typedef struct UnkDrawList {
    /* 0x0000 */ u8 unk_0x0[0xBF9C];
    /* 0xBF9C */ UnkEffect mEffects[16];
    /* 0xC21C */ u8 unk_0xC21C[0x4];
    /* 0xC220 */ UnkSprite unk_0xC220[32];
    /* 0xD320 */ s32 unk_0xD320; // used entries of unk_0xC220
    /* 0xD324 */ UnkSprite unk_0xD324[32];
    /* 0xE424 */ s32 unk_0xE424; // used entries of unk_0xD324
} UnkDrawList;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_805414F8; // 0.0f
extern const f32 lbl_8054151C; // 32.0f
extern const f32 lbl_80541520; // 0.5f
extern const f32 lbl_80541524; // 3.0f

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805414F8) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_80541520 * guess * (lbl_80541524 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 lengthSq = Vec3f_lengthSq(self);

    if (!(lengthSq <= lbl_8054151C * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(lengthSq));
    }
}

static inline void Mtx_copy(const Mtx src, Mtx dst) {
    __vec2x32float__ row0xy = *(const __vec2x32float__*)&src[0][0];
    __vec2x32float__ row0zw = *(const __vec2x32float__*)&src[0][2];
    __vec2x32float__ row1xy = *(const __vec2x32float__*)&src[1][0];
    __vec2x32float__ row1zw = *(const __vec2x32float__*)&src[1][2];
    __vec2x32float__ row2xy = *(const __vec2x32float__*)&src[2][0];
    __vec2x32float__ row2zw = *(const __vec2x32float__*)&src[2][2];

    *(__vec2x32float__*)&dst[0][0] = row0xy;
    *(__vec2x32float__*)&dst[0][2] = row0zw;
    *(__vec2x32float__*)&dst[1][0] = row1xy;
    *(__vec2x32float__*)&dst[1][2] = row1zw;
    *(__vec2x32float__*)&dst[2][0] = row2xy;
    *(__vec2x32float__*)&dst[2][2] = row2zw;
}

static inline void UnkColor_copy(UnkColor* self, const UnkColor* other) {
    self->c.r = other->c.r;
    self->c.g = other->c.g;
    self->c.b = other->c.b;
    self->c.a = other->c.a;
}

static inline void UnkDrawParams_copy(UnkDrawParams* self, const UnkDrawParams* other) {
    self->mPalettes = other->mPalettes;
    UnkColor_copy(&self->unk_0x10, &other->unk_0x10);
    UnkColor_copy(&self->unk_0x14, &other->unk_0x14);
    self->mMtx = other->mMtx;
    self->unk_0x1C = other->unk_0x1C;
    self->unk_0x1D = other->unk_0x1D;
    self->unk_0x1E = other->unk_0x1E;
    self->unk_0x1F = other->unk_0x1F;
    self->unk_0x20 = other->unk_0x20;
    self->unk_0x21 = other->unk_0x21;
    self->unk_0x22 = other->unk_0x22;
    self->unk_0x23 = other->unk_0x23;
    self->unk_0x24 = other->unk_0x24;
    self->unk_0x25 = other->unk_0x25;
    self->unk_0x26 = other->unk_0x26;
    self->unk_0x28 = other->unk_0x28;
    self->unk_0x2C = other->unk_0x2C;
    self->unk_0x2D = other->unk_0x2D;
    self->unk_0x2E = other->unk_0x2E;
    self->unk_0x30 = other->unk_0x30;
    self->unk_0x34 = other->unk_0x34;
    self->unk_0x38 = other->unk_0x38;
}

static inline void UnkPaletteEntries_init(UnkPaletteEntries* self) {
    u8 i;

    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteEntries_init(&self->mPalettes);
    self->unk_0x10.rgba = -1;
    self->unk_0x14.rgba = 0;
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

extern const f32 lbl_805414FC;
extern const f32 lbl_80541500;
f32 fn_802F5FF4(f32 x) {
    return 192.0f / (192.0f - (x >= 96.0f ? 96.0f : x));
}

void fn_802F601C(UnkDrawList* self, const Vec3f* __restrict pos, s32 type, const Vec3f* __restrict direction, f32 arg4, f32 arg5) {
    s32 minTimer = -1;
    s32 oldestIndex = 0;
    s32 index = -1;
    s32 i;
    UnkEffect* effect;
    f32 z;
    f32 y;
    f32 x;

    for (i = 0; i < 16; i++) {
        effect = &self->mEffects[i];
        if (effect->mType == 0) {
            index = i;
            break;
        }
        if (minTimer < 0 || minTimer > effect->mTimer) {
            minTimer = effect->mTimer;
            oldestIndex = i;
        }
    }
    if (index < 0) {
        index = oldestIndex;
    }

    x = pos->x;
    y = pos->y;
    z = pos->z;
    effect = &self->mEffects[index];
    effect->mType = type;
    Vec3f_set(&effect->mPos, x, y, z);
    effect->unk_0x14 = arg4;
    effect->unk_0x18 = arg5;
    switch (type) {
        case 2:
            effect->mTimer = 60;
            break;
        case 1:
            effect->mTimer = 5;
            break;
        case 3:
            effect->mTimer = 18;
            effect->mDirection.x = direction->x;
            effect->mDirection.y = direction->y;
            effect->mDirection.z = direction->z;
            Vec3f_normalize(&effect->mDirection);
            break;
        case 4:
            effect->mType = 5;
            effect->unk_0x14 = -effect->unk_0x14;
            effect->mTimer = 1;
            break;
        case 5:
            effect->mTimer = 1;
            break;
        case 6:
            effect->mTimer = 300;
            break;
    }
}

s32 fn_802F6298(UnkDrawList* self, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, const UnkDrawParams* params) {
    u8 added = FALSE;

    if (self->unk_0xE424 < 32) {
        UnkSprite* sprite;
        f32 z;
        f32 y;
        f32 x;

        x = pos->x;
        y = pos->y;
        z = pos->z;
        sprite = &self->unk_0xD324[self->unk_0xE424];
        sprite->mPos.x = x;
        sprite->mPos.y = y;
        sprite->mPos.z = z;
        sprite->unk_0xC = arg2;
        sprite->unk_0x10 = arg3;
        sprite->unk_0x14 = arg4;
        sprite->unk_0x18 = arg5;
        if (params != NULL) {
            UnkDrawParams_copy(&sprite->mParams, params);
            sprite->mParams.unk_0x22 = 0;
            if (params->mMtx != NULL) {
                Mtx_copy(*params->mMtx, sprite->mMtx);
                sprite->mParams.mMtx = &sprite->mMtx;
            }
        } else {
            UnkDrawParams_init(&sprite->mParams);
        }
        added = TRUE;
        self->unk_0xE424++;
    }
    return added;
}

s32 fn_802F654C(UnkDrawList* self, const Vec3f* __restrict pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, const UnkDrawParams* params) {
    u8 added = FALSE;

    if (self->unk_0xD320 < 32) {
        UnkSprite* sprite;
        f32 z;
        f32 y;
        f32 x;

        x = pos->x;
        y = pos->y;
        z = pos->z;
        sprite = &self->unk_0xC220[self->unk_0xD320];
        Vec3f_set(&sprite->mPos, x, y, z);
        sprite->unk_0xC = arg2;
        sprite->unk_0x10 = arg3;
        sprite->unk_0x14 = arg4;
        sprite->unk_0x18 = arg5;
        if (params != NULL) {
            UnkDrawParams_copy(&sprite->mParams, params);
            sprite->mParams.unk_0x21 = 0;
            if (params->mMtx != NULL) {
                Mtx_copy(*params->mMtx, sprite->mMtx);
                sprite->mParams.mMtx = &sprite->mMtx;
            }
        } else {
            UnkDrawParams_init(&sprite->mParams);
        }
        added = TRUE;
        self->unk_0xD320++;
    }
    return added;
}


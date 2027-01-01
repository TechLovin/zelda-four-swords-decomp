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

typedef struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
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
    /* 0x1C */ u8 mLayer;
    /* 0x1D */ u8 mPriority;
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
    /* 0x30 */ s32 mAfterimage; // kind of timed sprite left behind, -1 if none
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
} UnkDrawParams; // size 0x3C

// A sprite that fades out and changes its scale while its timer runs
typedef struct UnkTimedSprite {
    /* 0x00 */ s32 mTimer; // 0 if the entry is free
    /* 0x04 */ s32 mDuration;
    /* 0x08 */ f32 mScale; // at the end
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ void* mSob;
    /* 0x1C */ s32 mIndex;
    /* 0x20 */ void* mTexture;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ UnkDrawParams mParams;
    /* 0x64 */ Mtx mMtx;
    /* 0x94 */ UnkColor unk_0x94; // mParams.unk_0x10 at the start
    /* 0x98 */ UnkColor unk_0x98; // mParams.unk_0x14 at the start
} UnkTimedSprite; // size 0x9C

typedef struct UnkDrawList {
    /* 0x0000 */ u8 unk_0x0[0x2398];
    /* 0x2398 */ UnkTimedSprite mTimedSprites[256];
    /* 0xBF98 */ u8 unk_0xBF98;
} UnkDrawList;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x5C];
    /* 0x5C */ s32 unk_0x5C; // frame counter
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541518; // 1.0f

// Tables of the timed sprites, indexed by UnkDrawParams::mAfterimage (0x80471060-0x804711C8).
// colours are multiplied by this
static const UnkColor sMulColors[18] = {
    { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xBF },
    { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xBF },
    { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF, 0x78 }, { 0xFF, 0xFF, 0xFF, 0x7F },
    { 0xFF, 0xFF, 0xFF, 0xBF }, { 0xFF, 0xFF, 0xFF, 0xBF }, { 0x00, 0x00, 0x00, 0xBF }, { 0x96, 0x96, 0x96, 0xFF },
    { 0xFF, 0x7F, 0x00, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xBF },
};

// and this is added
static const UnkColor sAddColors[18] = {
    { 0x3F, 0x9F, 0x3F, 0x00 }, { 0x9F, 0x3F, 0x3F, 0x00 }, { 0x3F, 0x3F, 0x9F, 0x00 }, { 0x8F, 0x2F, 0x8F, 0x00 },
    { 0x3F, 0x9F, 0x3F, 0x00 }, { 0x9F, 0x3F, 0x3F, 0x00 }, { 0x3F, 0x3F, 0x9F, 0x00 }, { 0x8F, 0x2F, 0x8F, 0x00 },
    { 0x9F, 0x7F, 0x7F, 0x00 }, { 0x00, 0x7F, 0xFF, 0x00 }, { 0x32, 0x32, 0x32, 0x00 }, { 0x7F, 0x7F, 0x7F, 0x00 },
    { 0x7F, 0x7F, 0x7F, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x64, 0x64, 0x46, 0x00 },
    { 0xFF, 0x27, 0x00, 0x00 }, { 0x7F, 0x7F, 0x7F, 0x00 },
};

static const s32 sDurations[18] = {
    20, 20, 20, 20, 45, 45, 45, 45, 20, 30, 20, 20, 35, 45, 20, 10, 30, 20,
};

static const f32 sScales[18] = {
    1.0f, 1.0f, 1.0f, 1.0f, 2.2f, 2.2f, 2.2f, 2.2f, 1.0f, 0.7f, 1.0f, 1.0f, 0.1f, 2.5f, 1.0f, 1.0f, 1.3f, 1.0f,
};

// frames between two sprites
static const s32 sIntervals[18] = {
    4, 4, 4, 4, 4, 4, 4, 4, 4, 8, 4, 4, 4, 4, 4, 1, 4, 4,
};

#pragma cplusplus on

extern "C" {
void fn_80046898(Mtx mtx); /* PSMTXIdentity */
s32 fn_802F6800(UnkDrawList* self, const Vec3f* pos, void* sob, s32 index, void* texture, void* arg5, const UnkDrawParams* params);
}

static inline s32 min(s32 a, s32 b) {
    return a < b ? a : b;
}

static inline void UnkColor_set(UnkColor* self, u8 r, u8 g, u8 b, u8 a) {
    self->r = r;
    self->g = g;
    self->b = b;
    self->a = a;
}

static inline void UnkColor_mul(UnkColor* self, const UnkColor* a, const UnkColor* b) {
    UnkColor_set(self, a->r * b->r / 255, a->g * b->g / 255, a->b * b->b / 255, a->a * b->a / 255);
}

static inline void UnkColor_add(UnkColor* self, const UnkColor* a, const UnkColor* b) {
    UnkColor_set(self, min(a->r + b->r, 255), min(a->g + b->g, 255), min(a->b + b->b, 255), min(a->a + b->a, 255));
}

static inline void UnkColor_copy(UnkColor* self, const UnkColor* other) {
    self->r = other->r;
    self->g = other->g;
    self->b = other->b;
    self->a = other->a;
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

static inline void UnkDrawParams_copy(UnkDrawParams* self, const UnkDrawParams* other) {
    self->mPalettes = other->mPalettes;
    UnkColor_copy(&self->unk_0x10, &other->unk_0x10);
    UnkColor_copy(&self->unk_0x14, &other->unk_0x14);
    self->mMtx = other->mMtx;
    self->mLayer = other->mLayer;
    self->mPriority = other->mPriority;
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
    self->mAfterimage = other->mAfterimage;
    self->unk_0x34 = other->unk_0x34;
    self->unk_0x38 = other->unk_0x38;
}

static inline void UnkDrawParams_setPriority(UnkDrawParams* self, u8 layer, u8 priority) {
    self->mLayer = layer;
    self->mPriority = priority;
}

s32 fn_802F6800(UnkDrawList* self, const Vec3f* pos, void* sob, s32 index, void* texture, void* arg5, const UnkDrawParams* params) {
    u8 added = FALSE;
    int kind = params->mAfterimage;
    s32 interval = sIntervals[kind];

    if (self->unk_0xBF98 && ((u32)sob + (u32)texture + (u32)arg5) % interval == lbl_8053AAF8->unk_0x5C % interval) {
        for (int i = 0; i < 256; i++) {
            if (self->mTimedSprites[i].mTimer == 0) {
                self->mTimedSprites[i].mTimer = sDurations[kind];
                self->mTimedSprites[i].mScale = sScales[params->mAfterimage];
                self->mTimedSprites[i].mDuration = self->mTimedSprites[i].mTimer;
                self->mTimedSprites[i].mPos.x = pos->x;
                self->mTimedSprites[i].mPos.y = pos->y;
                self->mTimedSprites[i].mPos.z = pos->z;
                self->mTimedSprites[i].mSob = sob;
                self->mTimedSprites[i].mIndex = index;
                self->mTimedSprites[i].mTexture = texture;
                self->mTimedSprites[i].unk_0x24 = arg5;
                UnkColor_mul(&self->mTimedSprites[i].unk_0x94, &params->unk_0x10, &sMulColors[kind]);
                UnkColor_add(&self->mTimedSprites[i].unk_0x98, &params->unk_0x14, &sAddColors[kind]);

                const Mtx* mtx = params->mMtx;
                UnkDrawParams_copy(&self->mTimedSprites[i].mParams, params);
                self->mTimedSprites[i].mParams.unk_0x2C = 0;
                self->mTimedSprites[i].mParams.unk_0x2D = 1;
                self->mTimedSprites[i].mParams.unk_0x2E = 0;
                self->mTimedSprites[i].mParams.mAfterimage = -1;
                self->mTimedSprites[i].mParams.unk_0x38 = 0;
                UnkDrawParams_setPriority(&self->mTimedSprites[i].mParams, self->mTimedSprites[i].mParams.mLayer,
                                          self->mTimedSprites[i].mParams.mPriority - 1);
                if (mtx != NULL) {
                    Mtx_copy(*mtx, self->mTimedSprites[i].mMtx);
                    self->mTimedSprites[i].mParams.mMtx = &self->mTimedSprites[i].mMtx;
                } else if (lbl_80541518 != self->mTimedSprites[i].mScale) {
                    fn_80046898(self->mTimedSprites[i].mMtx);
                    self->mTimedSprites[i].mParams.mMtx = &self->mTimedSprites[i].mMtx;
                }
                added = TRUE;
                break;
            }
        }
    }
    return added;
}

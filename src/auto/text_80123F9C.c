// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* The 'LIMT' actors of text_801217EC.c. */
typedef struct UnkLimt {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} UnkLimt;

/* Same object as in text_801217EC.c. */
typedef struct UnkActor_80123F9C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x240 - 0x18];
    /* 0x240 */ s32 unk_0x240; /* added to the sprite index */
    /* 0x244 */ u8 unk_0x244[0x332 - 0x244];
    /* 0x332 */ u8 unk_0x332; /* has 'LIMT' actors */
    /* 0x333 */ u8 unk_0x333; /* fading */
    /* 0x334 */ u8 unk_0x334[0x338 - 0x334];
    /* 0x338 */ s32 unk_0x338; /* animation frame */
    /* 0x33C */ u8 unk_0x33C[0x354 - 0x33C];
    /* 0x354 */ s32 unk_0x354; /* fade timer */
    /* 0x358 */ u8 unk_0x358[0x360 - 0x358];
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[8]; /* ids of the 'LIMT' actors, -1 when there is none */
    /* 0x384 */ char mFileName[1]; /* real length unknown */
} UnkActor_80123F9C;

typedef union UnkColor {
    s32 value;
    GXColor rgba;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F02BC.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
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

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053C9B4;
extern const f32 lbl_8053C9D8;
extern const f32 lbl_8053C9F8;
extern const f32 lbl_8053CA20;
extern const f32 lbl_8053CA24;
extern const f32 lbl_8053CA28;
extern const f32 lbl_8053CA2C; /* negative angle -> table index */
extern const f32 lbl_8053CA30; /* angle -> table index */

void fn_801F5778(UnkActor_80123F9C* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_801F02BC(UnkActor_80123F9C* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void UnkLimt_setPos(UnkLimt* self, Vec3f pos) {
    Vec3f_copy(&self->mPos, &pos);
}

static inline void Vec3f_assign(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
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
    self->unk_0x18 = 0;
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

static inline f32 sinTable(f32 angle) {
    if (angle < lbl_8053C9B4) {
        return -lbl_8052EBC0[(s32)(lbl_8053CA2C * angle) & 0x7FF].sin;
    }
    return lbl_8052EBC0[(s32)(lbl_8053CA30 * angle) & 0x7FF].sin;
}

static inline UnkLimt* getLimt(s32 id) {
    return (UnkLimt*)fn_801F666C(fn_801F856C(), id);
}

void fn_80123F9C(UnkActor_80123F9C* self) {
    UnkDrawParams params;

    fn_801F5778(self);
    if (self->unk_0x332) {
        s32 i;
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.y += lbl_8053C9D8;
        pos.x -= lbl_8053CA20 * (self->count - 1);
        for (i = 0; i < self->count; i++) {
            UnkLimt* limt = getLimt(self->ids[i]);
            if (limt == NULL) {
                self->ids[i] = -1;
            } else {
                if (i > 0) {
                    pos.x += lbl_8053CA24;
                }
                Vec3f_copy(&limt->mPos, &pos);
            }
        }
    }
    UnkDrawParams_init(&params);
    if (self->unk_0x333) {
        params.mPaletteMap.unk_0x10.rgba.a = lbl_8053CA28 * sinTable(self->unk_0x354 * 60);
    }
    fn_801F02BC(self, self->mFileName, self->unk_0x338 + self->unk_0x240, lbl_8053C9F8, lbl_8053C9F8, &params, 0x407, 0, 0);
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

/* GX values, names from the Dolphin SDK */
enum { GX_TF_C4 = 8 };
enum { GX_TL_RGB565 = 1, GX_TL_RGB5A3 = 2 };

struct ResTIMG {
    /* 0x00 */ u8 format;
    /* 0x01 */ u8 transparency;
    /* 0x02 */ u16 width;
    /* 0x04 */ u16 height;
    /* 0x06 */ u8 wrapS;
    /* 0x07 */ u8 wrapT;
    /* 0x08 */ u8 indexTexture;
    /* 0x09 */ u8 colorFormat;
    /* 0x0A */ u16 numColors;
    /* 0x0C */ u32 paletteOffset;
    /* 0x10 */ u8 unk_0x10[0x1C - 0x10];
    /* 0x1C */ u32 imageOffset;
}; // size 0x20

/* Same object as in text_80256888.c */
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect mRect; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x238 - 0x70];
    /* 0x238 */ s16 unk_0x238; // rotation
    /* 0x23A */ s16 mAngle;
    /* 0x23C */ ResTIMG* mTexture;
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_805400A0;     /* 0.0f */
extern const f32 lbl_805400A8;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_805400AC;     /* 0.5f */
extern const f32 lbl_805400B0;     /* 3.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_8022DF48(s32 player);
void fn_8022E088(s32 player, s32 index, Vec3f* pos);
s32 fn_8023DE58(s32 player); /* the player's layer */
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_805400A8;
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805400A0) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_805400AC * guess * (lbl_805400B0 - x * (guess * guess)));
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_Sub(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline bool Rect_Contains(const Rect* rect, const Vec3f* pos) {
    f32 bottom, top, right, left;

    left = rect->left;
    top = rect->top;
    right = rect->right;
    bottom = rect->bottom;
    f32 x = pos->x;
    f32 y = pos->y;
    return x >= left && y >= top && x < right && y < bottom;
}

static inline bool Rect_isInside(const Rect* rect, f32 x, f32 y) {
    f32 bottom, top, right, left;

    left = rect->left;
    top = rect->top;
    right = rect->right;
    bottom = rect->bottom;
    return x >= left && y >= top && x < right && y < bottom;
}

/* Is the texel at (x, y) fully opaque? Only 4-bit paletted textures (8x8 texel blocks) are supported */
static inline bool ResTIMG_isOpaque(const ResTIMG* timg, s32 x, s32 y) {
    bool opaque = false;

    if (x >= 0 && x < timg->width && y >= 0 && y < timg->height) {
        switch (timg->format) {
        case GX_TF_C4:
            switch (timg->colorFormat) {
            case GX_TL_RGB5A3: {
                s32 blocksPerRow = ((timg->width + 7) & 0xFFF8) >> 3;
                s32 texel = (x & 7) + (((y & 7) << 3) + (((x >> 3) + (y >> 3) * blocksPerRow) << 6));
                u8 indices = *((const u8*)timg + (timg->imageOffset + (texel >> 1)));
                u8 index = (indices >> 4) & 7;
                u16 color;

                if (x & 1) {
                    index = indices & 7;
                }
                color = *(const u16*)((const u8*)timg + (timg->paletteOffset + index * 2));
                if ((color & 0x8000) || (color & 0xF000) == 0x7000) {
                    opaque = true;
                }
                break;
            }
            case GX_TL_RGB565:
                opaque = true;
                break;
            }
            break;
        }
    }
    return opaque;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_802565BC(UnkActor* self, s32 player) {
    s32 layer = self->mLayer;
    s32 playerLayer = fn_8023DE58(player);

    if (playerLayer != layer) {
        return FALSE;
    }
    for (s32 i = 0; i < 8; i++) {
        Vec3f pos;

        fn_8022E088(player, i, &pos);
        Vec3f_Sub(&pos, &self->mPos);
        pos.z = lbl_805400A0;
        s32 angle = atan2Angle(pos.y, pos.x);
        s32 localAngle = angle - self->unk_0x238;
        f32 length = fastSqrt(pos.x * pos.x + pos.y * pos.y);
        f32 x = length * coss(localAngle);
        f32 y = length * sins(localAngle);
        Vec3f_Set(&pos, x, y, lbl_805400A0);
        if (Rect_isInside(&self->mRect, x, y)) {
            if (ResTIMG_isOpaque(self->mTexture, (s32)pos.x + self->mTexture->width / 2u,
                                 (s32)pos.y + self->mTexture->height / 2u)) {
                fn_8022DF48(player);
                return TRUE;
            }
        }
    }
    return FALSE;
}
#pragma cplusplus reset

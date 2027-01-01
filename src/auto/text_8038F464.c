// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x83];
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
} UnkStruct_8053AAF8;

/* Same object as in text_8038F720.c */
typedef struct UnkActor_8038F464 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayer;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C[4]; /* one per player */
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 mSprite;
    /* 0x264 */ s32 mTimer;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ Vec3f mStartPos;
    /* 0x290 */ Vec3f mStep; /* per frame, from mStartPos to the player */
    /* 0x29C */ s32 mItem;
    /* 0x2A0 */ void* unk_0x2A0;
    /* 0x2A4 */ void* unk_0x2A4;
} UnkActor_8038F464;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543114; /* 0.0f */
extern const f32 lbl_80543130; /* 8.0f */
extern const f32 lbl_80543148; /* -8.0f */
extern const f32 lbl_8054314C; /* 32.0f */
extern const f32 lbl_80543150; /* 120.0f */

s32 fn_8022F340(s32 index);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline s32 getPlayerUnk83(s32 player) {
    s32 index = fn_8022F340(player);

    return (lbl_8053AAF8->unk_0x83 >> (index * 2)) & 3;
}

static inline void setItemSprite(UnkActor_8038F464* self, u32 item, s32 player) {
    switch (item) {
        case 0:
            break;
        case 1:
            self->mSprite = 0x260;
            break;
        case 2:
            self->mSprite = 0x261;
            break;
        case 3:
            self->mSprite = 0x262;
            break;
        case 4:
            self->mSprite = 0x263;
            break;
        case 5:
            self->mSprite = 0x264;
            break;
        case 6:
            self->mSprite = 0x268;
            break;
        case 8:
            self->mSprite = 0x269;
            break;
        case 7:
            self->mSprite = 0x26A;
            break;
        case 9:
            if (getPlayerUnk83(player) == 2) {
                self->mSprite = 0x27F;
            } else {
                self->mSprite = 0x284;
            }
            break;
        case 10:
            self->mSprite = 0x265;
            break;
        case 11:
            self->mSprite = 0x266;
            break;
        case 12:
            self->mSprite = 0x267;
            break;
    }
}

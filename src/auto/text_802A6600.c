// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

/* Member names are inferred */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x00C];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x03C - 0x018];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x060 - 0x048];
    /* 0x060 */ f32 mBoxLeft;
    /* 0x064 */ f32 mBoxTop;
    /* 0x068 */ f32 mBoxRight;
    /* 0x06C */ f32 mBoxBottom;
    /* 0x070 */ u8 unk_0x070[0x090 - 0x070];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x094];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254[4];
    /* 0x264 */ Vec3f unk_0x264[4];
    /* 0x294 */ u8 unk_0x294[0x2A4 - 0x294];
    /* 0x2A4 */ s32 unk_0x2A4[4];
    /* 0x2B4 */ s32 unk_0x2B4[4];
    /* 0x2C4 */ s32 unk_0x2C4[4];
    /* 0x2D4 */ s32 unk_0x2D4[4];
    /* 0x2E4 */ s32 unk_0x2E4[4];
    /* 0x2F4 */ s32 unk_0x2F4[4];
    /* 0x304 */ s32 unk_0x304;
    /* 0x308 */ u8 unk_0x308[0x30C - 0x308];
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ u8 unk_0x310;
    /* 0x311 */ u8 unk_0x311[0x314 - 0x311];
    /* 0x314 */ s32 unk_0x314; /* thousands in the players' total */
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern const f32 lbl_805407D0; /* 0.0f */
extern const f32 lbl_805407E0; /* -3.0f */
extern const f32 lbl_805407E4; /* 3.0f */
extern const f32 lbl_805407E8; /* 8.0f */

void fn_8022ADE4(void);
s32 fn_80236228(s32 player);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, u8 value);
void fn_802D752C(void* self, u8 value);

/* text_80189DEC.c has the same test as an out-of-line function. */
static inline u8 isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

void fn_802A6600(UnkActor* self) {
    s32 i;
    s32 total;
    s32 player;
    u32 offset;

    self->mBoxLeft = lbl_805407E0;
    self->mBoxTop = lbl_805407E0;
    self->mBoxRight = lbl_805407E4;
    self->mBoxBottom = lbl_805407E4;
    self->unk_0x230 = 0;
    self->mVelocity.z = lbl_805407D0;
    self->unk_0x24C = 9;
    self->unk_0x250 = 0;

    for (i = 0; i < 4; i++) {
        self->unk_0x2A4[i] = -1;
        self->unk_0x254[i] = -1;
        self->unk_0x2B4[i] = 0;
        self->unk_0x2C4[i] = 0;
        self->unk_0x2D4[i] = 0;
        self->unk_0x2E4[i] = 0;
        self->unk_0x2F4[i] = 0;
        self->unk_0x264[i].x = lbl_805407D0;
        self->unk_0x264[i].y = lbl_805407D0;
        self->unk_0x264[i].z = lbl_805407D0;
    }

    self->unk_0x304 = 0;
    self->unk_0x30C = 0;
    self->unk_0x310 = TRUE;
    self->unk_0x238 = self->mParams & 0x1F;
    self->unk_0x23C = (self->mParams >> 17) & 0x1F;
    self->unk_0x240 = (self->mParams >> 22) & 0x1F;
    self->unk_0x234 = (self->mParams >> 12) & 0x1F;

    offset = (self->mParams >> 7) & 0x1F;
    if (offset & 1) {
        self->mPos.x += lbl_805407E8;
    }
    if (offset & 2) {
        self->mPos.y += lbl_805407E8;
    }

    fn_802D752C(fn_802D6A9C(), 1);
    fn_802D7440(fn_802D6A9C(), 0);
    fn_8022ADE4();

    total = 0;
    for (player = 0; player < 4; player++) {
        if (isPlayerBitSet(player) == TRUE) {
            total += fn_80236228(player);
        }
    }

    self->unk_0x314 = 0;
    self->unk_0x318 = 0;
    self->unk_0x31C = 1;
    while (TRUE) {
        if (total < 1000) {
            break;
        }
        total -= 1000;
        self->unk_0x314++;
    }
}

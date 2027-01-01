// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkBox; // size 0x10

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

/* The actor of text_80326208.c and text_80325754.c. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x198 - 0x11C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ s32 mFrameTimer;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 mFrame;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 mPlayer;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 unk_0x274;
    /* 0x275 */ u8 unk_0x275;
    /* 0x276 */ u8 unk_0x276;
    /* 0x277 */ u8 unk_0x277;
    /* 0x278 */ u8 unk_0x278;
    /* 0x27C */ f32 mAngle; /* around the y axis, in radians */
    /* 0x280 */ f32 unk_0x280;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541BC8; /* 0.0f */
extern const f32 lbl_80541BE4; /* 1.25f */
extern const f32 lbl_80541BE8; /* 2.5f */
extern const f32 lbl_80541BF4; /* 1.0f */
extern const f32 lbl_80541C08;
extern const f32 lbl_80541C0C;
extern const f32 lbl_80541C10;
extern const f32 lbl_80541C14;
extern const f32 lbl_80541C18;
extern const f32 lbl_80541C1C; /* 0.3f */
extern const f32 lbl_80541C20; /* 65536.0f */
extern const f32 lbl_80541C24; /* 2.0f */

u8 fn_8022F9E4(s32 player, s32 arg1, u8 arg2, u8 arg3);
u8 fn_8023061C(s32 player, s32 arg1);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541BF4;
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

void fn_803264C0(UnkActor* self) {
    f32 speed = lbl_80541BE8;

    self->mPlayer = (self->mParams >> 16) & 3;
    self->unk_0x060.x0 = lbl_80541C08;
    self->unk_0x060.y0 = lbl_80541C08;
    self->unk_0x060.x1 = lbl_80541C0C;
    self->unk_0x060.y1 = lbl_80541C0C;
    self->unk_0x080.x0 = lbl_80541C10;
    self->unk_0x080.y0 = lbl_80541C14;
    self->unk_0x080.x1 = lbl_80541C18;
    self->unk_0x080.y1 = lbl_80541C18;
    self->mFrame = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x264 = 0;
    self->mFrameTimer = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->mHealth = 2;
    self->unk_0x118 = 2;
    self->unk_0x114 = 2;
    self->unk_0x280 = lbl_80541BF4;
    self->mAngle = lbl_80541BC8;
    self->unk_0x278 = (self->mParams >> 4) & 1;
    self->unk_0x268 = 0;
    self->unk_0x0B0 = 0x53308;
    self->unk_0x270 = (self->mParams >> 8) & 0xF;
    self->mParams &= 0xF;
    self->unk_0x264 = -1;
    self->unk_0x274 = 0;
    self->unk_0x275 = 1;
    self->unk_0x277 = 1;
    self->unk_0x234 = lbl_80541C1C;
    self->unk_0x276 = 1;
    if (self->unk_0x270 == 1) {
        speed = lbl_80541BE4;
    }

    switch ((s32)(self->mParams & 0xF)) {
    case 0:
        self->mVelocity.x = lbl_80541BC8;
        self->mVelocity.y = lbl_80541BC8;
        self->mVelocity.z = lbl_80541BC8;
        self->unk_0x23C = 300;
        self->mState = 0;
        self->unk_0x0B0 = 0x73308;
        break;
    case 1:
        self->unk_0x23C = 300;
        self->unk_0x248 = 10;
        self->mState = 2;
        self->unk_0x0B0 = 0x73308;
        break;
    case 2:
        self->unk_0x23C = 300;
        self->unk_0x248 = 10;
        self->mState = 2;
        self->unk_0x0B0 = 0x73308;
        self->unk_0x275 = 0;
        break;
    case 4: {
        s16 angle;

        self->unk_0x23C = 300;
        self->unk_0x248 = 120;
        self->mState = 2;
        self->unk_0x0B0 = 0x73308;
        angle = lbl_80541C20 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->mVelocity.x = speed * sinShort(angle);
        self->mVelocity.y = speed * cosShort(angle);
        self->mVelocity.z = lbl_80541BC8;
        self->unk_0x275 = 0;
        break;
    }
    case 3: {
        s32 isRight;

        self->unk_0x23C = 300;
        self->unk_0x24C = 10;
        self->mState = 2;
        self->unk_0x0B0 = 0x73308;
        isRight = lbl_80541C24 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->unk_0x277 = 0;
        if (isRight != 0) {
            self->mVelocity.x = speed;
        } else {
            self->mVelocity.x = -speed;
        }
        self->mVelocity.y = lbl_80541BC8;
        self->mVelocity.z = lbl_80541BC8;
        self->unk_0x275 = 0;
        break;
    }
    case 5:
        self->unk_0x23C = 300;
        self->mParams = 0;
        self->mState = 2;
        self->unk_0x0B0 = 0x73308;
        fn_8023061C(self->mPlayer, 0);
        if (fn_8022F9E4(self->mPlayer, self->unk_0x198, 0, 0) == 1) {
            self->mState = 2;
        } else {
            self->mState = 1;
        }
        break;
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* the actor drawn by fn_80142684 */
typedef struct UnkActor_80142684 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 mType;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ u32 mFlags;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 mFrame;
    /* 0x260 */ Vec3f unk_0x260;
    /* 0x26C */ u16 mAngle;
    /* 0x26E */ u8 unk_0x26E[0x270 - 0x26E];
    /* 0x270 */ f32 mAlpha;
} UnkActor_80142684;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern s32 lbl_8049F2B8[];         /* frames: 8 facing right, then 8 facing left */
extern const f32 lbl_8053CF30;     /* 1.0f */
extern const f32 lbl_8053CF34;     /* 0.0f */
extern const f32 lbl_8053CF38;     /* -8.0f */
extern const f32 lbl_8053CF40;     /* 255.0f */
extern const f32 lbl_8053CF58;     /* 150.0f */
extern const f32 lbl_8053CF60;     /* 60.0f */
extern const f32 lbl_8053CF94;     /* 8.0f */
extern const f32 lbl_8053CF98;     /* 24.0f */
extern const f32 lbl_8053CF9C;     /* 5.0f */
extern const f32 lbl_8053CFA0;     /* -12.0f */
extern const f32 lbl_8053CFA4;     /* 12.0f */

void fn_801F0E34(UnkActor_80142684* actor, u32 soundId, s32 arg2);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline s32 getFrame(s32 direction, s32 index) {
    return lbl_8049F2B8[direction * 8 + index];
}

/* 0: moving right, 1: moving left */
static inline s32 UnkActor_80142684_getDirection(UnkActor_80142684* self) {
    s32 direction = 0;

    if (self->mVelocity.x < lbl_8053CF34) {
        direction = 1;
    }
    return direction;
}

static inline void UnkActor_80142684_updateFrame(UnkActor_80142684* self) {
    self->mFrame = getFrame(UnkActor_80142684_getDirection(self), self->unk_0x258);
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053CF30;
}

void fn_80143330(UnkActor_80142684* self) {
    self->unk_0x060 = lbl_8053CF38;
    self->unk_0x064 = lbl_8053CF38;
    self->unk_0x068 = lbl_8053CF94;
    self->unk_0x06C = lbl_8053CF94;
    self->mType = self->mParams & 0xFF;
    self->mAngle = (self->mParams >> 8) & 0xFFFF;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->mAlpha = lbl_8053CF40;
    self->unk_0x23C = (s32)(lbl_8053CF60 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 60;
    self->unk_0x234 = 0;
    self->mFlags = 0;
    self->unk_0x260.x = self->mPos.x;
    self->unk_0x260.y = self->mPos.y;
    self->unk_0x260.z = self->mPos.z;

    switch (self->mType) {
    case 6:
        self->mAlpha = lbl_8053CF34;
    case 2:
        self->unk_0x248 = UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->unk_0x238 = (s32)(lbl_8053CF58 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 150;
        if (self->mType == 2) {
            self->mFlags = 0x201;
        }
        self->mPos.z = lbl_8053CF98;
        self->unk_0x230 = 1;
        break;
    case 10:
        fn_801F0E34(self, 0x4001D, 0);
        self->mAlpha = lbl_8053CF34;
        self->mPos.z = lbl_8053CF98;
        self->unk_0x238 = 30;
        self->mVelocity.x = lbl_8053CF9C * sinShort(self->mAngle);
        self->mVelocity.y = lbl_8053CF9C * cosShort(self->mAngle);
        self->unk_0x230 = 0;
        break;
    case 4:
    case 9:
        fn_801F0E34(self, 0x4001D, 0);
        self->mAlpha = lbl_8053CF34;
    case 0:
        if (self->mType == 0) {
            self->mFlags = 0x201;
        }
        self->mPos.z = lbl_8053CF98;
        self->unk_0x230 = 1;
        break;
    case 3:
    case 7:
        self->unk_0x060 = lbl_8053CFA0;
        self->unk_0x064 = lbl_8053CFA0;
        self->unk_0x068 = lbl_8053CFA4;
        self->unk_0x06C = lbl_8053CFA4;
        self->mPos.z = lbl_8053CF98;
        self->unk_0x108 = 100;
        self->mFlags = 0x4000000;
        self->unk_0x230 = 1;
        break;
    case 1:
    case 5:
        self->mAlpha = lbl_8053CF34;
        self->unk_0x230 = 2;
        break;
    }

    UnkActor_80142684_updateFrame(self);
}

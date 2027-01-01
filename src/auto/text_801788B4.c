// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same class as in text_801769D8.c and text_80178DD0.c */
class UnkActor_801788B4 {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u16 mType;
    /* 0x096 */ u8 unk_0x096[0x108 - 0x96];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x1A8 - 0x10C];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x230 - 0x1A9];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* random, 0-3 */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 mTargetId; /* actor id, or -1 */
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270[20];
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ s32 unk_0x2C8;
    /* 0x2CC */ u16 unk_0x2CC;
    /* 0x2D0 */ f32 mAlpha;
    /* 0x2D4 */ f32 unk_0x2D4;
    /* 0x2D8 */ f32 unk_0x2D8;
    /* 0x2DC */ f32 mScale; /* of the effects */
    /* 0x2E0 */ f32 unk_0x2E0;
    /* 0x2E4 */ u8 unk_0x2E4;
    /* 0x2E5 */ u8 unk_0x2E5;
    /* 0x2E8 */ Vec3f unk_0x2E8;
    /* 0x2F4 */ Vec3f unk_0x2F4; /* starting position */
    /* 0x300 */ void* unk_0x300; /* effect */
    /* 0x304 */ void* unk_0x304; /* effect */
    /* 0x308 */ void* unk_0x308; /* effect */
};

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053DBB0; /* 1.0f */
extern const f32 lbl_8053DBB4; /* 0.0f */
extern const f32 lbl_8053DBB8; /* 2.0f */
extern const f32 lbl_8053DBC4; /* 5.0f */
extern const f32 lbl_8053DBDC; /* -2.0f */
extern const f32 lbl_8053DBE8; /* -8.0f */
extern const f32 lbl_8053DBEC; /* 8.0f */
extern const f32 lbl_8053DBF4; /* 1.2f */
extern const f32 lbl_8053DC10; /* 3.99f */
extern const f32 lbl_8053DC14; /* -6.0f */
extern const f32 lbl_8053DC18; /* 6.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053DBB0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801788B4(UnkActor_801788B4* self) {
    self->unk_0x2C8 = (self->mParams >> 22) & 0x1F;
    self->mType = self->mParams & 0xFF;
    self->unk_0x060 = lbl_8053DBE8;
    self->unk_0x064 = lbl_8053DBE8;
    self->unk_0x068 = lbl_8053DBEC;
    self->unk_0x06C = lbl_8053DBEC;
    self->unk_0x080 = lbl_8053DBE8;
    self->unk_0x084 = lbl_8053DBE8;
    self->unk_0x088 = lbl_8053DBEC;
    self->unk_0x08C = lbl_8053DBEC;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x270[0] = -1;
    self->unk_0x270[1] = -1;
    self->unk_0x270[2] = -1;
    self->unk_0x270[3] = -1;
    self->unk_0x270[4] = -1;
    self->unk_0x270[5] = -1;
    self->unk_0x270[6] = -1;
    self->unk_0x270[7] = -1;
    self->unk_0x270[8] = -1;
    self->unk_0x270[9] = -1;
    self->unk_0x270[10] = -1;
    self->unk_0x270[11] = -1;
    self->unk_0x270[12] = -1;
    self->unk_0x270[13] = -1;
    self->unk_0x270[14] = -1;
    self->unk_0x270[15] = -1;
    self->unk_0x270[16] = -1;
    self->unk_0x270[17] = -1;
    self->unk_0x270[18] = -1;
    self->unk_0x270[19] = -1;
    self->unk_0x300 = NULL;
    self->unk_0x304 = NULL;
    self->unk_0x308 = NULL;
    self->unk_0x260 = 0;
    self->unk_0x2E4 = 0;
    self->mAlpha = lbl_8053DBB4;
    self->unk_0x2D4 = lbl_8053DBB4;
    self->unk_0x2D8 = lbl_8053DBC4;
    self->mTargetId = -1;
    self->unk_0x26C = -1;
    self->unk_0x2E0 = lbl_8053DBB4;
    self->unk_0x2CC = 0;
    self->unk_0x264 = 0;
    self->unk_0x234 = 0;
    self->unk_0x2C0 = 0;
    self->unk_0x2C4 = 200;
    self->mScale = lbl_8053DBB0;
    self->unk_0x2E8.x = self->unk_0x2E8.y = self->unk_0x2E8.z = lbl_8053DBB4;
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053DBB4;
    self->unk_0x2F4.x = self->mPos.x;
    self->unk_0x2F4.y = self->mPos.y;
    self->unk_0x2F4.z = self->mPos.z;
    self->unk_0x2E5 = 0;
    switch (self->mType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    default:
        self->unk_0x250 = lbl_8053DC10 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->unk_0x250 &= 3;
        if ((self->mParams >> 27) != 0 && !self->unk_vt34()) {
            self->unk_0x1A8 = 0;
            self->unk_0x2E5 = 1;
        }
        self->mState = 0;
        break;
    case 10:
    case 11:
        self->unk_0x1A8 = 0;
        self->unk_0x060 = lbl_8053DC14;
        self->unk_0x064 = lbl_8053DC14;
        self->unk_0x068 = lbl_8053DC18;
        self->unk_0x06C = lbl_8053DC18;
        self->unk_0x080 = lbl_8053DBDC;
        self->unk_0x084 = lbl_8053DBDC;
        self->unk_0x088 = lbl_8053DBB8;
        self->unk_0x08C = lbl_8053DBB8;
        self->unk_0x108 = 10000;
        self->unk_0x238 = 10;
        self->unk_0x23C = 10;
        self->unk_0x240 = 200;
        self->mPos.z = lbl_8053DBEC;
        self->mState = 12;
        break;
    case 20:
        self->mScale = lbl_8053DBF4;
    case 21:
        self->unk_0x300 = fn_8013CC50(self->mLayer, &self->mPos, 0x506, 0, 1, NULL, NULL, 1, self->mScale);
        self->unk_0x304 = fn_8013CC50(self->mLayer, &self->mPos, 0x507, 0, 1, NULL, NULL, 1, self->mScale);
        fn_8013CC50(self->mLayer, &self->mPos, 0x508, 0, 1, NULL, NULL, 1, lbl_8053DBB0);
        self->unk_0x1A8 = 0;
        self->unk_0x238 = 10;
        self->unk_0x108 = 10000;
        self->mState = 13;
        break;
    case 22:
    case 31:
        self->mScale = lbl_8053DBF4;
    case 23:
        self->unk_0x300 = fn_8013CC50(self->mLayer, &self->mPos, 0x506, 0, 1, NULL, NULL, 1, self->mScale);
        self->unk_0x304 = fn_8013CC50(self->mLayer, &self->mPos, 0x507, 0, 1, NULL, NULL, 1, self->mScale);
        fn_8013CC50(self->mLayer, &self->mPos, 0x508, 0, 1, NULL, NULL, 1, lbl_8053DBB0);
        self->unk_0x1A8 = 0;
        self->unk_0x238 = 30;
        self->unk_0x108 = 10000;
        self->mState = 15;
        break;
    case 30:
        self->unk_0x300 = fn_8013CC50(self->mLayer, &self->mPos, 0x50D, 1, 1, NULL, NULL, 1, self->mScale);
        self->unk_0x304 = fn_8013CC50(self->mLayer, &self->mPos, 0x50E, 1, 1, NULL, NULL, 1, self->mScale);
        self->unk_0x1A8 = 0;
        self->unk_0x23C = 40;
        self->unk_0x108 = 10000;
        self->mState = 16;
        break;
    }
}
#pragma cplusplus reset

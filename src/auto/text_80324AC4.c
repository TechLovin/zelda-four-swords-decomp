// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkActor_80324AC4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x94; // kind, 0-3
    /* 0x098 */ u32 unk_0x98; // direction, 0-7
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x25C - 0x258];
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268;
    /* 0x269 */ u8 unk_0x269;
    /* 0x26A */ u8 unk_0x26A;
    /* 0x26C */ UnkEffect* mEffect;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ u8 unk_0x278; // the scene's 0x131DF flag of the actor's layer
} UnkActor_80324AC4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541B70; /* 1.0f */
extern const f32 lbl_80541B74; /* 5.0f */
extern const f32 lbl_80541B78; /* 0.0f */
extern const f32 lbl_80541B7C; /* -5.0f */
extern const f32 lbl_80541B80; /* 3.5f */
extern const f32 lbl_80541B84; /* -3.5f */
extern const f32 lbl_80541B90; /* 2.0f */
extern const f32 lbl_80541BB0; /* -2.0f */
extern const f32 lbl_80541BB4; /* 255.0f */
extern const f32 lbl_80541BB8; /* 0.9f */
extern const f32 lbl_80541BBC; /* 0.4f */
extern const f32 lbl_80541BC0; /* 0.6f */
extern const f32 lbl_80541BC4; /* 0.2f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541B70;
}

void fn_80324AC4(UnkActor_80324AC4* self) {
    s32 layer;

    self->unk_0x98 = (self->mParams >> 4) & 7;
    self->unk_0x94 = (self->mParams >> 8) & 3;
    self->mParams &= 3;
    self->unk_0x268 = 0;
    self->unk_0x269 = 0;
    self->mEffect = NULL;
    self->unk_0x80 = lbl_80541BB0;
    self->unk_0x84 = lbl_80541BB0;
    self->unk_0x88 = lbl_80541B90;
    self->unk_0x8C = lbl_80541B90;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    switch (self->unk_0x98) {
    case 0:
        self->mVelocity.x = lbl_80541B74;
        self->mVelocity.y = lbl_80541B78;
        self->mVelocity.z = lbl_80541B78;
        break;
    case 1:
        self->mVelocity.x = lbl_80541B7C;
        self->mVelocity.y = lbl_80541B78;
        self->mVelocity.z = lbl_80541B78;
        break;
    case 2:
        self->mVelocity.x = lbl_80541B78;
        self->mVelocity.y = lbl_80541B74;
        self->mVelocity.z = lbl_80541B78;
        break;
    case 3:
        self->mVelocity.x = lbl_80541B78;
        self->mVelocity.y = lbl_80541B7C;
        self->mVelocity.z = lbl_80541B78;
        break;
    case 4:
        self->mVelocity.x = lbl_80541B80;
        self->mVelocity.y = lbl_80541B80;
        self->mVelocity.z = lbl_80541B78;
        break;
    case 5:
        self->mVelocity.x = lbl_80541B84;
        self->mVelocity.y = lbl_80541B80;
        self->mVelocity.z = lbl_80541B78;
        break;
    case 6:
        self->mVelocity.x = lbl_80541B80;
        self->mVelocity.y = lbl_80541B84;
        self->mVelocity.z = lbl_80541B78;
        break;
    case 7:
        self->mVelocity.x = lbl_80541B84;
        self->mVelocity.y = lbl_80541B84;
        self->mVelocity.z = lbl_80541B78;
        break;
    }
    self->unk_0x234 = lbl_80541BB4;
    self->unk_0x240 = 500;
    self->unk_0x274 = lbl_80541B78;
    layer = self->mLayer;
    self->unk_0x278 = UnkScene_getUnk131DF(fn_802D6A9C(), layer);
    if (self->unk_0x94 == 1) {
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 0) {
            self->mVelocity.z = lbl_80541BBC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_80541BB8;
        } else {
            self->unk_0x270 = lbl_80541BBC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_80541BB8;
            self->mVelocity.y -= lbl_80541BC4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_80541BC0;
        }
    } else if (self->unk_0x94 == 0 && self->mEffect == NULL) {
        self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x35D, 0, 1, NULL, NULL, 1, lbl_80541B70);
    }
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x264 = 0;
    self->unk_0x108 = 10000;
    self->unk_0x230 = 0;
    self->unk_0x26A = 0;
}

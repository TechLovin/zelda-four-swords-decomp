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
} SinCosEntry;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_801F1184 {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ f32 unk_0x48;
} UnkStruct_801F1184;

/* same actor as in text_800FCF80.c */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xB0 - 0x18];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* frames left in the current state */
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ Vec3f unk_0x23C; /* point the actor floats around */
    /* 0x248 */ Vec3f unk_0x248;
    /* 0x254 */ u8 unk_0x254[0x2];
    /* 0x256 */ u8 mHitTimer;
    /* 0x257 */ u8 unk_0x257[0x25C - 0x257];
    /* 0x25C */ f32 unk_0x25C; /* height the actor bobs around */
    /* 0x260 */ u16 unk_0x260; /* bobbing angle */
    /* 0x262 */ u16 mAngle;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x278 - 0x26C];
    /* 0x278 */ u8 mAnimFrame;
    /* 0x27C */ s32 mAnim;
    /* 0x280 */ u8 unk_0x280[0x4];
    /* 0x284 */ s16 unk_0x284[2];
    /* 0x288 */ u8 unk_0x288[0x2A8 - 0x288];
    /* 0x2A8 */ f32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u16 unk_0x2AE;
    /* 0x2B0 */ u16 unk_0x2B0;
    /* 0x2B2 */ s16 unk_0x2B2;
    /* 0x2B4 */ s16 unk_0x2B4;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053BFAC;     /* 0.0f */
extern const f32 lbl_8053BFCC;     /* 1.0f */
extern const f32 lbl_8053BFF4;     /* 5.0f */
extern const f32 lbl_8053C048;     /* 50.0f */
extern const f32 lbl_8053C078;     /* 100.0f */
extern const f32 lbl_8053C094;     /* 400.0f */

void fn_800FA1A4(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
UnkStruct_801F1184* fn_801F1184(UnkActor* self);
s32 fn_801F3D94(UnkActor* self, s32 arg1);

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053BFCC;
}

static inline u8 UnkActor_startDeath(UnkActor* self) {
    if (self->unk_0x2AC == 0) {
        self->unk_0x0B0 = 4;
        self->mAnim = 1;
        self->unk_0x234 = 0;
        self->mState = 8;
        fn_801F0E34(self, 0x40005, 0);
        self->unk_0x2AD = 1;
        return TRUE;
    }
    return FALSE;
}

static inline u8 UnkActor_updateUnk268(UnkActor* self) {
    if (self->unk_0x268 != 0) {
        self->unk_0x268 += 0x2000;
        if (self->unk_0x268 > 0x20000) {
            self->unk_0x268 = 0;
        }
        return TRUE;
    }
    return FALSE;
}

void fn_800FC984(UnkActor* self) {
    UnkStruct_801F1184* soundObject;

    if (UnkActor_startDeath(self)) {
        return;
    }
    if (self->mHitTimer != 0) {
        self->mHitTimer--;
    }
    if (self->mAnimFrame == 3 || self->mAnimFrame == 6) {
        self->unk_0x0B0 = 0x10;
    } else {
        self->unk_0x0B0 = 4;
    }
    fn_800FA1A4(self);
    if (UnkActor_updateUnk268(self) == TRUE) {
        fn_801F3D94(self, 1);
        return;
    }

    self->unk_0x2B0 = 0x40;
    self->unk_0x2AE += self->unk_0x2B0;
    self->unk_0x2A8 = lbl_8053BFCC;
    soundObject = fn_801F1184(self);
    soundObject->unk_0x48 = lbl_8053BFAC;
    fn_801F0E34(self, 0x4002F, 0);
    self->unk_0x234--;
    if (self->unk_0x234 <= 0) {
        if ((self->mFlags & 8) && self->unk_0x2AC <= 12) {
            self->mState = 4;
            self->unk_0x234 = 0;
            self->unk_0x284[0] = lbl_8053C094 + (s32)(lbl_8053C078 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
            self->unk_0x284[1] = lbl_8053C094 + (s32)(lbl_8053C078 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
            self->unk_0x2B2 = 0x3000;
            self->unk_0x2B4 = 0x5000;
        } else {
            self->mState = 3;
            self->unk_0x234 = 600;
        }
    }

    self->unk_0x23C.x = self->unk_0x248.x;
    self->unk_0x23C.y = self->unk_0x248.y;
    self->unk_0x23C.z = self->unk_0x248.z;
    self->unk_0x260 += 0x200;
    self->mPos.z = self->unk_0x25C + 5.0f * JMASSin(self->unk_0x260);
    self->mAngle += 0xB0;
    self->mPos.x = self->unk_0x23C.x + 100.0f * JMASSin(self->mAngle);
    self->mPos.y = self->unk_0x23C.y + 50.0f * JMASCos(self->mAngle) - 50.0f;
    fn_801F3D94(self, 1);
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size 0xC */

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* a growing circle that hits each player once, see text_800F802C.c */
typedef struct UnkStruct_800F802C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkStruct_800F802C;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x178];
    /* 0x178 */ u8 unk_0x178;
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x7F4 - 0x17A];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ Vec3f unk_0x7FC;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x8];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

#pragma cplusplus on
/* same actor as in text_800FCF80.c */
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual u8 unkVirtual_0x2C(f32 arg0, f32 arg1, f32 arg2);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x70 - 0x48];
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0xB0 - 0x80];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* frame counter of the current state */
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ u8 unk_0x23C[0x254 - 0x23C];
    /* 0x254 */ u8 unk_0x254; /* step in the current state */
    /* 0x255 */ u8 unk_0x255[0x2];
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C; /* height the actor bobs around */
    /* 0x260 */ u16 unk_0x260; /* bobbing angle */
    /* 0x262 */ u16 mAngle;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x27C - 0x26C];
    /* 0x27C */ s32 mAnim;
    /* 0x280 */ u8 unk_0x280[0x290 - 0x280];
    /* 0x290 */ UnkStruct_800F802C unk_0x290;
    /* 0x2A8 */ f32 unk_0x2A8;
    /* 0x2AC */ u8 mChildCount;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u16 unk_0x2AE;
    /* 0x2B0 */ u16 unk_0x2B0;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AF80;         /* sound manager */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053BFAC;     /* 0.0f */
extern const f32 lbl_8053BFC4;     /* 0.4f */
extern const f32 lbl_8053BFCC;     /* 1.0f */
extern const f32 lbl_8053BFF4;     /* 5.0f */
extern const f32 lbl_8053BFF8;     /* 20.0f */
extern const f32 lbl_8053BFFC;     /* 10.0f */
extern const f32 lbl_8053C00C;     /* 0.2f */
extern const f32 lbl_8053C048;     /* 50.0f */
extern const f32 lbl_8053C060;     /* -20.0f */
extern const f32 lbl_8053C064;     /* -2.0f */
extern const f32 lbl_8053C068;     /* -21.0f */
extern const f32 lbl_8053C06C;     /* -35.0f */
extern const f32 lbl_8053C070;     /* 22.0f */
extern const f32 lbl_8053C074;     /* 0.05f */
extern const f32 lbl_8053C078;     /* 100.0f */
extern const f32 lbl_8053C07C;     /* 480.0f */

void fn_800F802C(UnkStruct_800F802C* self);
void fn_800FA6B0(UnkActor* self); /* updates the animation frame */
void fn_800FB070(UnkActor* self);
void fn_800FB32C(UnkActor* self);
void fn_800FBA14(UnkActor* self);
void fn_800FBD90(UnkActor* self);
void fn_800FC128(UnkActor* self);
void fn_800FC4A8(UnkActor* self);
void fn_800FC984(UnkActor* self);
void fn_800FCCCC(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
s32 fn_801F3D94(UnkActor* self, s32 arg1);
void fn_801F6884(void* self);
void* fn_801F856C(void); /* actor manager */
u8 fn_8030C210(void* self, Vec3f* pos);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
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

static inline void startFade(UnkStruct_8053AB10_30* fade, f32 speed) {
    if (fade->unk_0x284 == 0) {
        fade->unk_0x284 = 1;
        fade->unk_0x28C = speed;
    }
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x, f32 y, f32 z) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7FC.x = x;
        camera->unk_0x7FC.y = y;
        camera->unk_0x7FC.z = z;
        camera->unk_0x7F6 = 0;
    }
}

static inline void requestUnk178(UnkStruct_8053AB10_24* camera) {
    if (camera->unk_0x179 == 0) {
        camera->unk_0x178 = 1;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800FABC0(UnkActor* self) {
    self->unk_0x070.left = lbl_8053C068;
    self->unk_0x070.top = lbl_8053C06C + self->mPos.z;
    self->unk_0x070.right = lbl_8053C070;
    self->unk_0x070.bottom = lbl_8053C064 + self->mPos.z;
    if (self->unkVirtual_0x2C(lbl_8053BFAC, lbl_8053C060, lbl_8053C048)) {
        return;
    }
    if (!(self->mFlags & 1)) {
        if (self->mFlags & 0x10) {
            fn_801F2B7C(self, 4, -1, 6);
        } else {
            fn_801F2B7C(self, 1, -1, 6);
        }
    }

    switch (self->mState) {
    case 0:
        fn_800FCCCC(self);
        break;
    case 1:
        self->unk_0x2B0 = 0;
        self->unk_0x2AE += self->unk_0x2B0;
        self->unk_0x2A8 = lbl_8053BFCC;
        self->unk_0x260 += 0x200;
        self->mPos.z = self->unk_0x25C + lbl_8053BFF4 * JMASSin(self->unk_0x260);
        switch (self->unk_0x254) {
        case 0:
            startFade(lbl_8053AB10->unk_0x30, lbl_8053C074);
            requestUnk7F8(lbl_8053AB10->unk_0x24, 4, self->mPos.x, self->mPos.y - lbl_8053BFF8, lbl_8053BFAC);
            if (self->mChildCount >= 24) {
                fn_801F6884(fn_801F856C());
                fn_80458FF0(lbl_8053AF80, 0x1000004, 0, 0);
                self->unk_0x234 = 0;
                self->unk_0x254++;
            }
            break;
        case 1:
            self->unk_0x234++;
            if (self->unk_0x234 > 100) {
                self->mAnim = 1;
                self->mState = 2;
                self->unk_0x234 = (s32)(lbl_8053C078 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 200;
            }
            break;
        }
        break;
    case 2:
        fn_800FC984(self);
        break;
    case 3:
        fn_800FC4A8(self);
        break;
    case 4:
        fn_800FC128(self);
        break;
    case 5:
        fn_800FBD90(self);
        break;
    case 6:
        fn_800FBA14(self);
        break;
    case 7:
        fn_800FB32C(self);
        break;
    case 8:
        fn_801F3D94(self, 1);
        if (self->unk_0x268 != 0) {
            self->unk_0x268 += 0x2000;
            if (self->unk_0x268 > 0x20000) {
                self->unk_0x268 = 0;
            }
        }
        if (self->unk_0x234 == 60) {
            self->mAnim = 0;
        }
        if (self->unk_0x234 == 100) {
            self->mAnim = 2;
            fn_801F0E34(self, 0x4002A, 0);
        }
        if (self->unk_0x234 > 150) {
            self->mPos.z = lbl_8053BFAC;
            self->mFlags |= 1;
            self->mFlags |= 4;
            self->unk_0x0B0 = 4;
            self->mVelocity.x = lbl_8053BFAC;
            self->mVelocity.y = lbl_8053BFAC;
            self->mVelocity.z = lbl_8053BFFC;
            self->mState = 6;
            self->unk_0x268 = 1;
            self->unk_0x264 = 0;
            if (!(self->mFlags & 8)) {
                if (self->unk_0x108 / lbl_8053C07C < lbl_8053BFC4) {
                    self->unk_0x257 = 3;
                } else {
                    self->unk_0x257 = 2;
                }
            }
            fn_801F0E34(self, 0x4002B, 0);
        } else {
            self->mVelocity.z -= lbl_8053C00C;
            self->mPos.z += self->mVelocity.z;
            if (self->mPos.z <= lbl_8053BFAC) {
                self->mPos.z = lbl_8053BFAC;
                self->mVelocity.z = lbl_8053BFAC;
            }
            self->unk_0x234++;
        }
        break;
    case 9:
        fn_800FB070(self);
        break;
    }

    self->unk_0x258++;
    self->mChildCount = 0;
    fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
    requestUnk178(lbl_8053AB10->unk_0x24);
    fn_800F802C(&self->unk_0x290);
    fn_800FA6B0(self);
}
#pragma cplusplus reset

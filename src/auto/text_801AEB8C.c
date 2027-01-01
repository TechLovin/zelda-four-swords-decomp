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
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* the actor initialised by fn_801AF05C */
typedef struct UnkActor801AEB8C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x70 - 0x48];
    /* 0x070 */ UnkBox unk_0x070;
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 mState; /* 0: reset, 1: looking for a player / moving, 2: stopping, 3: stopped */
    /* 0x234 */ s32 mTimers[3];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 mPlayer; /* the player it has seen, -1: none */
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* 0: moves along x, otherwise along y */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; /* state of fn_801AF7D0 */
    /* 0x25C */ u8 unk_0x25C;
    /* 0x260 */ Vec3f mTargetVelocity;
    /* 0x26C */ Vec3f unk_0x26C;
    /* 0x278 */ Vec3f unk_0x278; /* target of unk_0x26C */
} UnkActor801AEB8C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_801AF1EC(UnkActor801AEB8C* self);
void fn_801AF678(UnkActor801AEB8C* self);
void fn_801AF7D0(UnkActor801AEB8C* self, s32 state);
void fn_801F0E34(UnkActor801AEB8C* self, u32 soundId, s32 arg2);
u8 fn_801F23BC(UnkActor801AEB8C* self, s32 layer, const Vec3f* pos, const Vec3f* prevPos, const UnkBox* box,
               Vec3f* outPos, Vec3f* outNormal, s32 arg7);
u8 fn_801F2618(UnkActor801AEB8C* self, Vec3f* normal, s32 arg2);
s32 fn_801F3D94(UnkActor801AEB8C* self, s32 arg1);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
u8 fn_8022DCD8(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_80230188(s32 player);
u8 fn_80235580(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - 1.0f;
}

static inline f64 fabs(f64 x) {
    return __fabs(x);
}

static inline f32 fabsf(f32 x) {
    return fabs(x);
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

void fn_801AEB8C(UnkActor801AEB8C* self) {
    s32 i;
    u8 isBlocked;
    f32 dx;
    f32 dy;
    s32 isVertical;
    Vec3f hitPos;
    Vec3f hitNormal;

    if (fn_801F3D94(self, 1) != 0) {
        fn_801F2618(self, NULL, 0);
        return;
    }

    fn_801F71A4(&self->mVelocity.x, self->mTargetVelocity.x, 0.3f, 1.0f);
    fn_801F71A4(&self->mVelocity.y, self->mTargetVelocity.y, 0.3f, 1.0f);
    fn_801F71A4(&self->unk_0x26C.x, self->unk_0x278.x, 0.5f, 1.0f);
    fn_801F71A4(&self->unk_0x26C.y, self->unk_0x278.y, 0.5f, 1.0f);
    Vec3f_add(&self->mPos, &self->mVelocity);
    fn_801AF1EC(self);
    isBlocked = fn_801F2618(self, NULL, 0);

    switch (self->mState) {
    case 0:
        self->mPlayer = -1;
        self->mTargetVelocity.x = self->mTargetVelocity.y = self->mTargetVelocity.z = 0.0f;
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = 0.0f;
        self->mTimers[1] = 0;
        self->mState = 1;
        /* fallthrough */
    case 1:
        if (isBlocked) {
            if (self->mPlayer != 0 && self->unk_0x258 != 0 && self->unk_0x258 != 4) {
                self->mState = 2;
            }
            self->mTargetVelocity.x *= -1.0f;
            self->mTargetVelocity.y *= -1.0f;
            self->mVelocity.x *= -1.0f;
            self->mVelocity.y *= -1.0f;
            break;
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && isPlayerInLayer(i, self->mLayer) && !fn_80235580(i) && !fn_8022F478(i) &&
                !fn_80230188(i) && !fn_8022DCD8(i)) {
                dx = fabsf(self->mPos.x - fn_8023E724(i)->x);
                dy = fabsf(self->mPos.y - fn_8023E724(i)->y);
                isVertical = self->mDirection & 2;
                if (((!isVertical && dy < 16.0f) || (isVertical && dx < 16.0f)) &&
                    !fn_801F23BC(self, self->mLayer, &self->mPos, fn_8023E724(i), &self->unk_0x070, &hitPos,
                                 &hitNormal, 0) &&
                    (self->mPlayer < 0 || self->mPlayer == i)) {
                    if (self->mTimers[1] == 0) {
                        self->mPlayer = i;
                        fn_801F0E34(self, 0x400D3, 0);
                        if (self->unk_0x250 == 0) {
                            if (fn_8023E724(i)->x > self->mPos.x) {
                                self->mTargetVelocity.x = 0.7f;
                            } else {
                                self->mTargetVelocity.x = -0.7f;
                            }
                        } else {
                            if (fn_8023E724(i)->y > self->mPos.y) {
                                self->mTargetVelocity.y = 0.7f;
                            } else {
                                self->mTargetVelocity.y = -0.7f;
                            }
                        }
                        if (self->unk_0x250 == 0) {
                            fn_801AF7D0(self, 1);
                        } else {
                            fn_801AF7D0(self, 5);
                        }
                        self->mTimers[1] = (s32)(50.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 50;
                    }
                    break;
                }
            }
            if (self->mPlayer == i) {
                if (self->unk_0x258 == 0 || self->unk_0x258 == 4) {
                    self->mState = 0;
                } else {
                    self->mState = 2;
                }
                break;
            }
        }
        break;
    case 2:
        if (self->unk_0x250 == 0) {
            fn_801AF7D0(self, 3);
        } else {
            fn_801AF7D0(self, 7);
        }
        self->mTargetVelocity.x = self->mTargetVelocity.y = self->mTargetVelocity.z = 0.0f;
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = 0.0f;
        self->mState = 3;
        /* fallthrough */
    case 3:
        if (self->unk_0x25C == 1) {
            self->mState = 0;
        }
        break;
    }

    fn_801AF678(self);

    for (i = 0; i < 3; i++) {
        if (self->mTimers[i] > 0) {
            self->mTimers[i]--;
        }
    }
}

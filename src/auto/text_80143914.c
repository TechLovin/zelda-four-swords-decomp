// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect2f; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* the actor initialised by fn_80143DD8 */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ Rect2f unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 mDirection; /* 0: right, 1: left */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 mState;     /* 0: waiting, 1: walking, 2: chasing a player */
    /* 0x234 */ s32 mTimers[3]; /* 0: animation, 1: state, 2: frozen */
    /* 0x240 */ s32 mFrame;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

u8 fn_801F23BC(UnkActor* self, s32 layer, const Vec3f* pos, const Vec3f* prevPos, const Rect2f* box, Vec3f* outPos,
               Vec3f* outNormal, s32 arg7);
u8 fn_801F2618(UnkActor* self, Vec3f* normal, s32 arg2);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
u8 fn_801F305C(UnkActor* self);
s32 fn_801F3D94(UnkActor* self, s32 arg1);
u8 fn_8022DCD8(s32 player);
u8 fn_80230188(s32 player);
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

static inline f32 fabsf(f32 x) {
    return __fabs(x);
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
    self->z *= scale;
}

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

void fn_80143914(UnkActor* self) {
    s32 i;
    u8 isBlocked;
    Vec3f hitPos;
    Vec3f hitNormal;

    if (fn_801F3D94(self, 1) != 0 || fn_801F305C(self)) {
        fn_801F2618(self, NULL, 0);
        self->mTimers[2] = 0;
        if (self->mState != 0) {
            self->mTimers[1] = 10;
            self->mState = 0;
        }
        return;
    }

    for (i = 0; i < 3; i++) {
        if (self->mTimers[i] > 0) {
            self->mTimers[i]--;
        }
    }

    if (self->mTimers[2] != 0) {
        return;
    }

    Vec3f_add(&self->mPos, &self->mVelocity);
    fn_801F2B7C(self, -100, -1, 1);
    isBlocked = fn_801F2618(self, NULL, 0);

    switch (self->mState) {
    case 0:
        self->mTimers[0] = 2;
        Vec3f_scale(&self->mVelocity, 0.0f);
        if (self->mTimers[1] == 0) {
            self->mDirection++;
            self->mDirection &= 1;
            switch (self->mDirection) {
            case 0:
                self->mVelocity.x = 1.0f;
                break;
            case 1:
                self->mVelocity.x = -1.0f;
                break;
            }
            self->mTimers[1] = (s32)(100.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 20;
            self->mState = 1;
        }
        break;
    case 1:
        if (isBlocked || self->mTimers[1] == 0) {
            self->mTimers[1] = (s32)(50.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 20;
            self->mState = 0;
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && isPlayerInLayer(i, self->mLayer) && !fn_80230188(i) && !fn_8022DCD8(i) &&
                fabsf(fn_8023E724(i)->x - self->mPos.x) < 200.0f && fabsf(fn_8023E724(i)->y - self->mPos.y) < 40.0f &&
                !fn_801F23BC(self, self->mLayer, &self->mPos, fn_8023E724(i), &self->unk_0x080, &hitPos, &hitNormal,
                             0)) {
                self->mTimers[0] = 0;
                self->mVelocity.x = 2.0f;
                if (fn_8023E724(i)->x < self->mPos.x) {
                    self->mVelocity.x = -2.0f;
                }
                self->mTimers[1] = (s32)(100.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 50;
                self->mState = 2;
                break;
            }
        }
        break;
    case 2:
        if (isBlocked || self->mTimers[1] == 0) {
            self->mTimers[1] = 50.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
            self->mState = 0;
        }
        break;
    }

    if (self->mTimers[0] <= 0) {
        self->mTimers[0] = 8;
        if (self->mState == 2) {
            self->mTimers[0] = 2;
        }
        self->mFrame++;
        self->mFrame &= 1;
    }
}

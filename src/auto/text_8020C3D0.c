// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* Same actor as in text_8020C6E8.c */
typedef struct UnkActor_8020C6E8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x248 - 0x9C];
    /* 0x248 */ s32 mState; // 0: waiting, 1: walking, 2: reacting to a player
    /* 0x24C */ s32 unk_0x24C; // frames in the state
    /* 0x250 */ s32 unk_0x250; // duration of the state
    /* 0x254 */ u8 unk_0x254[0x258 - 0x254];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ u8 unk_0x270[0x2A8 - 0x270];
    /* 0x2A8 */ s32 mTargetPlayer; // -1 if none
    /* 0x2AC */ u8 mTargetTimer;
    /* 0x2AE */ s16 mAngle;
} UnkActor_8020C6E8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053F9E8; /* 1.0f */
extern const f32 lbl_8053F9EC;
extern const f32 lbl_8053F9F0; /* chance of waiting after a walk */
extern const f32 lbl_8053F9F4;

u8 fn_801CC9F8(const Vec3f* pos, s32 layer);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
u8 fn_801CF144(UnkActor_8020C6E8* self);
s32 fn_801CF6B8(UnkActor_8020C6E8* self); /* random free direction */
s32 fn_801CF720(UnkActor_8020C6E8* self, s32 direction);
s32 fn_801CF798(UnkActor_8020C6E8* self, s32 direction, s32 newDirection);
s32 fn_801D0280(UnkActor_8020C6E8* self, s32 idx); /* angle to the target */
u8 fn_801D0DD4(UnkActor_8020C6E8* self);
u8 fn_801D217C(void* self);
void fn_801F0E34(UnkActor_8020C6E8* actor, u32 soundId, s32 arg2);
u16 fn_801F6874(s32 direction); /* direction to angle */
void fn_8020C6E8(UnkActor_8020C6E8* self);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F9E8;
}

static inline void startWaiting(UnkActor_8020C6E8* self) {
    self->unk_0x250 = fn_801CD664(61) + 40;
    self->unk_0x258 = lbl_8053F9F4;
    self->mTargetPlayer = -1;
    self->mTargetTimer = 0;
    self->unk_0x24C = 0;
    self->mState = 0;
}

static inline void startWalking(UnkActor_8020C6E8* self) {
    self->unk_0x250 = fn_801CD664(41) + 60;
    self->unk_0x258 = lbl_8053F9EC;
    self->mTargetPlayer = -1;
    self->mTargetTimer = 0;
    if (fn_801CF144(self)) {
        self->mDirection = fn_801CF720(self, 3);
    } else {
        self->mDirection = fn_801CF6B8(self);
    }
    self->mAngle = fn_801F6874(self->mDirection);
    self->unk_0x24C = 0;
    self->mState = 1;
}

void fn_8020C3D0(UnkActor_8020C6E8* self, u8 isBlocked) {
    fn_8020C6E8(self);

    switch (self->mState) {
    case 0:
        if (self->unk_0x24C >= self->unk_0x250) {
            startWalking(self);
        }
        break;
    case 1:
        if (isBlocked) {
            if (fn_801CF144(self)) {
                if (self->mDirection == 3) {
                    self->mDirection = fn_801CF720(self, 3);
                } else {
                    self->mDirection = fn_801CF798(self, 3, self->mDirection);
                }
            } else {
                self->mDirection = fn_801CF720(self, self->mDirection);
            }
            self->unk_0x250 += 10;
        } else if (self->unk_0x24C >= self->unk_0x250) {
            if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053F9F0) {
                startWaiting(self);
            } else {
                startWalking(self);
            }
        }
        self->mAngle = fn_801F6874(self->mDirection);
        break;
    case 2: {
        s32 layer;

        self->mAngle = fn_801D0280(self, self->mTargetPlayer) - 0x8000;
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 &&
            (!fn_801D0DD4(self) || !fn_801CC9F8(&self->mPos, self->mLayer))) {
            if (self->mAngle > 0) {
                self->mAngle = 0x4000;
            } else {
                self->mAngle = -0x4000;
            }
        }
        break;
    }
    }

    if (fn_801D0DD4(self) && self->mState != 0 && fn_801D217C(self->unk_0x270)) {
        fn_801F0E34(self, 0x5004F, 0);
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u32 mAnimIndex;
    /* 0x0C */ s32 mFrameMax;
    /* 0x10 */ u32 mPatternIndex;
    /* 0x14 */ u8 unk_0x14[0x38 - 0x14];
} AnimPlayer; // size 0x38

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x11C - 0x9C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState; // set by fn_801B9DD4
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; // duration of the current state
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x270 - 0x260];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

extern const f32 lbl_8053EB74; /* 120.0f */
extern const f32 lbl_8053EB78; /* 0.1f */
extern const f32 lbl_8053EB7C; /* 0.0f */
extern const f32 lbl_8053EB80; /* 0.05f */
extern const f32 lbl_8053EB84; /* 0.8f */
extern const f32 lbl_8053EB88; /* 0.2f */

void fn_801B9DD4(UnkActor* self, s32 state);
void fn_801CD150(const Vec3f* src, Vec3f* dst);
s32 fn_801CF1B0(UnkActor* self, u8 arg1, f32 range, f32 chance); /* next direction */
s32 fn_801D05F8(UnkActor* self, const Vec3f* pos, f32 range); /* closest player, -1 if none */
u8 fn_801D21F0(AnimPlayer* anim);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline BOOL UnkActor_checkFlags(const UnkActor* self, u32 flags) {
    return (self->mFlags & flags) != 0;
}

static inline void UnkActor_setFlags(UnkActor* self, u32 flags) {
    self->mFlags |= flags;
}

static inline void UnkActor_clearFlags(UnkActor* self, u32 flags) {
    self->mFlags &= ~flags;
}

static inline void UnkActor_chooseDirection(UnkActor* self) {
    u8 turn = FALSE;
    s32 direction;

    if (UnkActor_checkFlags(self, 0x2000)) {
        UnkActor_clearFlags(self, 0x2000);
        turn = TRUE;
    }
    direction = fn_801CF1B0(self, turn, lbl_8053EB74, lbl_8053EB78);
    if (direction == self->mDirection) {
        fn_801B9DD4(self, 0);
    } else {
        self->mDirection = direction;
        fn_801B9DD4(self, 2);
    }
}

static inline BOOL UnkActor_isAnimFacing(const UnkActor* self) {
    s32 animDirection = 0;
    s32 direction = self->mDirection;

    switch (self->mAnim.mAnimIndex) {
        case 0:
        case 4:
        case 12:
        case 14:
            animDirection = 0;
            break;
        case 1:
        case 5:
        case 13:
        case 15:
            animDirection = 1;
            break;
        case 2:
        case 6:
        case 8:
        case 10:
            animDirection = 2;
            break;
        case 3:
        case 7:
        case 9:
        case 11:
            animDirection = 3;
            break;
    }
    return direction == animDirection;
}

static inline s32 AnimPlayer_getDirection(const AnimPlayer* anim) {
    s32 direction = 0;

    switch (anim->mAnimIndex) {
        case 0:
        case 4:
        case 12:
        case 14:
            direction = 0;
            break;
        case 1:
        case 5:
        case 13:
        case 15:
            direction = 1;
            break;
        case 2:
        case 6:
        case 8:
        case 10:
            direction = 2;
            break;
        case 3:
        case 7:
        case 9:
        case 11:
            direction = 3;
            break;
    }
    return direction;
}

void fn_801B9A5C(UnkActor* self, u8 arg1) {
    switch (self->mState) {
        case 0:
            if (UnkActor_checkFlags(self, 0x8000) && self->mTimer >= 5) {
                UnkActor_clearFlags(self, 0x8000);
            }
            if (arg1) {
                s32 direction = fn_801CF1B0(self, TRUE, lbl_8053EB74, lbl_8053EB78);

                if (direction == self->mDirection) {
                    self->unk_0x250 += 10;
                } else if (fn_801D05F8(self, &self->mPos, lbl_8053EB74) < 0) {
                    UnkActor_setFlags(self, 0x2000);
                    fn_801B9DD4(self, 1);
                } else {
                    self->mDirection = direction;
                    fn_801B9DD4(self, 2);
                }
            } else if (self->mTimer >= self->unk_0x250) {
                if (fn_801D05F8(self, &self->mPos, lbl_8053EB74) < 0) {
                    fn_801B9DD4(self, 1);
                } else {
                    UnkActor_chooseDirection(self);
                }
            }
            break;
        case 1:
            if (self->mTimer > 1 && fn_801D21F0(&self->mAnim)) {
                UnkActor_chooseDirection(self);
            }
            break;
        case 2:
            if (self->mTimer > 1 && fn_801D21F0(&self->mAnim)) {
                s32 direction = self->mDirection;
                s32 animDirection = AnimPlayer_getDirection(&self->mAnim);

                if (direction != animDirection) {
                    fn_801B9DD4(self, 2);
                } else {
                    fn_801B9DD4(self, 0);
                }
            }
            break;
        case 3:
            if (self->mTimer >= 180) {
                Vec3f pos;
                s32 id;

                fn_801CD150(&self->mPos, &pos);
                id = fn_801F9484(fn_801F856C(), 'STAL', 8, &pos, 3, self->unk_0x16C, -1);
                if (id >= 0) {
                    UnkActor* actor = fn_801F666C(fn_801F856C(), id);

                    if (actor != NULL) {
                        actor->mDirection = 2;
                    }
                }
                self->unk_0x11C = 0;
            }
            break;
    }

    if (self->mState != 0 || UnkActor_checkFlags(self, 0x8000)) {
        self->unk_0x258 = lbl_8053EB7C;
    } else {
        switch (self->mAnim.mPatternIndex) {
            case 1:
            case 2:
            case 6:
            case 7:
            case 11:
            case 12:
            case 16:
            case 17:
                self->unk_0x258 = lbl_8053EB7C;
                self->unk_0x25C = lbl_8053EB80;
                break;
            default:
                self->unk_0x258 = lbl_8053EB84;
                self->unk_0x25C = lbl_8053EB88;
                break;
        }
    }
}

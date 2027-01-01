// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

/* a growing circle that hits each player once */
typedef struct UnkStruct_800F802C {
    /* 0x00 */ Vec2f mPos;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ u8 mActive;
    /* 0x0D */ u8 mType;
    /* 0x0E */ u8 unk_0x0E[0x2];
    /* 0x10 */ f32 mRadius;
    /* 0x14 */ u16 mTimer;
    /* 0x16 */ u8 mHitPlayers; /* one bit per player */
} UnkStruct_800F802C;

extern const f32 lbl_8053BFA0; /* 3.0f */
extern const f32 lbl_8053BFA4;
extern const f32 lbl_8053BFA8;
extern const f32 lbl_8053BFAC; /* 0.0f */
extern const f32 lbl_8053BFB0; /* 0.5f */

s32 fn_8022EA0C(s32 player);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);
s32 fn_8023DE58(s32 player); /* the player's layer */
Vec2f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline f32 calcSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053BFAC) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053BFB0 * guess * (lbl_8053BFA0 - x * (guess * guess)));
}

static inline f32 Vec2f_length(const Vec2f* self) {
    return calcSqrt(self->x * self->x + self->y * self->y);
}

void fn_800F802C(UnkStruct_800F802C* self) {
    f32 speed;
    s32 duration;
    s32 i;

    if (self->mActive) {
        switch (self->mType) {
            case 0:
                speed = lbl_8053BFA0;
                duration = 40;
                break;
            case 1:
                speed = lbl_8053BFA4;
                duration = 40;
                break;
            case 2:
                speed = lbl_8053BFA8;
                duration = 20;
                break;
            default:
                speed = lbl_8053BFA0;
                duration = 40;
                break;
        }

        self->mRadius = self->mTimer * speed;
        self->mTimer++;
        if (self->mTimer > duration) {
            self->mActive = 0;
        }

        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && i == fn_8022EA0C(i) && !(self->mHitPlayers & (1 << i)) && fn_8023DE58(i) == 0) {
                Vec2f pos;

                pos.x = fn_8023E724(i)->x - self->mPos.x;
                pos.y = fn_8023E724(i)->y - self->mPos.y;
                if (Vec2f_length(&pos) < self->mRadius) {
                    pos.x = self->mPos.x;
                    pos.y = self->mPos.y;
                    fn_80238548(i, 0, &pos, 11);
                    self->mHitPlayers |= 1 << i;
                }
            }
        }
    }
}

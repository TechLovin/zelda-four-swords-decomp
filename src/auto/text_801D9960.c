// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* See text_801DA504.c */
typedef struct UnkClass_801DA504 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 mFlags; /* 0x2000: faces left */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ u8 mAnim[0x2D4 - 0x2A8]; /* UnkAnim_801DA7C0, see text_801DA7C0.c */
    /* 0x2D4 */ Vec2f unk_0x2D4[12];     /* points to move to */
    /* 0x334 */ u8 unk_0x334;            /* index of the current one */
    /* 0x336 */ u16 unk_0x336;
    /* 0x338 */ u16 unk_0x338; /* frames until the next point is chosen */
    /* 0x33A */ u8 unk_0x33A[0x33C - 0x33A];
    /* 0x33C */ u16 unk_0x33C; /* frames until it looks for a target again */
    /* 0x33E */ u8 unk_0x33E;
    /* 0x33F */ u8 unk_0x33F;
} UnkClass_801DA504;

extern f32 lbl_80534C00[]; /* atan table */

extern const f32 lbl_8053F1CC; /* 0.0f */
extern const f32 lbl_8053F1F0; /* 0.3f */
extern const f32 lbl_8053F200; /* -6.0f */
extern const f32 lbl_8053F204; /* -30.0f */
extern const f32 lbl_8053F208; /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053F20C; /* 1.0f / 32768.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
s32 fn_801CD664(s32 max);                        /* random integer in [0, max) */
/* the player whose direction from pos is closest to angle, or -1 */
s32 fn_801D0338(UnkClass_801DA504* self, const Vec3f* pos, s16 angle);
void fn_801D9C58(UnkClass_801DA504* self, u32 state);
u8 fn_801DA894(void* anim);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053F208;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

/* The player in front of the actor, or -1 */
static inline s32 findTarget(UnkClass_801DA504* self) {
    Vec3f pos;
    s16 angle;
    s32 player;
    s32 result = -1;

    if (self->mFlags & 0x2000) {
        Vec3f_set(&pos, self->mPos.x - lbl_8053F204, lbl_8053F200 + self->mPos.y, lbl_8053F1CC);
    } else {
        Vec3f_set(&pos, lbl_8053F204 + self->mPos.x, lbl_8053F200 + self->mPos.y, lbl_8053F1CC);
    }

    angle = (self->mFlags & 0x2000) ? 0x2000 : -0x2000;
    player = fn_801D0338(self, &pos, angle);
    if (player >= 0) {
        s32 targetAngle = atan2Angle(fn_8023E724(player)->x - pos.x, fn_8023E724(player)->y - pos.y);

        if (lbl_8053F20C * fabsf((s16)(angle - targetAngle)) <= lbl_8053F1F0) {
            result = player;
        }
    }
    return result;
}

/* The points are a grid of 3 rows of 4: picks one in the two middle columns */
static inline void chooseMiddlePoint(UnkClass_801DA504* self) {
    s32 points[12];
    s32 count = 0;
    s32 row;
    s32 column;

    for (row = 0; row < 3; row++) {
        for (column = 1; column <= 2; column++) {
            points[count] = row * 4 + column;
            count++;
        }
    }
    if (count > 0) {
        self->unk_0x334 = points[fn_801CD664(count)];
    } else {
        self->unk_0x334 = 0;
    }
}

static inline void chooseNextPoint(UnkClass_801DA504* self) {
    if (self->unk_0x33F == 3) {
        chooseMiddlePoint(self);
    } else {
        self->unk_0x334 = fn_801CD664(12);
    }
    self->unk_0x338 = fn_801CD664(61) + 60;
}

static inline u8 isPointOnRight(UnkClass_801DA504* self) {
    u8 result = FALSE;
    f32 x = self->mPos.x;
    f32 pointX = self->unk_0x2D4[self->unk_0x334].x;

    if (x < pointX || (x == pointX && (self->mFlags & 0x2000))) {
        result = TRUE;
    }
    return result;
}

static inline u8 needsTurn(UnkClass_801DA504* self) {
    u8 result = FALSE;

    if (isPointOnRight(self)) {
        if (!(self->mFlags & 0x2000)) {
            result = TRUE;
        }
    } else if (self->mFlags & 0x2000) {
        result = TRUE;
    }
    return result;
}

void fn_801D9960(UnkClass_801DA504* self) {
    if (self->unk_0x33C != 0) {
        self->unk_0x33C--;
    }
    if (self->unk_0x33C == 0) {
        if (findTarget(self) >= 0 && fn_801DA894(self->mAnim)) {
            fn_801D9C58(self, 13);
        }
    }
    if (self->mState == 11) {
        self->unk_0x338--;
        if (self->unk_0x338 == 0) {
            chooseNextPoint(self);
            if (needsTurn(self)) {
                fn_801D9C58(self, 12);
            }
        }
    }
}

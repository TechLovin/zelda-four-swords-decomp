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
    /* 0x24C */ u8 unk_0x24C[0x2D4 - 0x24C];
    /* 0x2D4 */ Vec2f unk_0x2D4[12]; /* points to move to */
    /* 0x334 */ u8 unk_0x334;        /* index of the current one */
    /* 0x336 */ s16 unk_0x336;
    /* 0x338 */ s16 unk_0x338;
    /* 0x33A */ u8 unk_0x33A[0x33F - 0x33A];
    /* 0x33F */ u8 unk_0x33F;
} UnkClass_801DA504;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D9C58(UnkClass_801DA504* self, u32 state);

/* The points are a grid of 3 rows of 4: picks one in the two middle columns */
static inline void chooseMiddlePoint(UnkClass_801DA504* self) {
    s32 points[12];
    s32 count = 0;
    s32 row;

    for (row = 0; row < 3; row++) {
        points[row * 2] = row * 4 + 1;
        points[row * 2 + 1] = row * 4 + 2;
        count += 2;
    }
    if (count > 0) {
        self->unk_0x334 = points[fn_801CD664(count)];
    } else {
        self->unk_0x334 = 0;
    }
}

static inline void chooseMiddlePointB(UnkClass_801DA504* self) {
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

static inline void chooseNextPointB(UnkClass_801DA504* self) {
    if (self->unk_0x33F == 3) {
        chooseMiddlePointB(self);
    } else {
        self->unk_0x334 = fn_801CD664(12);
    }
    self->unk_0x338 = fn_801CD664(61) + 60;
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

void fn_801D85B0(UnkClass_801DA504* self) {
    switch (self->mState) {
    case 11:
    case 12:
    case 13:
    case 14:
        if (self->mState == 12) {
            chooseNextPoint(self);
            if (isPointOnRight(self)) {
                self->mFlags &= ~0x2000;
            } else {
                self->mFlags |= 0x2000;
            }
        } else {
            chooseNextPoint(self);
            if (needsTurn(self)) {
                fn_801D9C58(self, 12);
            } else {
                fn_801D9C58(self, 11);
            }
        }
        break;
    }
}

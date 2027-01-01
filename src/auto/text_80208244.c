// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* one of the four actors spawned in a row */
typedef struct UnkChild_80208244 {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05[0x20 - 0x5];
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21[0x24 - 0x21];
} UnkChild_80208244; // size 0x24

typedef struct UnkActor_80208244 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ s32 unk_0x24C; // frames in the state
    /* 0x250 */ s32 unk_0x250; // duration of state 2
    /* 0x254 */ u8 unk_0x254[0x2B0 - 0x254];
    /* 0x2B0 */ UnkChild_80208244 mChildren[4];
    /* 0x340 */ u8 unk_0x340[0x34A - 0x340];
    /* 0x34A */ u8 unk_0x34A; // total of the random steps added on entering state 3
} UnkActor_80208244;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053F8E0; /* 0.0f */
extern const f32 lbl_8053F8F8; /* 1.0f */
extern const f32 lbl_8053F8FC; /* chance of using the short axis */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801D0020(UnkActor_80208244* self, const Vec2f* pos, s32 player, u8 useShortAxis); /* direction to the player */
s32 fn_801D05F8(UnkActor_80208244* self, const Vec2f* pos, f32 range); /* closest player, negative = none */
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80208520(UnkActor_80208244* self, Vec2f* pos, Vec2f* step);
void fn_80209CF4(UnkActor_80208244* self, const Vec2f* pos);
void fn_80209D20(UnkActor_80208244* self, s32 direction, u8 steps);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F8F8;
}

static inline UnkActor_80208244* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

static inline UnkChild_80208244* getChild(UnkActor_80208244* self, int index) {
    return &self->mChildren[index];
}

static inline void addSteps(UnkActor_80208244* self, u8 steps) {
    self->unk_0x34A += steps;
}

/* makes the remaining children move */
static inline void moveChildren(UnkActor_80208244* self, s32 direction, u8 steps) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->mChildren[i].unk_0x04 == 0 && self->mChildren[i].unk_0x20 == 0) {
            UnkActor_80208244* actor = getActor(self->mChildren[i].mId);

            if (actor != NULL) {
                fn_80209D20(actor, direction, steps);
            }
        }
    }
}

/* sends the remaining children to their places in a new row */
static inline void arrangeChildren(UnkActor_80208244* self, Vec2f* pos, const Vec2f* step) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->mChildren[i].unk_0x04 == 0 && self->mChildren[i].unk_0x20 == 0) {
            UnkActor_80208244* child = getActor(self->mChildren[i].mId);

            if (child != NULL) {
                fn_80209CF4(child, pos);
            }
        }
        pos->x += step->x;
        pos->y += step->y;
    }
}

/* one to three steps */
static inline u8 getRandomSteps(void) {
    return fn_801CD664(3) + 1;
}

/* adds one to three steps to the total, returns their number */
static inline u8 addRandomSteps(UnkActor_80208244* self) {
    u8 steps = fn_801CD664(3) + 1;

    self->unk_0x34A += steps;
    return steps;
}

/* average position of the remaining children */
static inline void getCenter(UnkActor_80208244* self, Vec2f* center) {
    f32 y;
    f32 x;
    s32 count;
    s32 i;

    x = lbl_8053F8E0;
    y = x;
    count = 0;
    for (i = 0; i < 4; i++) {
        if (self->mChildren[i].unk_0x04 == 0 && self->mChildren[i].unk_0x20 == 0) {
            if (self->mChildren[i].mId >= 0) {
                UnkActor_80208244* actor = getActor(self->mChildren[i].mId);

                if (actor != NULL) {
                    x += actor->mPos.x;
                    y += actor->mPos.y;
                    count++;
                }
            }
        }
    }
    if (count > 0) {
        f32 scale = lbl_8053F8F8 / count;

        center->x = x * scale;
        center->y = y * scale;
    } else {
        center->x = self->mPos.x;
        center->y = self->mPos.y;
    }
}

/* direction from the children to the closest player, random without one */
static inline s32 chooseDirection(UnkActor_80208244* self) {
    Vec2f center;
    s32 player;
    u8 useShortAxis;

    getCenter(self, &center);
    player = fn_801D05F8(self, &center, lbl_8053F8E0);
    if (player < 0) {
        return fn_801CD664(4);
    }
    useShortAxis = FALSE;
    if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053F8FC) {
        useShortAxis = TRUE;
    }
    return fn_801D0020(self, &center, player, useShortAxis);
}

void fn_80208244(UnkActor_80208244* self, s32 state) {
    Vec2f pos;
    Vec2f step;
    s32 j;
    s32 i;
    s32 steps;
    s32 direction;

    switch (state) {
    case 1:
        break;
    case 2:
        self->unk_0x250 = fn_801CD664(121) + 60;
        break;
    case 3:
        direction = chooseDirection(self);
        steps = getRandomSteps();
        self->unk_0x34A += steps;
        for (i = 0; i < 4; i++) {
            if (self->mChildren[i].unk_0x04 == 0 && self->mChildren[i].unk_0x20 == 0) {
                UnkActor_80208244* child = getActor(self->mChildren[i].mId);

                if (child != NULL) {
                    fn_80209D20(child, direction, steps);
                }
            }
        }
        break;
    case 4:
        fn_80208520(self, &pos, &step);
        for (j = 0; j < 4; j++) {
            if (self->mChildren[j].unk_0x04 == 0 && self->mChildren[j].unk_0x20 == 0) {
                UnkActor_80208244* child = getActor(self->mChildren[j].mId);

                if (child != NULL) {
                    fn_80209CF4(child, &pos);
                }
            }
            pos.x += step.x;
            pos.y += step.y;
        }
        self->unk_0x230 |= 0x2000;
        break;
    case 5:
    case 6:
    case 7:
        break;
    }
    self->unk_0x24C = 0;
    self->unk_0x248 = state;
}

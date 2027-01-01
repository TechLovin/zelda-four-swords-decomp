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
typedef struct UnkChild_80208520 {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05[0x20 - 0x5];
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21[0x24 - 0x21];
} UnkChild_80208520; // size 0x24

typedef struct UnkActor_80208520 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x2AC - 0x18];
    /* 0x2AC */ s32 unk_0x2AC; // 0 = row along y, otherwise along x
    /* 0x2B0 */ UnkChild_80208520 mChildren[4];
} UnkActor_80208520;

#pragma cplusplus on

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053F8E0; /* 0.0f */
extern const f32 lbl_8053F8E4; /* 16.0f */
extern const f32 lbl_8053F8F8; /* 1.0f */
extern const f32 lbl_8053F8FC; /* chance of using the short axis */
extern const f32 lbl_8053F908; /* 48.0f */
extern const f32 lbl_8053F90C; /* 1.5f */

s32 fn_801CD354(s32 direction); /* opposite direction */
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801D0020(UnkActor_80208520* self, const Vec2f* pos, s32 player, u8 useShortAxis); /* direction to the player */
s32 fn_801D05F8(UnkActor_80208520* self, const Vec2f* pos, f32 range); /* closest player, negative = none */
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80208520(UnkActor_80208520* self, Vec2f* pos, Vec2f* step);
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F8F8;
}

/* id of an actor, negative = none */
struct UnkActorId {
    s32 mValue;
};

static inline UnkActor_80208520* getActor(s32 id) {
    return (UnkActor_80208520*)fn_801F666C(fn_801F856C(), id);
}

/* average position of the remaining children */
static inline void getCenter(UnkActor_80208520* self, Vec2f* center) {
    s32 id;
    UnkChild_80208520* child;
    f32 y;
    f32 x;
    s32 count;
    s32 i;

    x = lbl_8053F8E0;
    y = x;
    count = 0;
    for (i = 0; i < 4; i++) {
        child = &self->mChildren[i];
        if (child->unk_0x04 == 0 && child->unk_0x20 == 0) {
            UnkActorId actorId = *(UnkActorId*)&child->mId;

            if (actorId.mValue >= 0) {
                UnkActor_80208520* actor = getActor(actorId.mValue);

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
static inline s32 chooseDirection(UnkActor_80208520* self) {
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

void fn_80208520(UnkActor_80208520* self, Vec2f* pos, Vec2f* step) {
    Vec2f center;
    s32 direction;
    f32 offsetX;
    f32 offsetY;
    f32 x;
    f32 y;

    if (self->unk_0x2AC == 0) {
        step->x = lbl_8053F8E0;
        step->y = lbl_8053F8E4;
    } else {
        step->x = lbl_8053F8E4;
        step->y = lbl_8053F8E0;
    }
    getCenter(self, &center);
    direction = fn_801CD354(chooseDirection(self));
    offsetX = lbl_8053F8E0;
    offsetY = lbl_8053F8E0;
    switch (direction) {
    case 0:
        offsetX += lbl_8053F908;
        break;
    case 1:
        offsetX -= lbl_8053F908;
        break;
    case 2:
        offsetY += lbl_8053F908;
        break;
    case 3:
        offsetY -= lbl_8053F908;
        break;
    }
    x = center.x + offsetX - lbl_8053F90C * step->x;
    y = center.y + offsetY - lbl_8053F90C * step->y;
    pos->x = x;
    pos->y = y;
}

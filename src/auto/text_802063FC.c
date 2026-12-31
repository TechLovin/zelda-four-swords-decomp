// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define MAX_ACTORS 1024
#define MAX_CHECKED_ACTORS 20

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec2f mPos;
    /* 0x014 */ u8 unk_0x014[0x198 - 0x14];
    /* 0x198 */ s32 mId;
} UnkActor;

extern Vec2f lbl_8053AC60; // position the actors are sorted around

void* fn_801F856C(void); /* actor manager */
s32 fn_801F7274(void* manager, s32 layer, UnkActor** actors, s32 excludedId);
s32 fn_802068A0(UnkActor** a, UnkActor** b); // compares distances to lbl_8053AC60
void fn_8006D4FC(void* base, u32 count, u32 size, s32 (*compare)(UnkActor** a, UnkActor** b)); // qsort
u8 fn_801CF888(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer);

s32 fn_802063FC(UnkActor* self) {
    UnkActor* actors[MAX_ACTORS];
    Vec2f pos;
    s32 count;
    s32 result;
    UnkActor** actor;
    s32 limit;
    s32 i;

    pos.x = self->mPos.x;
    pos.y = self->mPos.y;
    count = fn_801F7274(fn_801F856C(), self->mLayer, actors, -1);
    if (count >= 2) {
        lbl_8053AC60.x = pos.x;
        lbl_8053AC60.y = pos.y;
        fn_8006D4FC(actors, count, sizeof(actors[0]), fn_802068A0);
    }

    actor = actors;
    result = -1;
    limit = count > MAX_CHECKED_ACTORS ? MAX_CHECKED_ACTORS : count;
    for (i = 0; i < limit; i++, actor++) {
        if (!fn_801CF888(self, &pos, &(*actor)->mPos, self->mLayer)) {
            result = (*actor)->mId;
            break;
        }
    }
    return result;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80127ED8 {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x188];
    /* 0x1A0 */ u32 unk_0x1A0; // actor type
    /* 0x1A4 */ u8 pad_0x1A4[0xB4];
    /* 0x258 */ u8 unk_0x258;
} UnkActor_80127ED8;

typedef struct UnkActorList_80127ED8 {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 ids[1]; // actor ids, real length unknown
} UnkActorList_80127ED8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_80127ED8(UnkActorList_80127ED8* list, const Vec3f* pos) {
    f32 z = pos->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&pos->x;
    s32 i;

    for (i = 0; i < list->count; i++) {
        UnkActor_80127ED8* actor = fn_801F666C(fn_801F856C(), list->ids[i]);

        if (actor != NULL && actor->unk_0x1A0 == 'FZRA' && actor->unk_0x258 != 0) {
            *(__vec2x32float__*)&actor->mPos.x = xy;
            actor->mPos.z = z;
        }
    }
}

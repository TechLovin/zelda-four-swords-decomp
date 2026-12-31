// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80127E20 {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x188];
    /* 0x1A0 */ u32 unk_0x1A0; // actor type
    /* 0x1A4 */ u8 pad_0x1A4[0xB4];
    /* 0x258 */ u8 unk_0x258;
} UnkActor_80127E20;

typedef struct UnkActorList_80127E20 {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 ids[1]; // actor ids, real length unknown
} UnkActorList_80127E20;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_80127E20(UnkActorList_80127E20* list, const Vec3f* pos) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&pos->x;
    f32 z = pos->z;
    s32 i;

    for (i = 0; i < list->count; i++) {
        UnkActor_80127E20* actor = fn_801F666C(fn_801F856C(), list->ids[i]);

        if (actor != NULL && actor->unk_0x1A0 == 'FZRA' && actor->unk_0x258 == 0) {
            *(__vec2x32float__*)&actor->mPos.x = xy;
            actor->mPos.z = z;
        }
    }
}

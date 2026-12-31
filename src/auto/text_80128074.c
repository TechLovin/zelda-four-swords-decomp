// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80128074 {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ u32 mType;
} UnkActor_80128074;

typedef struct UnkActorList_80128074 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ s32 mIds[1]; /* actual length unknown */
} UnkActorList_80128074;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80126A4C(UnkActor_80128074* self, u32 state);

void fn_80128074(UnkActorList_80128074* self) {
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        UnkActor_80128074* actor = fn_801F666C(fn_801F856C(), self->mIds[i]);

        if (actor != NULL && actor->mType == 'FZRA') {
            fn_80126A4C(actor, 16);
        }
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActorList_80131E30 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ s32 mIds[1]; /* mCount entries */
} UnkActorList_80131E30;

typedef struct UnkActor_80131E30 {
    /* 0x000 */ u8 unk_0x0[0x1A0];
    /* 0x1A0 */ u32 mType;
} UnkActor_80131E30;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

UnkActor_80131E30* fn_80131E30(UnkActorList_80131E30* self, s32 index) {
    UnkActor_80131E30* actor;

    if (index < 0 || index >= self->mCount) {
        return NULL;
    }
    actor = fn_801F666C(fn_801F856C(), self->mIds[index]);
    if (actor == NULL) {
        return NULL;
    }
    if (actor->mType != 'FAZR' && actor->mType != 'OPGL') {
        return NULL;
    }
    return actor;
}

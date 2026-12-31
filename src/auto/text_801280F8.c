// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801280F8 {
    /* 0x000 */ u8 pad_0x0[0x1A0];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 pad_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mState;
} UnkActor_801280F8;

typedef struct UnkActorList_801280F8 {
    /* 0x00 */ s32 mCount;
    /* 0x04 */ s32 mIds[1]; // actor ids, real length unknown
} UnkActorList_801280F8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

BOOL fn_801280F8(UnkActorList_801280F8* self) {
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        UnkActor_801280F8* actor = fn_801F666C(fn_801F856C(), self->mIds[i]);

        if (actor != NULL && actor->mType == 'FZRA') {
            switch (actor->mState) {
                case 2:
                case 3:
                case 9:
                    return TRUE;
            }
        }
    }
    return FALSE;
}

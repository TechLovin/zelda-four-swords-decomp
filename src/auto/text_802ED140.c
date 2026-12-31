// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802ED140 {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0;
} UnkActor_802ED140;

typedef struct UnkManager_802ED140 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_802ED140* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_802ED140;

static inline s32 getCount(const UnkManager_802ED140* self) { return self->mCount; }

typedef struct UnkStruct_802ED140 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkStruct_802ED140;

extern void* lbl_8053AAF8;
extern void* lbl_8053AF80;

UnkManager_802ED140* fn_801F856C(void); /* actor manager */
void fn_802AC09C(UnkActor_802ED140* actor);
void fn_80134FBC(void* arg0, s8 arg1);
void fn_80458658(void* self, u8 arg1);

void fn_802ED140(UnkStruct_802ED140* self) {
    s32 count = getCount(fn_801F856C());
    s32 i;

    for (i = 0; i < count; i++) {
        UnkActor_802ED140* actor = fn_801F856C()->mActors[i];

        if (actor != NULL && actor->unk_0x1A0 == 'ITMS') {
            fn_802AC09C(actor);
        }
    }
    fn_80134FBC(lbl_8053AAF8, 0);
    fn_80458658(lbl_8053AF80, 0);
    self->unk_0x11C = 0;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkArg_80130030 {
    /* 0x0 */ s32 mId;
    /* 0x4 */ s32 unk_0x4;
} UnkArg_80130030;

typedef struct UnkActor_80130030 {
    /* 0x000 */ u8 pad_0x000[0x1A0];
    /* 0x1A0 */ u32 mType;
} UnkActor_80130030;

#pragma exceptions on
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_8012FC2C(UnkActor_80130030* actor, s32* arg1);

s32 fn_80130030(UnkArg_80130030* self, s32* arg1) {
    UnkActor_80130030* actor;

    if (self->unk_0x4 <= 0) {
        return 1;
    }
    actor = fn_801F666C(fn_801F856C(), self->mId);
    if (actor == NULL) {
        return 1;
    }
    if (actor->mType != 'OGST') {
        return 1;
    }
    return fn_8012FC2C(actor, arg1);
}

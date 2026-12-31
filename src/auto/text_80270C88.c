// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

u8 fn_80241200(UnkActor* self);
s32 fn_802486A0(UnkActor* self);
s32 fn_80248778(UnkActor* self);
s32 fn_80240888(UnkActor* self);
u8 fn_80270ABC(UnkActor* self);

u8 fn_80270C88(UnkActor* self) {
    if (fn_80241200(self)) {
        return TRUE;
    }
    if (fn_802486A0(self) == 4 && fn_80240888(self) != fn_80248778(self)) {
        return TRUE;
    }
    return fn_80270ABC(self);
}

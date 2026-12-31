// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkTarget_80222CC4 {
    /* 0x000 */ u8 unk_0x0[0x108];
    /* 0x108 */ s32 unk_0x108;
} UnkTarget_80222CC4;

typedef struct UnkActor_80222CC4 {
    /* 0x000 */ u8 unk_0x0[0x2B8];
    /* 0x2B8 */ s32 unk_0x2B8;
} UnkActor_80222CC4;

void fn_80221184(UnkActor_80222CC4* self);
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);

#pragma exceptions on
void fn_80222CC4(UnkActor_80222CC4* self) {
    s32 id;

    fn_80221184(self);
    id = self->unk_0x2B8;
    if (id >= 0) {
        UnkTarget_80222CC4* target = fn_801F666C(fn_801F856C(), id);
        if (target != NULL) {
            target->unk_0x108 = 0;
        }
        self->unk_0x2B8 = -1;
    }
}
#pragma exceptions reset

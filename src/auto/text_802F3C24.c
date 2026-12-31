// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802F3C24 {
    /* 0x000 */ u8 pad_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x23C - 0x11D];
    /* 0x23C */ s32 unk_0x23C;
} UnkActor_802F3C24;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);

void fn_802F3C24(UnkActor_802F3C24* self) {
    s32 id = self->unk_0x23C;

    if (id >= 0) {
        UnkActor_802F3C24* target = fn_801F666C(fn_801F856C(), id);
        if (target != NULL) {
            target->unk_0x11C = 0;
        }
        self->unk_0x23C = -1;
    }
    self->unk_0x11C = 0;
}

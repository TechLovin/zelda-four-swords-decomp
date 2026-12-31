// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkTarget_801719C0 {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkTarget_801719C0;

typedef struct UnkActor_801719C0 {
    /* 0x000 */ u8 unk_0x0[0x108];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x160];
    /* 0x26C */ s32 unk_0x26C;
} UnkActor_801719C0;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);

#pragma exceptions on
void fn_801719C0(UnkActor_801719C0* self) {
    s32 id;

    if (self->unk_0x108 <= 0) {
        id = self->unk_0x26C;
        if (id != 0) {
            UnkTarget_801719C0* target = fn_801F666C(fn_801F856C(), id);
            if (target != NULL) {
                target->unk_0x11C = 0;
                self->unk_0x26C = 0;
            }
        }
    }
}
#pragma exceptions reset

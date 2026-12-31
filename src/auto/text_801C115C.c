// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x50];
    /* 0x50 */ s32 unk_0x50;
} UnkActor;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_801C1768(void* self);

void fn_801C115C(UnkActor* self) {
    s32 id = self->unk_0x50;

    if (id >= 0) {
        void* obj = fn_801F666C(fn_801F856C(), id);

        if (obj != NULL) {
            fn_801C1768(obj);
        }
    }
}

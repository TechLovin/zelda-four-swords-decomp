// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80212FF4 {
    /* 0x00 */ u8 unk_0x0[0x90];
    /* 0x90 */ s32 unk_0x90;
} UnkActor_80212FF4;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_80210D90(void* self);
void fn_801F4F28(void* self);

void fn_80212FF4(UnkActor_80212FF4* self) {
    s32 id = self->unk_0x90;

    if (id >= 0) {
        void* obj = fn_801F666C(fn_801F856C(), id);

        if (obj != NULL) {
            fn_80210D90(obj);
        }
    }
    fn_801F4F28(self);
}

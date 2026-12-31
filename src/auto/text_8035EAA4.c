// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8035EAA4 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234; /* timer */
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C; /* id of another actor */
} UnkActor_8035EAA4;

void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);

void fn_8035EAA4(UnkActor_8035EAA4* self) {
    if (self->unk_0x234 == 0) {
        UnkActor_8035EAA4* target;

        fn_801F0E34(self, 0x30085, 0);
        target = fn_801F666C(fn_801F856C(), self->unk_0x23C);
        if (target != NULL) {
            target->unk_0x238 = 1;
        }
        self->unk_0x234 = 0x78;
        self->unk_0x230++;
    }
}

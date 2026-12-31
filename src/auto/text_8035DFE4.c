// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8035DFE4 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x8];
    /* 0x248 */ s32 unk_0x248;
} UnkActor_8035DFE4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_8035C1C4(UnkActor_8035DFE4* self, s32 arg1, s32 arg2);

void fn_8035DFE4(UnkActor_8035DFE4* self) {
    if (self->unk_0x234 == 0) {
        if (self->unk_0x238 == 0) {
            UnkActor_8035DFE4* target = fn_801F666C(fn_801F856C(), self->unk_0x23C);
            if (target != NULL) {
                target->unk_0x234 = 1;
            }
        } else {
            fn_8035C1C4(self, 6, 0x9B);
            self->unk_0x230++;
        }
    } else if (self->unk_0x234 < 0xF0) {
        self->unk_0x248 = 0x18;
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_801C3B7C
} UnkActor;

extern void fn_801C3B7C(void* arg0, u32 arg1);

void fn_801C27A8(UnkActor* self) {
    if (self->unk_0x230 & 0x4000) {
        switch (self->unk_0x248) {
            case 0:
            case 1:
                fn_801C3B7C(self, 2);
                break;
        }
    }
}

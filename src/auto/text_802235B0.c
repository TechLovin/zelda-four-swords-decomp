// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x44];
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x48[0x248 - 0x48];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

extern const f32 lbl_8053EFB8; /* -0.2f */

void fn_80221250(UnkActor* self);
void fn_801CE4E8(UnkActor* self);

void fn_802235B0(UnkActor* self) {
    switch (self->unk_0x248) {
        case 2:
            fn_80221250(self);
            break;
        case 6:
            self->unk_0x44 += lbl_8053EFB8;
            break;
        default:
            fn_801CE4E8(self);
            break;
    }
}

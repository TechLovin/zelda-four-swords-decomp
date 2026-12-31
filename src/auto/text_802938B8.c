// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0000[0x3FD];
    /* 0x03FD */ u8 unk_0x3FD;
    /* 0x03FE */ u8 pad_0x03FE[0x5A];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 pad_0x0459[0x89B];
    /* 0x0CF4 */ s32 unk_0xCF4;
    /* 0x0CF8 */ u8 pad_0x0CF8[0x555];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

void fn_8024F0E8(UnkActor* actor, s32 arg1);

void fn_802938B8(UnkActor* actor) {
    actor->unk_0x124D = 1;
    actor->unk_0x458 = 0;
    actor->unk_0x3FD = 1;
    if (actor->unk_0xCF4 != 0x1D) {
        fn_8024F0E8(actor, 0x2000C);
    }
}

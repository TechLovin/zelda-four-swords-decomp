/* Functions from 0x8040E700 to 0x8040E720, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x350];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 pad_0x354[0x65A - 0x354];
    /* 0x65A */ u8 unk_0x65A;
    /* 0x65B */ u8 pad_0x65B[0x664 - 0x65B];
    /* 0x664 */ u8 unk_0x664;
} UnkActor;

void fn_8040E700(UnkActor* self) {
    if (self->unk_0x65A == 0) {
        self->unk_0x664 = 0;
        self->unk_0x350 = 8;
    }
}

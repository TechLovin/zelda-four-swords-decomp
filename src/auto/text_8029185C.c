// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x3FC];
    /* 0x03FC */ u8 unk_0x3FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x3FD[0x458 - 0x3FD];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xCF4 - 0x459];
    /* 0x0CF4 */ s32 unk_0xCF4;
    /* 0x0CF8 */ u8 unk_0xCF8[0x124D - 0xCF8];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

void fn_80248004(UnkActor* actor, s32 arg1, u8 arg2);
s32 fn_802486A0(UnkActor* actor);
void fn_8024BAEC(UnkActor* actor);
void fn_8024F0E8(UnkActor* actor, s32 arg1);

void fn_8029185C(UnkActor* actor) {
    actor->unk_0x124D = 1;
    actor->unk_0x458 = 0;
    fn_8024F0E8(actor, 0x10003);

    if (actor->unk_0xCF4 == 0xD) {
        fn_8024F0E8(actor, 0x20067);
        actor->unk_0x3FC = 40;
    } else if (actor->unk_0xCF4 == 0x26) {
        actor->unk_0x3FC = 58;
    }

    if (fn_802486A0(actor) != 4 && fn_802486A0(actor) != 5) {
        fn_80248004(actor, 5, 1);
    }
    fn_8024BAEC(actor);
}

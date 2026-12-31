// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x000[0x3B4];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0x24];
    /* 0x03DC */ s32 unk_0x3DC;
    /* 0x03E0 */ u8 unk_0x3E0[0x8];
    /* 0x03E8 */ s32 unk_0x3E8;
    /* 0x03EC */ u8 unk_0x3EC[0x6C];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x88B];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0x565];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

u8 fn_80240670(UnkActor* actor);
s32 fn_8024EFA0(UnkActor* actor, s32 arg1);

void fn_80292124(UnkActor* actor) {
    actor->unk_0x124D = 1;
    actor->unk_0x458 = 0;
    actor->unk_0x3DC = 3;
    actor->unk_0x3E8 = 3;
    if (!fn_80240670(actor) && actor->unk_0x3B4 >= 8 && actor->unk_0xCE4 < 8) {
        fn_8024EFA0(actor, 0);
    }
}

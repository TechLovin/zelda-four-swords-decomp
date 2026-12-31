// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x358];
    /* 0x358 */ f32 unk_0x358;
    /* 0x35C */ u8 unk_0x35C[0x458 - 0x35C];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459[0x464 - 0x459];
    /* 0x464 */ s32 unk_0x464; /* countdown timer */
} UnkActor;

extern const f32 lbl_8054028C;

void fn_8024F0E8(UnkActor* actor, s32 arg1);

void fn_8027966C(UnkActor* actor) {
    actor->unk_0x464 = 60;
    actor->unk_0x458 = 0;
    fn_8024F0E8(actor, 0x10004);
    actor->unk_0x358 = lbl_8054028C;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
} UnkActor;

extern u8 lbl_804A4038[];

extern UnkActor* fn_801D0F40(UnkActor* actor);

UnkActor* fn_801BDBF0(UnkActor* actor) {
    fn_801D0F40(actor);
    actor->vtable = lbl_804A4038;
    actor->unk_0x2A8 = 0;
    actor->unk_0x2AC = 0;
    return actor;
}

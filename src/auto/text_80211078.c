// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ f32 unk_0x3C; // x, y, z: offset fn_802110A8 recomputes
    /* 0x40 */ f32 unk_0x40;
    /* 0x44 */ f32 unk_0x44;
} UnkActor;

extern const f32 lbl_8053FAF8; /* 0.0f */

extern void fn_802110A8(UnkActor* self);

void fn_80211078(UnkActor* self) {
    self->unk_0x3C = lbl_8053FAF8;
    self->unk_0x40 = lbl_8053FAF8;
    self->unk_0x44 = lbl_8053FAF8;
    fn_802110A8(self);
}

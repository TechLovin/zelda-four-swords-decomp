// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C4];
    /* 0x3C4 */ s16 unk_0x3C4;
    /* 0x3C6 */ u8 unk_0x3C6[0x3DC - 0x3C6];
    /* 0x3DC */ s32 unk_0x3DC;
} UnkActor;


s32 fn_80240888(UnkActor* self);
s32 fn_802486A0(UnkActor* self);
s32 fn_80248778(UnkActor* self);
void fn_80268194(UnkActor* self) {
    if (fn_802486A0(self) == 4 && fn_80240888(self) != fn_80248778(self)) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x1BF;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x1C1;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x1C3;
        } else {
            self->unk_0x3C4 = 0x1C3;
        }
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x3C;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x3D;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x3E;
        } else {
            self->unk_0x3C4 = 0x3F;
        }
    }
}

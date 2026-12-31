// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C4];
    /* 0x3C4 */ u16 unk_0x3C4;
    /* 0x3C6 */ u8 unk_0x3C6[0x3DC - 0x3C6];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x3F9 - 0x3E0];
    /* 0x3F9 */ u8 unk_0x3F9;
    /* 0x3FA */ u8 unk_0x3FA;
    /* 0x3FB */ u8 unk_0x3FB;
} UnkActor;

s32 fn_80240888(UnkActor* self);
s32 fn_802486A0(UnkActor* self);
s32 fn_80248778(UnkActor* self);

#pragma exceptions on

void fn_802671C8(UnkActor* self) {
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
        switch (self->unk_0x3FB) {
            case 0:
                if (self->unk_0x3DC == 0) {
                    self->unk_0x3C4 = 0x1E8;
                } else if (self->unk_0x3DC == 1) {
                    self->unk_0x3C4 = 0x1EC;
                } else if (self->unk_0x3DC == 2) {
                    self->unk_0x3C4 = 0x1F0;
                } else {
                    self->unk_0x3C4 = 0x1F4;
                }
                self->unk_0x3C4 += self->unk_0x3F9;
                break;
            case 1:
                self->unk_0x3C4 = 0x1F8;
                self->unk_0x3C4 += self->unk_0x3F9;
                break;
            case 2:
                if (self->unk_0x3DC == 0) {
                    self->unk_0x3C4 = 0x1FC;
                } else if (self->unk_0x3DC == 1) {
                    self->unk_0x3C4 = 0x200;
                } else if (self->unk_0x3DC == 2) {
                    self->unk_0x3C4 = 0x204;
                } else {
                    self->unk_0x3C4 = 0x208;
                }
                self->unk_0x3C4 += self->unk_0x3F9;
                break;
            case 3:
                self->unk_0x3C4 = 0x358;
                self->unk_0x3C4 += self->unk_0x3F9;
                break;
        }
    }
}

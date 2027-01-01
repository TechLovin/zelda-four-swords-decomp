// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C4];
    /* 0x3C4 */ u16 unk_0x3C4;
    /* 0x3C6 */ u8 unk_0x3C6[0x3DC - 0x3C6];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x3FB - 0x3E0];
    /* 0x3FB */ u8 unk_0x3FB;
    /* 0x3FC */ u8 unk_0x3FC[0x45C - 0x3FC];
    /* 0x45C */ s32 unk_0x45C;
} UnkActor;

s32 fn_80240888(UnkActor* self);
s32 fn_802486A0(UnkActor* self);
s32 fn_80248778(UnkActor* self);

#pragma exceptions on

void fn_80267ECC(UnkActor* self) {
    if (self->unk_0x3FB >= 8) {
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
    } else {
        switch (self->unk_0x45C) {
            case 0:
                if (self->unk_0x3DC == 0) {
                    self->unk_0x3C4 = 0x20;
                } else if (self->unk_0x3DC == 1) {
                    self->unk_0x3C4 = 0x27;
                } else if (self->unk_0x3DC == 2) {
                    self->unk_0x3C4 = 0x2E;
                } else {
                    self->unk_0x3C4 = 0x35;
                }
                break;
            case 1:
                if (self->unk_0x3DC == 0) {
                    self->unk_0x3C4 = 0x232;
                } else if (self->unk_0x3DC == 1) {
                    self->unk_0x3C4 = 0x23A;
                } else if (self->unk_0x3DC == 2) {
                    self->unk_0x3C4 = 0x242;
                } else {
                    self->unk_0x3C4 = 0x24A;
                }
                break;
            case 2:
                if (self->unk_0x3DC == 0) {
                    self->unk_0x3C4 = 0x252;
                } else if (self->unk_0x3DC == 1) {
                    self->unk_0x3C4 = 0x256;
                } else if (self->unk_0x3DC == 2) {
                    self->unk_0x3C4 = 0x25A;
                } else {
                    self->unk_0x3C4 = 0x25E;
                }
                break;
            case 3:
                if (self->unk_0x3DC == 0) {
                    self->unk_0x3C4 = 0x27A;
                } else if (self->unk_0x3DC == 1) {
                    self->unk_0x3C4 = 0x27E;
                } else if (self->unk_0x3DC == 2) {
                    self->unk_0x3C4 = 0x282;
                } else {
                    self->unk_0x3C4 = 0x286;
                }
                break;
            case 4:
                if (self->unk_0x3DC == 0) {
                    self->unk_0x3C4 = 0x262;
                } else if (self->unk_0x3DC == 1) {
                    self->unk_0x3C4 = 0x268;
                } else if (self->unk_0x3DC == 2) {
                    self->unk_0x3C4 = 0x26E;
                } else {
                    self->unk_0x3C4 = 0x274;
                }
                self->unk_0x3C4 += self->unk_0x3FB;
                return;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0[0x3FA];
    /* 0x03FA */ u8 unk_0x3FA; // frame counter
    /* 0x03FB */ u8 unk_0x3FB;
    /* 0x03FC */ u8 pad_0x3FC[0xCAD - 0x3FC];
    /* 0x0CAD */ u8 unk_0xCAD;
} UnkActor;

u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */
void fn_80268B3C(UnkActor* self);

void fn_80277104(UnkActor* self) {
    if (self->unk_0x3FA < 2) {
        self->unk_0x3FB = 0;
    } else if (self->unk_0x3FA < 6) {
        self->unk_0x3FB = 1;
    } else if (self->unk_0x3FA < 10) {
        self->unk_0x3FB = 2;
    } else {
        self->unk_0x3FB = 3;
    }

    if (self->unk_0x3FA >= 14) {
        if (self->unk_0xCAD != 0) {
            fn_80251AEC(self, 8);
        } else {
            fn_80251AEC(self, 0);
        }
    } else {
        self->unk_0x3FA++;
    }
    fn_80268B3C(self);
}

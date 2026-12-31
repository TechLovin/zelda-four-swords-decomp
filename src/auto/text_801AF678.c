// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor801AF678 {
    /* 0x000 */ u8 pad_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 pad_0x238[0x240 - 0x238];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 pad_0x244[0x24C - 0x244];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 pad_0x250[0x254 - 0x250];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C;
} UnkActor801AF678;

void fn_801AF7D0(UnkActor801AF678* self, s32 state);

void fn_801AF678(UnkActor801AF678* self) {
    if (self->unk_0x234 == 0) {
        self->unk_0x24C = self->unk_0x254;
        self->unk_0x24C += self->unk_0x240;
        self->unk_0x234 = 5;

        switch (self->unk_0x258) {
        case 0:
        case 2:
        case 4:
        case 6:
            self->unk_0x240++;
            self->unk_0x240 &= 3;
            break;
        case 1:
            self->unk_0x240++;
            self->unk_0x240 &= 3;
            if (self->unk_0x240 == 0) {
                fn_801AF7D0(self, 2);
                self->unk_0x25C = 1;
            }
            break;
        case 3:
            self->unk_0x240++;
            if (self->unk_0x240 > 2) {
                fn_801AF7D0(self, 0);
                self->unk_0x25C = 1;
            }
            break;
        case 5:
            self->unk_0x240++;
            self->unk_0x240 &= 3;
            if (self->unk_0x240 == 0) {
                fn_801AF7D0(self, 6);
                self->unk_0x25C = 1;
            }
            break;
        case 7:
            self->unk_0x240++;
            if (self->unk_0x240 > 2) {
                fn_801AF7D0(self, 4);
                self->unk_0x25C = 1;
            }
            break;
        }
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8035E274 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
} UnkActor_8035E274;

u8 fn_8035C15C(UnkActor_8035E274* self, s32 sequence);
void fn_8035C1C4(UnkActor_8035E274* self, s32 sequence, s32 arg2);

void fn_8035E274(UnkActor_8035E274* self) {
    if (self->unk_0x238 == 0) {
        if (fn_8035C15C(self, 0) == TRUE) {
            fn_8035C1C4(self, 1, 0x21B);
            self->unk_0x240 = 0;
            self->unk_0x238 = 4;
        }
    } else if (self->unk_0x238 == 4) {
        if (fn_8035C15C(self, 1) == TRUE) {
            fn_8035C1C4(self, 1, 0x21B);
        }
    } else if (self->unk_0x238 == 1) {
        fn_8035C1C4(self, 3, 0x274);
        self->unk_0x240 = 1;
        self->unk_0x238 = 2;
    } else if (self->unk_0x238 == 2) {
        if (fn_8035C15C(self, 2) == TRUE) {
            fn_8035C1C4(self, 2, 0x274);
        }
    } else if (self->unk_0x238 == 3) {
        self->unk_0x248 = 3;
        self->unk_0x244 = 0x45;
        self->unk_0x24C = 0;
        self->unk_0x230 = 2;
        self->unk_0x238 = 0;
    }
}

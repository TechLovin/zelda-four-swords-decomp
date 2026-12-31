// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80441444 {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ s16 unk_0xC;
    /* 0x0E */ u8 unk_0xE;
} UnkStruct_80441444;

void* fn_802D6A9C(void);
u8 fn_802D39CC(void*);

void fn_80441444(UnkStruct_80441444* self) {
    if (!fn_802D39CC(fn_802D6A9C())) {
        self->unk_0xE = 1;
        self->unk_0xC = 0;
    }
}

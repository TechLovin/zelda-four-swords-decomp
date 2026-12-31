// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230; // flags
} UnkActor;

void fn_801CDD58(UnkActor* self);

void fn_801E6F80(UnkActor* self) {
    if (!(self->unk_0x230 & 0x8000)) {
        fn_801CDD58(self);
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8015DEFC {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234[3]; /* countdown timers */
} UnkActor_8015DEFC;

void fn_8015EA2C(UnkActor_8015DEFC* self);
void fn_8015DF7C(UnkActor_8015DEFC* self);

void fn_8015DEFC(UnkActor_8015DEFC* self) {
    s32 i;

    fn_8015EA2C(self);
    if (self->unk_0x230 != 5) {
        fn_8015DF7C(self);
    }
    for (i = 0; i < 3; i++) {
        if (self->unk_0x234[i] > 0) {
            self->unk_0x234[i]--;
        }
    }
}

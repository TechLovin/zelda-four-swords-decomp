/* Functions from 0x8027CB9C to 0x8027CBB0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x436];
    /* 0x436 */ u8 unk_0x436;
    /* 0x437 */ u8 unk_0x437[0x458 - 0x437];
    /* 0x458 */ u8 unk_0x458;
} UnkActor;

void fn_8027CB9C(UnkActor* self) {
    self->unk_0x458 = 0;
    self->unk_0x436 = 1;
}

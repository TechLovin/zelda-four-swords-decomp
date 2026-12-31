/* Functions from 0x802922D0 to 0x802922EC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x3F9];
    /* 0x03F9 */ u8 unk_0x3F9;
    /* 0x03FA */ u8 unk_0x3FA;
    /* 0x03FB */ u8 unk_0x3FB;
    /* 0x03FC */ u8 unk_0x3FC[0x458 - 0x3FC];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x124D - 0x459];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

void fn_802922D0(UnkActor* actor) {
    actor->unk_0x124D = 1;
    actor->unk_0x458 = 0;
    actor->unk_0x3FB = 1;
    actor->unk_0x3F9 = 0;
}

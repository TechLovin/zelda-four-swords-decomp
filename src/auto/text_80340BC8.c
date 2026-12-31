/* Functions from 0x80340BC8 to 0x80340BF0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x10];
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ u8 unk_0x14[0x14];
    /* 0x028 */ f32 unk_0x28;
    /* 0x02C */ u8 unk_0x2C[0x280];
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u8 unk_0x2AE;
    /* 0x2AF */ u8 unk_0x2AF;
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B2 */ s16 unk_0x2B2;
} UnkActor;

void fn_80340BC8(UnkActor* actor) {
    actor->unk_0x2AC = 0;
    actor->unk_0x2AD = 0;
    actor->unk_0x2AE = 0;
    actor->unk_0x2AF = 0;
    actor->unk_0x2B2 = 0;
    actor->unk_0x2B0 = 0;
    actor->unk_0x10 = actor->unk_0x28;
}

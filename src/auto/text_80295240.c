/* Functions from 0x80295240 to 0x80295268, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x344];
    /* 0x0344 */ f32 unk_0x344;
    /* 0x0348 */ f32 unk_0x348;
    /* 0x034C */ f32 unk_0x34C;
    /* 0x0350 */ u8 unk_0x350[0x458 - 0x350];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x124D - 0x459];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

extern const f32 lbl_805405B4;
extern const f32 lbl_80540644;

void fn_80295240(UnkActor* actor) {
    actor->unk_0x124D = 1;
    actor->unk_0x458 = 0;
    actor->unk_0x344 = lbl_805405B4;
    actor->unk_0x348 = lbl_80540644;
    actor->unk_0x34C = lbl_805405B4;
}

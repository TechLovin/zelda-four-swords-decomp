/* Functions from 0x8025C79C to 0x8025C7BC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8025C79C {
    /* 0x000 */ u8 unk_0x0[0x344];
    /* 0x344 */ f32 unk_0x344;
    /* 0x348 */ f32 unk_0x348;
    /* 0x34C */ f32 unk_0x34C;
    /* 0x350 */ u8 unk_0x350[0x40C - 0x350];
    /* 0x40C */ s32 unk_0x40C;
    /* 0x410 */ u8 unk_0x410[0x458 - 0x410];
    /* 0x458 */ u8 unk_0x458;
} UnkStruct_8025C79C;

extern const f32 lbl_805400C4; /* 0.0f */

void fn_8025C79C(UnkStruct_8025C79C* arg0) {
    arg0->unk_0x458 = 0;
    arg0->unk_0x344 = lbl_805400C4;
    arg0->unk_0x348 = lbl_805400C4;
    arg0->unk_0x34C = lbl_805400C4;
    arg0->unk_0x40C = 0;
}

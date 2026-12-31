/* Functions from 0x80259778 to 0x80259784, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80259778 {
    /* 0x000 */ u8 unk_0x0[0x34C];
    /* 0x34C */ f32 unk_0x34C;
} UnkStruct_80259778;

extern const f32 lbl_8054010C; /* 5.4f */

void fn_80259778(UnkStruct_80259778* arg0) {
    arg0->unk_0x34C = lbl_8054010C;
}

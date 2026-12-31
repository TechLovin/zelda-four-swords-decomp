/* Functions from 0x801162B8 to 0x801162E0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801162B8 {
    /* 0x000 */ u8 pad_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_801162B8;

BOOL fn_801162B8(UnkStruct_801162B8* arg0) {
    switch (arg0->unk_0x230) {
        case 0xB:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 fn_801162D8(UnkStruct_801162B8* arg0) {
    return arg0->unk_0x230;
}

/* Functions from 0x8010FA54 to 0x8010FA8C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8010FA54 {
    /* 0x000 */ u8 unk_0x000[0x238];
    /* 0x238 */ s32 unk_0x238;
} UnkStruct_8010FA54;

BOOL fn_8010FA54(UnkStruct_8010FA54* arg0) {
    switch (arg0->unk_0x238) {
        case 0x2F:
        case 0x3D:
        case 0x3E:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 fn_8010FA84(UnkStruct_8010FA54* arg0) {
    return arg0->unk_0x238;
}


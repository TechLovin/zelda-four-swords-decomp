/* Functions from 0x80026560 to 0x80026E94, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80026560 {
    /* 0x000 */ u8 unk_0x0[0x2C5];
    /* 0x2C5 */ u8 unk_0x2C5;
    /* 0x2C6 */ u8 unk_0x2C6;
} UnkStruct_80026560;

void fn_80026560(s32 type, void* arg1, UnkStruct_80026560* arg2) {
    switch (type) {
        case 1:
            arg2->unk_0x2C5 = TRUE;
            break;
        case 0:
            arg2->unk_0x2C6 = TRUE;
            break;
    }
}

s32 fn_80026D88(void) {
    return 6;
}

s32 fn_80026E78(void) {
    return 0;
}

s32 fn_80026E80(void) {
    return 0;
}

void fn_80026E88(void) {

}

s32 fn_80026E8C(void) {
    return 0;
}


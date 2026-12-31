/* Functions from 0x803A85E4 to 0x803A8600, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AD98 {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ s32 unk_0xC;
} UnkStruct_8053AD98;

extern UnkStruct_8053AD98* lbl_8053AD98;

s32 fn_803A85E4(void) {
    if (lbl_8053AD98 != NULL) {
        return lbl_8053AD98->unk_0xC;
    }
    return 4;
}

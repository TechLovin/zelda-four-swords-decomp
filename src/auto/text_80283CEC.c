/* Functions from 0x80283CEC to 0x80283D00, found by decomp-toolkit. */
#include "common.h"
typedef struct UnkStruct_8025AEB0 {
    /* 0x0000 */ u8 unk_0x0[0x458];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x11F8 - 0x459];
    /* 0x11F8 */ s32 unk_0x11F8;
    /* 0x11FC */ u8 unk_0x11FC[0x124D - 0x11FC];
    /* 0x124D */ u8 unk_0x124D;
} UnkStruct_8025AEB0;


void fn_80283CEC(UnkStruct_8025AEB0* arg0) {
    arg0->unk_0x124D = 1;
    arg0->unk_0x458 = 0;
}

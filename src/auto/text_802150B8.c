/* Functions from 0x802150B8 to 0x802150FC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802150B8_Sub {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
    /* 0x10 */ u8 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkStruct_802150B8_Sub; /* size = 0x18 */

typedef struct UnkStruct_802150B8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ UnkStruct_802150B8_Sub unk_0x04;
    /* 0x1C */ UnkStruct_802150B8_Sub unk_0x1C;
    /* 0x34 */ s32 unk_0x34;
} UnkStruct_802150B8; /* size = 0x38 */

extern void* lbl_8049C178[];
extern void* lbl_804A64A8[];

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct CARDFileInfo CARDFileInfo;

/* one 0x2000-byte block of the memory card file */
typedef struct UnkSaveBlock_8051E2C0 {
    /* 0x0000 */ u8 unk_0x0000[3];
    /* 0x0003 */ u8 unk_0x0003;
    /* 0x0004 */ u8 unk_0x0004;
    /* 0x0005 */ u8 unk_0x0005[0x2000 - 5];
} UnkSaveBlock_8051E2C0; // size 0x2000

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x244];
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
    /* 0x247 */ u8 unk_0x247[0x10D];
} UnkStruct_80529DEC; // size 0x354

extern UnkSaveBlock_8051E2C0 lbl_8051E2C0;
extern UnkStruct_80529DEC lbl_80529DEC;

s32 fn_80057EBC(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset); /* CARDRead */

s32 fn_803BAE68(CARDFileInfo* fileInfo) {
    UnkSaveBlock_8051E2C0* block = &lbl_8051E2C0;
    s32 result = fn_80057EBC(fileInfo, block, sizeof(*block), 0x2000);
    if (result != 0) {
        result = fn_80057EBC(fileInfo, block, sizeof(*block), 0x4000);
        if (result != 0) {
            return result;
        }
    }
    lbl_80529DEC.unk_0x244 = block->unk_0x0003;
    lbl_80529DEC.unk_0x246 = block->unk_0x0004;
    return 0;
}

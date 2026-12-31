// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Message info block of a BMG file ("INF1"), right after the 0x20-byte file header.
typedef struct BmgInfoEntry {
    /* 0x0 */ u32 offset;
    /* 0x4 */ u16 messageId;
    /* 0x6 */ u16 unk_0x6;
} BmgInfoEntry;

typedef struct BmgInfoBlock {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 entryCount;
    /* 0x0A */ u16 entrySize;
    /* 0x0C */ u8 unk_0x0C[0x4];
    /* 0x10 */ BmgInfoEntry entries[1];
} BmgInfoBlock;

typedef struct UnkStruct_8053AD78 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8* unk_0x08;
} UnkStruct_8053AD78;

extern UnkStruct_8053AD78* lbl_8053AD78;

s32 fn_8038A984(void* arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4, u16 arg5);

s32 fn_8038C60C(void* arg0, s32 arg1, s32 arg2, u32 messageId, s32 arg4, u16 arg5) {
    u32 i;
    BmgInfoBlock* info = (BmgInfoBlock*)(lbl_8053AD78->unk_0x08 + 0x20);
    u32 count = info->entryCount;

    for (i = 0; i < count; i++) {
        if (info->entries[i].messageId == messageId) {
            messageId = i;
            break;
        }
    }

    if (i >= count) {
        messageId = 0x12B;
    }

    return fn_8038A984(arg0, arg1, arg2, messageId, arg4, arg5);
}

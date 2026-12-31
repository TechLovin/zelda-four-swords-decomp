/* Functions from 0x80383E2C to 0x80383EB0, found by decomp-toolkit. */
#include "common.h"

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

char* fn_80383E2C(s32 index, char* code) {
    BmgInfoBlock* info = (BmgInfoBlock*)(lbl_8053AD78->unk_0x08 + 0x20);
    char* data = (char*)info + info->size; // "DAT1" block
    char* text = data + info->entries[index].offset + 8;

    *code = 0;

    if (text[0] == 0x1A && text[2] == 2) {
        switch (text[4]) {
        case 7:
        case 16:
        case 23:
        case 24:
        case 29:
        case 32:
        case 33:
        case 35:
        case 42:
        case 44:
        case 48:
        case 51:
            *code = text[4];
            return text;
        }
    }

    return NULL;
}

/* Functions from 0x802D39B8 to 0x802D3A18, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802D39B8 {
    /* 0x00000 */ u8 unk_0x00000[0x131A8];
    /* 0x131A8 */ s32 unk_0x131A8[1];
} UnkStruct_802D39B8;

typedef struct UnkGrid_802D39CC {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 mColumn;
    /* 0x18 */ s32 mRow;
    /* 0x1C */ u8 unk_0x1C[0x44];
    /* 0x60 */ u8 mCells[1][10];
} UnkGrid_802D39CC;

void fn_802D39B8(UnkStruct_802D39B8* self, s32 index, s32 value) {
    self->unk_0x131A8[index] = value;
}

u8 fn_802D39CC(UnkGrid_802D39CC* self) {
    if (self->mRow == self->unk_0x10 && self->mColumn == self->unk_0x0C) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_802D39FC(UnkGrid_802D39CC* self) {
    return self->mCells[self->mRow][self->mColumn];
}


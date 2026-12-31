// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkNode {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ struct UnkNode* unk_0x30;
} UnkNode;
typedef struct UnkNodeOwner {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkNode* unk_0x0C;
} UnkNodeOwner;


void* fn_800EC188(UnkNode* node, void* data, u32 size);
void* fn_8013D5B0(UnkNodeOwner* self, void* data, u32 size) {
    return fn_800EC188(self->unk_0x0C, data, size);
}

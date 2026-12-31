/* Functions from 0x8025F648 to 0x8025F698, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer_8025F648 {
    /* 0x000 */ u8 pad_0x000[0xD64];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD68 */ s32 unk_0xD68; /* actor id, -1 = none */
    /* 0xD6C */ u32 unk_0xD6C; /* four-character code, 'NULL' = none */
} UnkPlayer_8025F648;

u32 fn_8025F648(UnkPlayer_8025F648* self) {
    if (self->unk_0xD64 == 1) {
        return self->unk_0xD6C;
    }
    return 'NULL';
}

s32 fn_8025F668(UnkPlayer_8025F648* self) {
    if (self->unk_0xD64 == 1) {
        return self->unk_0xD68;
    }
    return -1;
}

u8 fn_8025F684(UnkPlayer_8025F648* self) {
    return self->unk_0xD64 == 1;
}


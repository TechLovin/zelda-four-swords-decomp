/* Functions from 0x8040E278 to 0x8040E298, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8040E278 {
    /* 0x000 */ u8 unk_0x0[0x350];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 unk_0x354[0x384 - 0x354];
    /* 0x384 */ s32 unk_0x384;
} UnkStruct_8040E278;

void fn_8040E278(UnkStruct_8040E278* self) {
    if (++self->unk_0x384 > 100) {
        self->unk_0x350 = 0x15;
    }
}

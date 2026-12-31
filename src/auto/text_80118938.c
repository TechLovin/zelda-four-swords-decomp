// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* same vector as in text_801188E0.c */
typedef struct UnkVector {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ s32* begin;
    /* 0x8 */ s32* end;
} UnkVector;

/* makes room for count elements at pos; returns end when out of memory */
s32* fn_801189B0(UnkVector* self, s32* pos, u32 count);

void fn_80118938(UnkVector* self, s32* pos, u32 count, const s32* value) {
    if (count != 0) {
        s32* dst = fn_801189B0(self, pos, count);

        if (dst != self->end) {
            s32 fill = *value;

            for (; count != 0; count--) {
                if (dst != NULL) {
                    *dst = fill;
                }
                dst++;
            }
        }
    }
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80215B6C {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x18];
} UnkStruct_80215B6C; /* size = 0x24 */

extern void* lbl_8053AED0;
extern const s32 lbl_8046A590[4];

void fn_8043D874(void* self, s32 arg1, s32 arg2, u8 arg3);

void fn_80215B6C(UnkStruct_80215B6C* arg0, s32 arg1) {
    UnkStruct_80215B6C* entry = &arg0[arg1];
    s32 index = entry->unk_0x08;

    if (index >= 0 && index < 4) {
        s32 value = lbl_8046A590[index];

        if (value > 0) {
            fn_8043D874(lbl_8053AED0, entry->unk_0x04, value, 0);
        }
    }
}

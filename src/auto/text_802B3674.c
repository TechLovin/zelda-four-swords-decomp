// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x60];
    /* 0x60 */ u32 unk_0x60; /* current sound id, set by fn_80458FF0 */
} UnkStruct_8053AF80;

extern UnkStruct_8053AF80* lbl_8053AF80;

u8 fn_802DEBF8(void);
void fn_80458FF0(UnkStruct_8053AF80* self, u32 soundId, u8 arg2, u8 arg3);

void fn_802B3674(void) {
    u32 soundId = lbl_8053AF80->unk_0x60;

    if (!fn_802DEBF8() && soundId != 0 &&
        !(soundId == 0x1000021 || soundId == 0x1000009 || soundId == 0x1000018 || soundId == 0x1000019 ||
          soundId == 0x1000001 || soundId == 0x100000D || soundId == 0x1000007 || soundId == 0x100002E ||
          soundId == 0x1000029 || soundId == 0x1000024) &&
        soundId != 0x100000E) {
        fn_80458FF0(lbl_8053AF80, 0x100000E, 0, 0);
    }
}

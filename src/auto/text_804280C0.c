// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern u8 lbl_8053AEBD;
extern const f32 lbl_80543AA4;
extern const f32 lbl_80543AA8;
extern const f32 lbl_80543AAC;
BOOL fn_804286B4(s32 volume, s32 time);
void fn_804280C0(f32 volume) {
    s32 level;

    if (lbl_8053AEBD == 0) {
        if (volume >= lbl_80543AA4) {
            level = 0x7F;
        } else if (volume <= lbl_80543AA8) {
            level = 0;
        } else {
            level = volume / lbl_80543AAC;
        }
        fn_804286B4(level, 0);
    }
}

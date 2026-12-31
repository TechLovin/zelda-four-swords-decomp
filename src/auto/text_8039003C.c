// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD80;

s32 fn_8040F474(void);
s32 fn_80414F6C(void);

s32 fn_8039003C(void) {
    if (lbl_8053AD80 != NULL) {
        if (lbl_8053AAF8->unk_0x7F) {
            return fn_8040F474();
        }
        return fn_80414F6C();
    }
    return 6;
}

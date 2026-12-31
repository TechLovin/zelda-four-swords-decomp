// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[4];
    /* 0x83 */ u8 unk_0x83;
} UnkStruct_8053AAF8;


extern UnkStruct_8053AAF8* lbl_8053AAF8;
void fn_80138B7C(void* arg0);
void fn_8022AD64(void) {
    fn_80138B7C(lbl_8053AAF8);
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[3];
    /* 0x83 */ u8 unk_0x83;
} UnkStruct_8053AAF8;


extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053ADF8;
extern void* lbl_8053AE00;
void fn_804108B4(void* self);
void fn_804170B0(void* self);
void fn_803900C8(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        fn_804108B4(lbl_8053ADF8);
    } else {
        fn_804170B0(lbl_8053AE00);
    }
}

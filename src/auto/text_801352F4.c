// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[4];
    /* 0x83 */ u8 unk_0x83;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053ACA8;
extern void* lbl_8053AD30;
extern void* lbl_8053AD68;

void fn_802B1610(void* arg0, s32 arg1, void* arg2);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
void fn_8037A708(void* arg0);

void fn_80021840(void);
void fn_801365A8(void) {
    fn_80021840();
}

s32 fn_80138AB0(void) {
    if (lbl_8053AAF8->unk_0x7E == 1) {
        if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0)) && fn_8030A308(lbl_8053AD30, fn_8030AAF4(1)) &&
            fn_8030A308(lbl_8053AD30, fn_8030AAF4(2)) && fn_8030A308(lbl_8053AD30, fn_8030AAF4(3))) {
            return 1;
        }
    } else if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0))) {
        return 1;
    }
    return 0;
}

void fn_80139958(void) {
    fn_8037A708(lbl_8053AD68);
}

s32 fn_8013997C(s32 arg0) {
    return (lbl_8053AAF8->unk_0x83 >> (arg0 * 2)) & 3;
}

void fn_80139994(s32 arg0, void* arg1) {
    fn_802B1610(lbl_8053ACA8, arg0, arg1);
}


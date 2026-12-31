// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80427E58 {
    /* 0x00 */ u8 unk_0x0[0x10];
    /* 0x10 */ s32 (*unk_0x10)(void);
    /* 0x14 */ void (*unk_0x14)(f32 volume);
    /* 0x18 */ u32 (*unk_0x18)(void);
} UnkStruct_80427E58;

extern const char* lbl_8053AEB4; // path of the movie to open
extern u8 lbl_8053AEBD;
extern u16 lbl_8053AEBE;

const char* fn_80427F34(s32 index);
void fn_804280C0(f32 volume);
s32 fn_80428134(void);
BOOL fn_8042840C(void);
u32 fn_804287EC(void);
void fn_8042E1E4(s32 arg0, u16 arg1);
s32 fn_8042E1F4(void);
u16 fn_8042E1FC(s32 arg0);

BOOL fn_80427E58(UnkStruct_80427E58* arg0, s32 index) {
    const char* path;

    lbl_8053AEBE = fn_8042E1FC(fn_8042E1F4());
    fn_8042E1E4(fn_8042E1F4(), 1);
    lbl_8053AEBD = FALSE;
    arg0->unk_0x10 = fn_80428134;
    arg0->unk_0x14 = fn_804280C0;
    arg0->unk_0x18 = fn_804287EC;

    path = fn_80427F34(index);
    if (path != NULL) {
        lbl_8053AEB4 = path;
        if (!(u8)fn_8042840C()) {
            lbl_8053AEBD = TRUE;
            return FALSE;
        }
        return TRUE;
    }

    lbl_8053AEB4 = fn_80427F34(0);
    if (!(u8)fn_8042840C()) {
        lbl_8053AEBD = TRUE;
        return FALSE;
    }
    return TRUE;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkClass_8037B0B8 {
    /* 0x0 */ void** mVtable;
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ void* unk_0x8;
    /* 0xC */ u8 unk_0xC;
} UnkClass_8037B0B8; // size 0x10

#pragma cplusplus on

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8037B0B8* lbl_8053AD70;
extern void* lbl_8053AF40;
extern void* lbl_8053AF48;

s32 fn_8044F664(void);
bool fn_8044F680(void* self);
s32 fn_80453AF8(void);
bool fn_80453B14(void* self);
}

/* Same body as fn_8037AE60, plus the check that the object exists. */
static inline s32 getState(void) {
    if (lbl_8053AD70 != NULL) {
        if (lbl_8053AAF8->unk_0x7F != 0) {
            return fn_8044F664();
        }
        return fn_80453AF8();
    }
    return 9;
}

s32 fn_8037AEAC(UnkClass_8037B0B8* self) {
    s32 result = 0;

    if (lbl_8053AAF8->unk_0x7F != 0) {
        result = fn_8044F680(lbl_8053AF40);
    } else {
        result = fn_80453B14(lbl_8053AF48);
    }
    if (getState() != 9) {
        self->unk_0xC = 0;
    }
    return result;
}

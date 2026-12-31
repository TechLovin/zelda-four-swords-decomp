// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801F6884 {
    /* 0x0000 */ u8 pad_0x0[0x3041];
    /* 0x3041 */ u8 unk_0x3041; /* one bit per player */
} UnkStruct_801F6884;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

#pragma cplusplus on
extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD70;
extern const f32 lbl_8053F808; /* 0.05f */

u8 fn_802300EC(s32 player);
s32 fn_80230AD4(s32 player);
void fn_80230C6C(s32 player);
u8 fn_8023E854(s32 player);
u8 fn_8023ED8C(s32 player);
u8 fn_8023F264(s32 player);
void fn_8037AE00(void* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_801F68E0(UnkStruct_801F6884* self) {
    UnkStruct_8053AB10_30* obj = lbl_8053AB10->unk_0x30;

    if (obj->unk_0x284 == 0) {
        obj->unk_0x284 = 1;
        obj->unk_0x28C = lbl_8053F808;
    }

    s32 count = 0;
    u8 players = 0;
    for (s32 i = 0; i < 4; i++) {
        if (fn_8023F264(i) && fn_8023ED8C(i)) {
            fn_80230C6C(i);
            count++;
        }
    }
    if (count != 0) {
        return FALSE;
    }

    for (s32 i = 0; i < 4; i++) {
        if (fn_8023F264(i)) {
            players |= 1 << i;
        }
    }

    for (s32 i = 0; i < 4; i++) {
        if (fn_8023F264(i) && fn_802300EC(i) == TRUE && !fn_8023E854(i)) {
            fn_80230AD4(i);
            self->unk_0x3041 |= 1 << i;
        }
    }

    if (self->unk_0x3041 == players) {
        fn_8037AE00(lbl_8053AD70);
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset

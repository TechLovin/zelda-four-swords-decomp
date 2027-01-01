// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_8053ACE8[4];
extern u8 lbl_8053ACF4[4];
extern u8 lbl_8053ACF8[4];
extern s32 lbl_80506D88[4];
extern s32 lbl_80506D98[4];

s32 fn_8022F340(s32 index);
void* fn_802D6A9C(void);
u8 fn_802D7804(void* scene, s32 id, s32 arg2);

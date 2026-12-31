// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802D0B84 UnkStruct_802D0B84;

// The class's vtable is lbl_804A93D0; fn_802D0B84 is its entry at 0x48.
typedef struct UnkVtbl_802D0B84 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ void (*unk_0x24)(UnkStruct_802D0B84* self); // fn_802D0BD4
} UnkVtbl_802D0B84;

struct UnkStruct_802D0B84 {
    /* 0x0 */ UnkVtbl_802D0B84* vtbl;
};

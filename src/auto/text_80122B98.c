// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkObject UnkObject;

typedef struct UnkObjectVtable {
    /* 0x00 */ u8 unk_0x0[0xC4];
    /* 0xC4 */ u8 (*unk_0xC4)(UnkObject* self);
} UnkObjectVtable;

struct UnkObject {
    /* 0x0 */ UnkObjectVtable* vtable;
};

extern const f32 lbl_8053C9B4; /* 0.0f */
extern const f32 lbl_8053C9BC;

u8 fn_8022E438(s32 index, s32 otherIndex);
s32 fn_80230CFC(s32 index);

static inline s32 getLastLinkedIndex(s32 index) {
    s32 result;
    s32 i;

    if (index < 0 || index >= 4) {
        return index;
    }

    result = index;
    for (i = 0; i < 4; i++) {
        if (fn_8022E438(i, index)) {
            result = i;
        }
    }
    return result;
}


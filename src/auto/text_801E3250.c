// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct UnkActor_801E3250 {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ u32 unk_0x90;
} UnkActor_801E3250;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7884(void* manager, u32 type, s32 arg2);

s32 fn_801E3250(s32 arg0, u8 arg1) {
    s32 id;
    s32 result = 0;

    id = fn_801F7884(fn_801F856C(), 'TINB', arg0);
    if (id >= 0) {
        UnkActor_801E3250* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            u32 kind;

            if (arg1) {
                kind = (actor->unk_0x90 >> 4) & 0xF;
            } else {
                kind = actor->unk_0x90 & 0xF;
            }
            if (kind == 0) {
                result = 1;
            } else if (lbl_8053AAF8->unk_0x7E == 0) {
                if (kind == 2) {
                    result = 1;
                }
            } else if (kind == 1) {
                result = 1;
            }
        }
    }
    return result;
}

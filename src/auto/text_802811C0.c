// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_802811C0 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_802811C0;

typedef struct UnkStruct_802811C0 {
    /* 0x0000 */ u8 unk_0x0[0xB28];
    /* 0x0B28 */ s32 unk_0xB28;
    /* 0x0B2C */ u8 unk_0xB2C[0x800];
    /* 0x132C */ UnkChild_802811C0* unk_0x132C;
    /* 0x1330 */ u8 unk_0x1330[0x2C];
    /* 0x135C */ UnkChild_802811C0* unk_0x135C;
} UnkStruct_802811C0;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_802BAA00(void* obj);

void fn_802811C0(UnkStruct_802811C0* self) {
    UnkChild_802811C0* child;
    void* obj;
    s32 id;

    child = self->unk_0x132C;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x132C = NULL;
    }
    child = self->unk_0x135C;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x135C = NULL;
    }
    id = self->unk_0xB28;
    if (id >= 0) {
        obj = fn_801F666C(fn_801F856C(), id);
        if (obj != NULL) {
            fn_802BAA00(obj);
        }
        self->unk_0xB28 = -1;
    }
}

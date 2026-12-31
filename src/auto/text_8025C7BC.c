// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_8025C7BC {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_8025C7BC;

typedef struct UnkObject_8025C7BC {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkObject_8025C7BC;

typedef struct UnkStruct_8025C7BC {
    /* 0x0000 */ u8 unk_0x0[0x40C];
    /* 0x040C */ s32 unk_0x40C;
    /* 0x0410 */ u8 unk_0x410[0xEB0];
    /* 0x12C0 */ s32 unk_0x12C0;
    /* 0x12C4 */ u8 unk_0x12C4[0x8];
    /* 0x12CC */ UnkChild_8025C7BC* unk_0x12CC;
    /* 0x12D0 */ u8 unk_0x12D0[0x14];
    /* 0x12E4 */ UnkChild_8025C7BC* unk_0x12E4;
} UnkStruct_8025C7BC;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);

static inline void UnkChild_clearFlag40(UnkChild_8025C7BC* child) {
    child->unk_0xF4 &= ~0x40;
}

static inline void UnkChild_release(UnkChild_8025C7BC* child) {
    child->unk_0xF4 |= 1;
    child->unk_0x24 = 1;
}

void fn_8025C7BC(UnkStruct_8025C7BC* self) {
    UnkObject_8025C7BC* obj;
    s32 id;

    if (self->unk_0x12CC != NULL) {
        UnkChild_clearFlag40(self->unk_0x12CC);
        UnkChild_release(self->unk_0x12CC);
        self->unk_0x12CC = NULL;
    }
    if (self->unk_0x12E4 != NULL) {
        UnkChild_clearFlag40(self->unk_0x12E4);
        UnkChild_release(self->unk_0x12E4);
        self->unk_0x12E4 = NULL;
    }
    id = self->unk_0x12C0;
    if (id >= 0) {
        obj = fn_801F666C(fn_801F856C(), id);
        if (obj != NULL) {
            obj->unk_0x11C = 0;
        }
        self->unk_0x12C0 = -1;
    }
    self->unk_0x40C = 0;
}

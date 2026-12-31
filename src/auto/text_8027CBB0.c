// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_8027CBB0 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_8027CBB0;

typedef struct UnkObject_8027CBB0 {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkObject_8027CBB0;

typedef struct UnkStruct_8027CBB0 {
    /* 0x0000 */ u8 unk_0x0[0x10];
    /* 0x0010 */ f32 unk_0x10;
    /* 0x0014 */ u8 unk_0x14[0x422];
    /* 0x0436 */ u8 unk_0x436;
    /* 0x0437 */ u8 unk_0x437[0x29];
    /* 0x0460 */ u8 unk_0x460;
    /* 0x0461 */ u8 unk_0x461[0xE13];
    /* 0x1274 */ UnkChild_8027CBB0* unk_0x1274;
    /* 0x1278 */ u8 unk_0x1278[0x14];
    /* 0x128C */ UnkChild_8027CBB0* unk_0x128C;
    /* 0x1290 */ u8 unk_0x1290[0x30];
    /* 0x12C0 */ s32 unk_0x12C0;
} UnkStruct_8027CBB0;

extern const f32 lbl_8054028C; /* 0.0f */

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);

static inline void UnkChild_clearFlag40(UnkChild_8027CBB0* child) {
    child->unk_0xF4 &= ~0x40;
}

static inline void UnkChild_release(UnkChild_8027CBB0* child) {
    child->unk_0xF4 |= 1;
    child->unk_0x24 = 1;
}

void fn_8027CBB0(UnkStruct_8027CBB0* self) {
    UnkObject_8027CBB0* obj;
    s32 id;

    self->unk_0x10 = lbl_8054028C;
    self->unk_0x460 = 0;
    self->unk_0x436 = 0;
    if (self->unk_0x1274 != NULL) {
        UnkChild_clearFlag40(self->unk_0x1274);
        UnkChild_release(self->unk_0x1274);
        self->unk_0x1274 = NULL;
    }
    if (self->unk_0x128C != NULL) {
        UnkChild_clearFlag40(self->unk_0x128C);
        UnkChild_release(self->unk_0x128C);
        self->unk_0x128C = NULL;
    }
    id = self->unk_0x12C0;
    if (id >= 0) {
        obj = fn_801F666C(fn_801F856C(), id);
        if (obj != NULL) {
            obj->unk_0x11C = 0;
        }
        self->unk_0x12C0 = -1;
    }
}

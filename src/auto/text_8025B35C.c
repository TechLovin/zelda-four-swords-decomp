/* Functions from 0x8025B35C to 0x8025B3F0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_8025B368 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_8025B368;

typedef struct UnkStruct_8025B368 {
    /* 0x0000 */ u8 unk_0x0[0x40C];
    /* 0x040C */ s32 unk_0x40C;
    /* 0x0410 */ u8 unk_0x410[0x789];
    /* 0x0B99 */ u8 unk_0xB99;
    /* 0x0B9A */ u8 unk_0xB9A;
    /* 0x0B9B */ u8 unk_0xB9B;
    /* 0x0B9C */ u8 unk_0xB9C[0x6D8];
    /* 0x1274 */ UnkChild_8025B368* unk_0x1274;
    /* 0x1278 */ u8 unk_0x1278[0x14];
    /* 0x128C */ UnkChild_8025B368* unk_0x128C;
} UnkStruct_8025B368;

static inline void UnkChild_clearFlag40(UnkChild_8025B368* child) {
    child->unk_0xF4 &= ~0x40;
}

static inline void UnkChild_release(UnkChild_8025B368* child) {
    child->unk_0xF4 |= 1;
    child->unk_0x24 = 1;
}

void fn_8025B35C(u8* arg0) {
    arg0[0x458] = 0;
}

void fn_8025B368(UnkStruct_8025B368* self) {
    self->unk_0xB99 = 0;
    self->unk_0xB9A = 0;
    self->unk_0xB9B = 0;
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
    self->unk_0x40C = 0;
}


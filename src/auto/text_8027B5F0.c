// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8027B5F0 {
    /* 0x0000 */ u8 unk_0x0000[0x11AC];
    /* 0x11AC */ s32 unk_0x11AC;
    /* 0x11B0 */ u8 unk_0x11B0[0x10];
    /* 0x11C0 */ s16 unk_0x11C0;
    /* 0x11C2 */ u8 unk_0x11C2[0xFA];
    /* 0x12BC */ JPABaseEmitter* unk_0x12BC;
} UnkStruct_8027B5F0;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);

void fn_8027B5F0(UnkStruct_8027B5F0* self) {
    self->unk_0x11C0 = 0;
    self->unk_0x11AC = 0;
    if (self->unk_0x12BC != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x12BC);
        self->unk_0x12BC = NULL;
    }
}

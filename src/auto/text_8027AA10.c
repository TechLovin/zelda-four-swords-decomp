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

typedef struct UnkStruct_8027AA10 {
    /* 0x0000 */ u8 pad_0x0000[0x11C0];
    /* 0x11C0 */ s16 unk_0x11C0;
    /* 0x11C2 */ u8 pad_0x11C2[0x12B8 - 0x11C2];
    /* 0x12B8 */ JPABaseEmitter* unk_0x12B8;
    /* 0x12BC */ JPABaseEmitter* unk_0x12BC;
    /* 0x12C0 */ u8 pad_0x12C0[0x1374 - 0x12C0];
    /* 0x1374 */ JPABaseEmitter* unk_0x1374;
    /* 0x1378 */ JPABaseEmitter* unk_0x1378;
} UnkStruct_8027AA10;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);

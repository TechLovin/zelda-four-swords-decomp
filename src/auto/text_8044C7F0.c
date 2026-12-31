// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkStruct_8013C824 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8013C824;

typedef struct UnkStruct_8044C7F0 {
    /* 0x00 */ u8 unk_0x00[0x6C];
    /* 0x6C */ JPABaseEmitter* unk_0x6C[7];
    /* 0x88 */ JPABaseEmitter* unk_0x88[7];
    /* 0xA4 */ JPABaseEmitter* unk_0xA4[3];
    /* 0xB0 */ JPABaseEmitter* unk_0xB0[4];
    /* 0xC0 */ JPABaseEmitter* unk_0xC0[3];
} UnkStruct_8044C7F0;

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter

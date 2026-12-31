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

typedef struct UnkStruct_8016A2B4 {
    /* 0x000 */ u8 unk_0x000[0x124];
    /* 0x124 */ JPABaseEmitter* unk_0x124;
    /* 0x128 */ JPABaseEmitter* unk_0x128;
    /* 0x12C */ JPABaseEmitter* unk_0x12C;
} UnkStruct_8016A2B4;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);

void fn_8016A2B4(UnkStruct_8016A2B4* self) {
    if (self->unk_0x124 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x124);
    }
    if (self->unk_0x128 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x128);
    }
    if (self->unk_0x12C != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x12C);
    }
}

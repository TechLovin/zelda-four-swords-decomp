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

typedef struct UnkStruct_80362634 {
    /* 0x000 */ u8 unk_0x000[0x300];
    /* 0x300 */ JPABaseEmitter* unk_0x300;
} UnkStruct_80362634;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);

void fn_80362634(UnkStruct_80362634* self) {
    if (self->unk_0x300 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x300);
        self->unk_0x300 = NULL;
    }
}

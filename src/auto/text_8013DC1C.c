// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEmitterManager UnkEmitterManager;

typedef struct UnkParticleControl {
    /* 0x00 */ u8 unk_0x00[0x0C];
    /* 0x0C */ UnkEmitterManager* unk_0x0C;
} UnkParticleControl;

void fn_800EBEF8(UnkEmitterManager* self, u8 group);

void fn_8013DC1C(UnkParticleControl* self) {
    fn_800EBEF8(self->unk_0x0C, 10);
}

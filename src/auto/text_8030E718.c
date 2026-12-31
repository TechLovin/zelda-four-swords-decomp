// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkClass_8030E718 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0xE0];
    /* 0x0E4 */ Mtx unk_0xE4;
    /* 0x114 */ Mtx unk_0x114;
    /* 0x144 */ u8 unk_0x144[0xAC];
    /* 0x1F0 */ Vec3 unk_0x1F0[128];
} UnkClass_8030E718;

extern u8 lbl_804AA9E4[]; /* vtable */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkClass_8030E718* fn_8030E718(UnkClass_8030E718* self) {
    self->vtable = lbl_804AA9E4;
    fn_80046898(self->unk_0xE4);
    fn_80046898(self->unk_0x114);
    fn_80066FFC(self->unk_0x1F0, fn_8003B2CC, NULL, sizeof(Vec3), 128);
    return self;
}

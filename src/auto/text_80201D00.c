// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_80201D00 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x284]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x288 */ Vec3 unk_0x288[6];
    /* 0x2D0 */ Vec3 unk_0x2D0[20];
} UnkActor_80201D00;

extern u8 lbl_804A1FA0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80201D00* fn_80201D00(UnkActor_80201D00* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A1FA0;
    fn_80066FFC(self->unk_0x288, fn_8003B2CC, NULL, sizeof(Vec3), 6);
    fn_80066FFC(self->unk_0x2D0, fn_8003B2CC, NULL, sizeof(Vec3), 20);
    return self;
}

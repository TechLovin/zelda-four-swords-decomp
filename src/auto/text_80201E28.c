// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_80201E28 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2F4]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x2F8 */ Vec3 unk_0x2F8[4];
} UnkActor_80201E28;

extern u8 lbl_804A1E50[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80201E28* fn_80201E28(UnkActor_80201E28* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A1E50;
    fn_80066FFC(self->unk_0x2F8, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}

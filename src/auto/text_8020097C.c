// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_8020097C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x278]; /* base class, built by fn_801F5AE0 */
    /* 0x27C */ Vec3 unk_0x27C[3];
    /* 0x2A0 */ Vec3 unk_0x2A0[3];
    /* 0x2C4 */ Vec3 unk_0x2C4[3];
} UnkActor_8020097C;

extern u8 lbl_804ADF28[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_8020097C* fn_8020097C(UnkActor_8020097C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804ADF28;
    fn_80066FFC(self->unk_0x27C, fn_8003B2CC, NULL, sizeof(Vec3), 3);
    fn_80066FFC(self->unk_0x2A0, fn_8003B2CC, NULL, sizeof(Vec3), 3);
    fn_80066FFC(self->unk_0x2C4, fn_8003B2CC, NULL, sizeof(Vec3), 3);
    return self;
}

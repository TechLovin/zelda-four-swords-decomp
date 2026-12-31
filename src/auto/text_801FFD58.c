// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_801FFD58 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x260]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x264 */ Vec3 unk_0x264[4];
    /* 0x294 */ Vec3 unk_0x294[4];
    /* 0x2C4 */ Vec3 unk_0x2C4[4];
    /* 0x2F4 */ Vec3 unk_0x2F4[4];
} UnkActor_801FFD58;

extern void* lbl_804AE4B0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_801FFD58* fn_801FFD58(UnkActor_801FFD58* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AE4B0;
    fn_80066FFC(self->unk_0x264, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    fn_80066FFC(self->unk_0x294, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    fn_80066FFC(self->unk_0x2C4, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    fn_80066FFC(self->unk_0x2F4, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}

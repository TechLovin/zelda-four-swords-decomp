// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* Same class as UnkStruct_8019C500 in text_8019C500.c, which has its destructor. */
typedef struct UnkStruct_8019C500 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2A0]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x2A4 */ Vec3f unk_0x2A4[4];
    /* 0x2D4 */ Vec3f unk_0x2D4[4];
    /* 0x304 */ void* unk_0x304[13];
} UnkStruct_8019C500;

extern u8 lbl_804A2944[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkStruct_8019C500* fn_80201A14(UnkStruct_8019C500* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A2944;
    fn_80066FFC(self->unk_0x2A4, fn_8003B2CC, NULL, sizeof(Vec3f), 4);
    fn_80066FFC(self->unk_0x2D4, fn_8003B2CC, NULL, sizeof(Vec3f), 4);
    return self;
}

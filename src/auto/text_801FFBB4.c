// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x260];
    /* 0x264 */ Vec3 unk_0x264[4];
} UnkActor;

extern u8 lbl_804A39DC[]; /* vtable */

void* fn_801F5AE0(void* self);
void fn_8003B2CC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor* fn_801FFBB4(UnkActor* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A39DC;
    fn_80066FFC(self->unk_0x264, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}

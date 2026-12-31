// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_80203924 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2B4]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x2B8 */ Vec3f unk_0x2B8[4];
    /* 0x2E8 */ u8 unk_0x2E8[0xC];
    /* 0x2F4 */ s32 unk_0x2F4[3];
} UnkStruct_80203924;

extern u8 lbl_804A0440[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void);
void fn_8009711C(s32* arg0); /* sets it to -1 */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkStruct_80203924* fn_80203924(UnkStruct_80203924* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A0440;
    fn_80066FFC(self->unk_0x2B8, fn_8003B2CC, NULL, sizeof(Vec3f), 4);
    fn_80066FFC(self->unk_0x2F4, fn_8009711C, NULL, sizeof(s32), 3);
    return self;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* built by fn_8031709C */
typedef struct UnkStruct_8031709C {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8;
    /* 0x09 */ u8 unk_0x9;
    /* 0x0A */ u8 unk_0xA[0x12];
} UnkStruct_8031709C; /* size = 0x1C */

typedef struct UnkClass_8037CE00 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x270]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x274 */ UnkStruct_8031709C* unk_0x274;
} UnkClass_8037CE00;

extern void* lbl_804AEED0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_80084370(u32 size);   /* operator new */
void fn_8031709C(UnkStruct_8031709C* self);

static inline UnkStruct_8031709C* UnkStruct_8031709C_new(void) {
    UnkStruct_8031709C* obj = fn_80084370(sizeof(UnkStruct_8031709C));

    if (obj != NULL) {
        fn_8031709C(obj);
    }
    return obj;
}

UnkClass_8037CE00* fn_8037CE00(UnkClass_8037CE00* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AEED0;
    self->unk_0x274 = UnkStruct_8031709C_new();
    return self;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8031709C {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8;
    /* 0x09 */ u8 unk_0x9;
    /* 0x0A */ u8 unk_0xA[0x12];
} UnkStruct_8031709C; /* size 0x1C */

typedef struct UnkClass_80317C38 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x248]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x24C */ UnkStruct_8031709C* unk_0x24C;
} UnkClass_80317C38;

extern void* lbl_804AADD8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base class constructor */
void* fn_80084370(u32 size);   /* operator new */
void fn_8031709C(UnkStruct_8031709C* self);

UnkClass_80317C38* fn_80317C38(UnkClass_80317C38* self) {
    UnkStruct_8031709C* obj;

    fn_801F5AE0(self);
    self->vtable = lbl_804AADD8;
    obj = fn_80084370(sizeof(UnkStruct_8031709C));
    if (obj != NULL) {
        fn_8031709C(obj);
    }
    self->unk_0x24C = obj;
    return self;
}

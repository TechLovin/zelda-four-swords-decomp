// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct UnkObject_804BD36C {
    u32 unk_0x0;
    u32 unk_0x4;
    u32 unk_0x8;
    u32 unk_0xC;
    u32 unk_0x10;
    u32 unk_0x14;
    u32 unk_0x18;
    u32 unk_0x1C;
    u32 unk_0x20;
} UnkObject_804BD36C;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern UnkObject_804BD36C* fn_80128460(UnkObject_804BD36C* self, s16 shouldDelete);

// Both come first in the .bss of text_8012849C.c, which was in the same original file.
extern DestructorChain lbl_804BD360;
extern UnkObject_804BD36C lbl_804BD36C;
extern s8 lbl_8053AAA8;

UnkObject_804BD36C* fn_801283E8(void) {
    if (!lbl_8053AAA8) {
        lbl_804BD36C.unk_0x0 = 0;
        lbl_804BD36C.unk_0x4 = 0;
        lbl_804BD36C.unk_0x8 = 0;
        lbl_804BD36C.unk_0xC = 0;
        lbl_804BD36C.unk_0x10 = 0;
        lbl_804BD36C.unk_0x14 = 0;
        lbl_804BD36C.unk_0x18 = 0;
        lbl_804BD36C.unk_0x1C = 0;
        lbl_804BD36C.unk_0x20 = 0;
        __register_global_object(&lbl_804BD36C, fn_80128460, &lbl_804BD360);
        lbl_8053AAA8 = 1;
    }
    return &lbl_804BD36C;
}

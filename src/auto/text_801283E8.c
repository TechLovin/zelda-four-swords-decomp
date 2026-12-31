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

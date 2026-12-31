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

typedef struct UnkObject_804BE514 {
    u32 unk_0x0;
    u32 unk_0x4;
    u32 unk_0x8;
} UnkObject_804BE514;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void* fn_80131F6C(void* self, s16 flag);

extern DestructorChain lbl_804BE508;
extern UnkObject_804BE514 lbl_804BE514;
extern s8 lbl_8053AAE0;

UnkObject_804BE514* fn_80131F0C(void) {
    if (!lbl_8053AAE0) {
        lbl_804BE514.unk_0x0 = 0;
        lbl_804BE514.unk_0x4 = 0;
        lbl_804BE514.unk_0x8 = 0;
        __register_global_object(&lbl_804BE514, fn_80131F6C, &lbl_804BE508);
        lbl_8053AAE0 = 1;
    }
    return &lbl_804BE514;
}

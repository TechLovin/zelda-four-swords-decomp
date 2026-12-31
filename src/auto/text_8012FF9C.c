// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct UnkSingleton {
    s32 unk_0x0;
    s32 unk_0x4;
} UnkSingleton;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern UnkSingleton* fn_8012FFF4(UnkSingleton* self, s16 shouldDelete);
extern DestructorChain lbl_804BE200;
extern s8 lbl_8053AAC0;
extern UnkSingleton lbl_8053AAC4;

#pragma exceptions on
UnkSingleton* fn_8012FF9C(void) {
    if (!lbl_8053AAC0) {
        lbl_8053AAC4.unk_0x4 = 0;
        __register_global_object(&lbl_8053AAC4, fn_8012FFF4, &lbl_804BE200);
        lbl_8053AAC0 = 1;
    }
    return &lbl_8053AAC4;
}

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct JAISoundHandle {
    void* sound;
} JAISoundHandle; // size 0x4

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern JAISoundHandle* fn_800A6590(JAISoundHandle* self, s16 shouldDelete);

extern DestructorChain lbl_804BA4B0;
extern JAISoundHandle lbl_8053A9B8;

void fn_800A6898(void) {
    lbl_8053A9B8.sound = 0;
    __register_global_object(&lbl_8053A9B8, fn_800A6590, &lbl_804BA4B0);
}
__declspec(section ".ctors") extern void (*const fn_800A6898_reference)(void) = fn_800A6898;

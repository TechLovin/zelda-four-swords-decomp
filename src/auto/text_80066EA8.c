// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct DestructorChain {
    struct DestructorChain* next;
    void (*destructor)(void* object, s32 flag);
    void* object;
} DestructorChain;

extern DestructorChain* __global_destructor_chain;

void __destroy_global_chain(void) {
    DestructorChain* chain;

    while ((chain = __global_destructor_chain) != NULL) {
        __global_destructor_chain = chain->next;
        chain->destructor(chain->object, -1);
    }
}

__declspec(section ".dtors") static void (*const __destroy_global_chain_reference)(void) = __destroy_global_chain;

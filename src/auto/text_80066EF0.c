/* Functions from 0x80066EF0 to 0x80066F08, found by decomp-toolkit. */
#include "common.h"

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

extern DestructorChain* __global_destructor_chain;

void* __register_global_object(void* object, void* destructor, void* registration) {
    ((DestructorChain*)registration)->next = __global_destructor_chain;
    ((DestructorChain*)registration)->destructor = destructor;
    ((DestructorChain*)registration)->object = object;
    __global_destructor_chain = (DestructorChain*)registration;
    return object;
}

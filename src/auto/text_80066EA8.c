// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct DestructorChain {
    struct DestructorChain* next;
    void (*destructor)(void* object, s32 flag);
    void* object;
} DestructorChain;

extern DestructorChain* __global_destructor_chain;

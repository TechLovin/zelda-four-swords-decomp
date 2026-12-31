// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef void (*ArrayElementDtor)(void* element, s16 shouldDelete);

/* CodeWarrior runtime: destroys the elements built so far if __construct_array is interrupted */
typedef struct PartialArrayDestructor {
    /* 0x00 */ u8* array;
    /* 0x04 */ u32 size;
    /* 0x08 */ u32 count;
    /* 0x0C */ ArrayElementDtor dtor;
    /* 0x10 */ u32 i;
} PartialArrayDestructor;

void dtor_80084580(void* ptr); /* operator delete */

PartialArrayDestructor* dtor_800670F8(PartialArrayDestructor* self, s16 shouldDelete) {
    u8* element;

    if (self != NULL) {
        if (self->i < self->count && self->dtor != NULL) {
            for (element = self->array + self->size * self->i; self->i > 0; self->i--) {
                element -= self->size;
                self->dtor(element, -1);
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

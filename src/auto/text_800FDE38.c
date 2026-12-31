/* Functions from 0x800FDE38 to 0x800FDEA0, found by decomp-toolkit. */
#include "common.h"

/* An index that steps through [0, count) and wraps at both ends. */
typedef struct RingIndex {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 reversed;
    /* 0x2 */ u8 count;
    /* 0x3 */ u8 index;
} RingIndex;

void fn_800FDE38(RingIndex* self) {
    self->reversed ^= 1;
    if (self->reversed == 0) {
        self->index++;
    } else {
        self->index--;
    }
    if (self->index == 0xFF) {
        self->index = self->count - 1;
    } else if (self->index == self->count) {
        self->index = 0;
    }
}

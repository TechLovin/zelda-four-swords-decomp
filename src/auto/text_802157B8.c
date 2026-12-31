/* Functions from 0x802157B8 to 0x80215870, found by decomp-toolkit. */
#include "common.h"
typedef struct JAISound JAISound;
typedef struct JAISoundHandle {
    /* 0x00 */ JAISound* mSound;
} JAISoundHandle;


void fn_802157B8(u32* flags, u8 type) {
    *flags |= 0x48;
    if (type >= 5) {
        *flags |= 0x10;
        if (type >= 6) {
            *flags |= 0x20;
        }
    }

    switch (type) {
    case 1:
        *flags |= 0x1100;
        break;
    case 3:
        *flags |= 0x404;
        break;
    case 5:
        *flags |= 0xB00;
        break;
    case 6:
        *flags |= 0x404;
        break;
    case 7:
        *flags |= 7;
        break;
    case 0:
    case 2:
    case 4:
        break;
    }
}

JAISoundHandle* fn_80215864(JAISoundHandle* self) {
    self->mSound = 0;
    return self;
}

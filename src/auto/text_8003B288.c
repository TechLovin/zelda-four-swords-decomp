/* Functions from 0x8003B288 to 0x8003B32C, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio code: JAISoundHandle's constructor and destructor. */
typedef struct JAISound JAISound;

typedef struct JAISoundHandle {
    /* 0x00 */ JAISound* mSound;
} JAISoundHandle; // size 0x4

void fn_80025474(JAISoundHandle* self);
void dtor_80084580(void* ptr);

void fn_8003B2CC(void) {

}

JAISoundHandle* fn_8003B320(JAISoundHandle* self) {
    self->mSound = 0;
    return self;
}


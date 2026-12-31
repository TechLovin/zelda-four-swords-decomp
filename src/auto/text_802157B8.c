/* Functions from 0x802157B8 to 0x80215870, found by decomp-toolkit. */
#include "common.h"
typedef struct JAISound JAISound;
typedef struct JAISoundHandle {
    /* 0x00 */ JAISound* mSound;
} JAISoundHandle;


JAISoundHandle* fn_80215864(JAISoundHandle* self) {
    self->mSound = 0;
    return self;
}

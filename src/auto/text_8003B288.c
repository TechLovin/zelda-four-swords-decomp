/* Functions from 0x8003B288 to 0x8003B32C, found by decomp-toolkit. */
#include "common.h"
typedef struct PointerTable {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ void** mEntries;
    /* 0x8 */ u32 mCount;
} PointerTable;


/* JSystem's JAudio code: JAISoundHandle's constructor and destructor. */
typedef struct JAISound JAISound;

typedef struct JAISoundHandle {
    /* 0x00 */ JAISound* mSound;
} JAISoundHandle; // size 0x4

void fn_80025474(JAISoundHandle* self);
void dtor_80084580(void* ptr);

void fn_80086F58(void);
void fn_8003B288(void) {
    fn_80086F58();
}

void* fn_8003B2A8(PointerTable* table, u32 index) {
    if (index >= table->mCount) {
        return NULL;
    }
    return table->mEntries[index];
}

void fn_8003B2CC(void) {

}

JAISoundHandle* fn_8003B2D0(JAISoundHandle* self, s16 shouldDelete) {
    if (self != 0) {
        fn_80025474(self);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JAISoundHandle* fn_8003B320(JAISoundHandle* self) {
    self->mSound = 0;
    return self;
}


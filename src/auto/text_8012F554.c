// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkList_80128398 {
    /* 0x00 */ s32 mCount;
    /* 0x04 */ s32 mEntries[64]; /* -1 when unused */
} UnkList_80128398;

typedef struct DestructorChain {
    /* 0x0 */ struct DestructorChain* next;
    /* 0x4 */ void* destructor;
    /* 0x8 */ void* object;
} DestructorChain;

extern s8 lbl_8053AAB8;
extern DestructorChain lbl_804BDDF0;
extern UnkList_80128398 lbl_804BDDFC;

extern void* __register_global_object(void* object, void* destructor, void* registration);
void* fn_8012F64C(void* self, s16 shouldDelete);

/* fn_8012F494, inlined */
static inline void UnkList_80128398_clear(UnkList_80128398* self) {
    int i;

    self->mCount = 0;
    for (i = 0; i < 64; i++) {
        self->mEntries[i] = -1;
    }
}

static inline void UnkList_80128398_ct(UnkList_80128398* self) {
    self->mCount = 0;
    UnkList_80128398_clear(self);
}

UnkList_80128398* fn_8012F554(void) {
    if (!lbl_8053AAB8) {
        UnkList_80128398_ct(&lbl_804BDDFC);
        __register_global_object(&lbl_804BDDFC, fn_8012F64C, &lbl_804BDDF0);
        lbl_8053AAB8 = 1;
    }
    return &lbl_804BDDFC;
}

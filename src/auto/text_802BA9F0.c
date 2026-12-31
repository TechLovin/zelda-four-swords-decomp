/* Functions from 0x802BA9F0 to 0x802BAA0C, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkStruct_8029BD78;


s32 fn_802BA9F0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x260);
}

s32 fn_802BA9F8(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x264);
}

void fn_802BAA00(UnkStruct_8029BD78* self) {
    self->unk_0x11C = 0;
}


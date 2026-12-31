/* Functions from 0x80081400 to 0x800834A4, found by decomp-toolkit. */
#include "common.h"

typedef struct HeapState {
    /* 0x0 */ u32 mUsedSize;
    /* 0x4 */ u32 mCheckCode;
} HeapState;

typedef struct StreamBuffer StreamBuffer;

typedef struct StreamBufferVtbl {
    /* 0x0 */ void* rtti;
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ void* (*dtor)(StreamBuffer* self, s16 flag);
    /* 0xC */ void (*init)(StreamBuffer* self);
} StreamBufferVtbl;

struct StreamBuffer {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ StreamBufferVtbl* vtbl;
    /* 0x10 */ u8 unk_0x10;
    /* 0x11 */ u8 unk_0x11;
    /* 0x14 */ void* unk_0x14;
    /* 0x18 */ u8* mStart;
    /* 0x1C */ u8* mEnd;
    /* 0x20 */ u8* mCurrent;
};

extern StreamBufferVtbl lbl_80498E38;
extern StreamBufferVtbl lbl_80498E48;

void dtor_80084580(void* ptr); /* operator delete */

void fn_80081F48(void) {

}

u8 fn_80082F3C(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x6D);
}


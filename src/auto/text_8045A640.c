// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Second base: clears the global instance pointer when it is destroyed. */
typedef struct GlobalInstanceBase {
    /* 0x0 */ void* vtable;
} GlobalInstanceBase;

typedef struct UnkObj_8045A640 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GlobalInstanceBase instance;
    /* 0x8 */ void* vtable2;
} UnkObj_8045A640;

extern u8 lbl_804B2098[];
extern u8 lbl_80495470[];
extern GlobalInstanceBase* lbl_8053A28C;

void* fn_80026FD8(void* self, s16 flag);
void* fn_80026248(void* self, s16 flag);
void dtor_80084580(void* ptr);

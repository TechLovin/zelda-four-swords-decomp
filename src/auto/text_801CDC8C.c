// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Type names follow JSystem and text_8003EE14.c */
typedef struct JAUSoundObject JAUSoundObject;

typedef struct JAISoundID {
    /* 0x00 */ u32 mId;
} JAISoundID; // size 0x4

extern JAUSoundObject* fn_801F1184(void* self);
extern void fn_8003F37C(JAUSoundObject* self, JAISoundID id, u32 fadeCount);

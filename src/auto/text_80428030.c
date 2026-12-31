// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Owns the three threads of the THP movie player (classes in text_804283D4.c). */
typedef struct MovieThreads {
    /* 0x0 */ void* vtable;
    /* 0x4 */ void* mOpenThread;
    /* 0x8 */ void* mVideoDecode;
    /* 0xC */ void* mAudioDecode;
} MovieThreads; // size 0x10

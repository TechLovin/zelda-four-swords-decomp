// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" {
extern u8 lbl_804B15D0[0xC]; /* MovieThreads vtable */

void* fn_8042A7FC(void* self); /* THPAudioDecode constructor */
void* fn_8042ADC0(void* self); /* THPVideoDecode constructor */
void* fn_8042B12C(void* self); /* MovieOpenThread constructor */
}

/* The threads of the THP movie player; their members are in text_804283D4.c. */
class MovieOpenThread {
public:
    MovieOpenThread() { fn_8042B12C(this); }

    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 unk_0x4[0x13F4];
}; // size 0x13F8

class THPVideoDecode {
public:
    THPVideoDecode() { fn_8042ADC0(this); }

    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 unk_0x4[0x6437C];
}; // size 0x64380

class THPAudioDecode {
public:
    THPAudioDecode() { fn_8042A7FC(this); }

    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 unk_0x4[0x64374];
}; // size 0x64378

/* Owns the three threads */
class MovieThreads {
public:
    /* 0x0 */ void* vtable;
    /* 0x4 */ MovieOpenThread* mOpenThread;
    /* 0x8 */ THPVideoDecode* mVideoDecode;
    /* 0xC */ THPAudioDecode* mAudioDecode;
}; // size 0x10

/* Constructor */
extern "C" MovieThreads* fn_80428030(MovieThreads* self) {
    self->vtable = lbl_804B15D0;
    self->mOpenThread = new MovieOpenThread();
    self->mVideoDecode = new THPVideoDecode();
    self->mAudioDecode = new THPAudioDecode();
    return self;
}
#pragma cplusplus reset

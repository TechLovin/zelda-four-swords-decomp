// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* The threads of the THP movie player (see text_80428030.c) */
class MovieThread {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~MovieThread();
};

/* Owns the three threads */
class MovieThreads {
public:
    /* 0x0 */ void* vtable;
    /* 0x4 */ MovieThread* mOpenThread;
    /* 0x8 */ MovieThread* mVideoDecode;
    /* 0xC */ MovieThread* mAudioDecode;
}; // size 0x10

extern "C" {
extern u8 lbl_804B15D0[0xC]; /* MovieThreads vtable */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" MovieThreads* fn_80427F60(MovieThreads* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B15D0;
        delete self->mOpenThread;
        self->mOpenThread = 0;
        delete self->mVideoDecode;
        self->mVideoDecode = 0;
        delete self->mAudioDecode;
        self->mAudioDecode = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
    /* 0x1C */ virtual u32 readResource(void* buffer, u32 bufferSize, const char* path);
    /* 0x20 */ virtual u32 readResource(void* buffer, u32 bufferSize, u32 type, const char* name);
    /* 0x24 */ virtual void removeResourceAll();
    /* 0x28 */ virtual bool removeResource(void* resource);
    /* 0x2C */ virtual bool detachResource(void* resource);
    /* 0x30 */ virtual u32 getResSize(const void* resource) const;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ JKRArchive* unk_0x10;
};

extern "C" UnkStruct_80529DEC lbl_80529DEC;
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u32 fn_80403284(const char* name) {
    return lbl_80529DEC.unk_0x10->getResSize(lbl_80529DEC.unk_0x10->getResource('????', name));
}
#pragma cplusplus reset

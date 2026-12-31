// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct TLinkListNode {
    /* 0x0 */ struct TLinkListNode* mNext;
    /* 0x4 */ struct TLinkListNode* mPrev;
} TLinkListNode;
typedef struct TResource {
    /* 0x00 */ TLinkListNode mNode;
    /* 0x08 */ const void* mHeader;
    /* 0x0C */ const void* mInfo;
    /* 0x10 */ const void* mData;
    /* 0x14 */ const void* mStringAttribute;
    /* 0x18 */ const void* mMessageID;
} TResource;
typedef struct TCResource {
    /* 0x0 */ u32 mCount;
    /* 0x4 */ TLinkListNode mNode;
    /* 0xC */ void** vtable;
} TCResource;


void fn_8002C350(void* ptr);  /* operator delete */
void fn_804594E4(TCResource* self, TResource* resource) {
    fn_8002C350(resource);
}

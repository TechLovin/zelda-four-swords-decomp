// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef void (*ArrayElementFunc)(void* element, s16 flag);

/* CodeWarrior runtime: destroys the elements built so far if __construct_array is interrupted */
class PartialArrayDestructor {
public:
    PartialArrayDestructor(void* array, u32 size, u32 count, ArrayElementFunc dtor) {
        mArray = array;
        mSize = size;
        mCount = count;
        mDtor = dtor;
        i = count;
    }

    /* dtor_800670F8 */
    ~PartialArrayDestructor() {
        u8* element;

        if (i < mCount && mDtor != NULL) {
            for (element = (u8*)mArray + mSize * i; i > 0; i--) {
                element -= mSize;
                mDtor(element, -1);
            }
        }
    }

private:
    /* 0x00 */ void* mArray;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u32 mCount;
    /* 0x0C */ ArrayElementFunc mDtor;

public:
    /* 0x10 */ u32 i;
};

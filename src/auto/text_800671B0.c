// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

typedef void (*ConstructorDestructor)(void*, int);

/* Destroys the elements built so far if a constructor throws (CodeWarrior runtime). */
class PartialArrayDestructor {
private:
    void* mArray;                /* 0x00 */
    u32 mSize;                   /* 0x04 */
    u32 mCount;                  /* 0x08 */
    ConstructorDestructor mDtor; /* 0x0C */

public:
    u32 i; /* 0x10 */

    PartialArrayDestructor(void* array, u32 size, u32 count, ConstructorDestructor dtor) {
        mArray = array;
        mSize = size;
        mCount = count;
        mDtor = dtor;
        i = count;
    }

    ~PartialArrayDestructor() {
        char* element;

        if (i < mCount && mDtor) {
            for (element = (char*)mArray + mSize * i; i > 0; i--) {
                element -= mSize;
                mDtor(element, -1);
            }
        }
    }
};

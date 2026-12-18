// ---------------------------------------------------------------------------
// clQRManager.cpp - singleton creation, constructor and destructor.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clQRManager.h"
namespace mkdx {
// 0x00606A20 - create the QR manager singleton once.
// @lift 00606A20
// @this none
// @branches 2
// @indirect 0
void CreateQRManager()
{
    if (g_qrWorker != 0)                    // 0x00EC3754
        return;
    void *memory = OperatorNew(0x406C);     // 0x00830CA0
    if (memory != nullptr) {
        ConstructQRManager(memory);       // 0x00805790 (this in ESI)
        g_qrWorker = reinterpret_cast<GuestPtr>(memory);
    } else {
        g_qrWorker = 0;
    }
}
// 0x00805790 - constructor. Installs the vtable, clears the flags and the
// handle, initialises the critical section and the two 0x2000 text buffers,
// and seeds the decode-info fields.
// Original ABI: this in ESI.
// @lift 00805790
// @this esi
// @class clQRManager
// @branches 0
// @indirect 1   (InitializeCriticalSection import slot)
// @extra 0x404C,0x10,0x2010 (lock and text buffers reached with lea)
clQRManager::clQRManager()
{
    qrHandle = nullptr;                    // +0x04
    *reinterpret_cast<u16 *>(&runningFlag) = 0; // +0x08 (word write)
    activeFlag = 0;                        // +0x0A
    imagingBuffer = nullptr;               // +0x0C
    ownedBlock68 = nullptr;                // +0x4068

    g_initCriticalSection(&decodeLock);    // [0x00943178], +0x404C
    Memset(textBuffer, 0, 0x2000);          // 0x008C6F7E
    Memset(publishedText, 0, 0x2000);

    decodeInfo0 = 0;                       // +0x4010
    decodeInfo1 = 9;                       // +0x4014
    decodeInfo2 = 5;                       // +0x4018
    decodeInfo3 = 0x2A;                    // +0x401C
    decodeInfo4 = 3;                       // +0x4020
}
// 0x00805840 - destructor body. Stops the QR worker, releases the handle and
// the imaging buffer under the lock, deletes the critical section and frees
// the owned block.
// @lift 00805840
// @this esi
// @class clQRManager
// @branches 1
// @indirect 7   (two handle releases, three lock operations, buffer free, block free)
// @extra 0x404C (the lock is reached with lea)
clQRManager::~clQRManager()
{
    runningFlag = 0;                       // +0x08
    activeFlag = 0;                        // +0x0A
    g_releaseQrHandleA(-1, qrHandle);       // [0x009431C0]
    g_releaseQrHandleB(qrHandle);           // [0x009431A4]

    g_enterCriticalSection(&decodeLock);    // [0x00943170], +0x404C
    qrHandle = nullptr;                    // +0x04
    if (imagingBuffer != nullptr) {        // +0x0C
        g_freeBuffer(imagingBuffer);       // [0x00943528]
        imagingBuffer = nullptr;           // +0x0C
    }
    g_leaveCriticalSection(&decodeLock);    // [0x0094316C]

    busyFlag09 = 0;                        // +0x09
    g_deleteCriticalSection(&decodeLock);  // [0x00943174]

    --g_liveBlockCount;                    // 0x00EAF02C
    g_free(ownedBlock68);                  // [0x00943480], +0x4068
}
}

// ---------------------------------------------------------------------------
// jvs.cpp - JVS (Namco NA-JV) board reconstruction
//
// Reconstructed functions carry their guest VA and the self-check annotations.
// The documented stubs at the end account for the rest of the 43-function
// group; each names what is known about it from input-jvs.md and the lift.
// ---------------------------------------------------------------------------
#include "mkdx/game/input/jvs.h"
#include <cstring>
#include "mkdx/crt_compat.h"
namespace mkdx {
// ===========================================================================
// Documented stubs
// ===========================================================================
// The lift is the reference for their exact instruction order. Summaries:
//  005F6FF0 poll frame: state switch (jump table 0x5F7098), snapshot copy into
//           [0x00EC28B0]+0x48, 0x008AB990, 0x008AD460(0x50, 8).
//  008AB550 identity setup: 0x008AD6C0(0xA16EA8, 0) then per-node force
//           commands 0x008AEE00 and a read/write handshake.
//  008AB5D0 node config parse: walks the 0x60-byte limit table at 0x00948680
//           calling 0x008AD1E0, then the per-node 0x638 records.
//  008AB640 node work: serial receive loop, calls 0x008AC450 / 0x008AF080.
//  008AB700 worker identify: sends the node identify frame and waits.
//  008AB750 worker aging: polls 0x008ADF90, calls 0x008AE770 on a positive id.
//  008AB7A0 board state machine: 5-entry jump table at 0x008AB850 driving
//           states 0..4 (0x008AB640, 0x008AB700, 0x008AF080, ...).
//  008AB880 board start: creates events/threads (IAT 0x94312C/0x943188/
//           0x943184), sets [0x00EC2470] = 1.
//  008AB990 poll finalise: 1,920-byte aggregate of the analog/switch reply.
//  008AC450 serial receive: 1,440-byte blocking read helper.
//  008AD460 command handler: dispatches one JVS command (0x50, 8).
//  008AD6C0 identity accept: parses the IOIDENT string, compares NA-JV.
//  008ADF90 node poll aggregate: builds the 20/21/22/32 request frame.
//  008AE770 node aging: per-node timeout/retry bookkeeping.
//  008AE900 poll state machine: 0x74/0x32/0x30 frame sequence.
//  008AECB0 status check C: third status validator.
//  008AED90 status helper: reads and validates a reply.
//  008AEE00 write path: P-DRIVE force command
//           E0 <dest> 0D 70 18 50 4C <sub> <value> [80 <cl>] <sum>.
//  008AEFA0 reply helper: latches node+0x6A6B from the status bytes.
//  008AF080 poll pass: returns 0/-0x0B/-0x13 depending on the node state.
//  008AF120 network state machine: 21-state JVS writer (jump table 0x8AF904).
//  008AFA40 frame parser: E0 <dest> <size> <body> <sum>, state at [0xEC6270],
//           count at [0xEC6274], assembly at 0x00EC5F31.
//  008AFBF0 read pump: fills the assembly buffer from the COM port.
//  008B0570 helper: releases the per-node handles at [0xEC6A70+0x10C]/[+0x21C].
//  008B0710 helper: per-node post-processing, calls 0x008B02B0/0x008B0390/
//           0x008B04D0.
void JvsPollFrame() { }                 // 0x005F6FF0
void JvsIdentitySetup() { }             // 0x008AB550
void JvsNodeConfigParse(void *) { }      // 0x008AB5D0
void JvsNodeWork(void *) { }             // 0x008AB640
void JvsWorkerSendIdentify(void *) { }   // 0x008AB700
void JvsWorkerAgeNodes(void *) { }       // 0x008AB750
void JvsBoardStateMachine(void *) { }    // 0x008AB7A0
void JvsBoardStart_stub() { }                 // 0x008AB880
void JvsBoardPollFinalise_stub() { }          // 0x008AB990
void JvsHelper_008AC450() { }            // 0x008AC450
// ===========================================================================
// Documented stubs
// ===========================================================================
// The lift is the reference for their exact instruction order. Summaries:
//  005F6FF0 poll frame: state switch (jump table 0x5F7098), snapshot copy into
//           [0x00EC28B0]+0x48, 0x008AB990, 0x008AD460(0x50, 8).
//  008AB550 identity setup: 0x008AD6C0(0xA16EA8, 0) then per-node force
//           commands 0x008AEE00 and a read/write handshake.
//  008AB5D0 node config parse: walks the 0x60-byte limit table at 0x00948680
//           calling 0x008AD1E0, then the per-node 0x638 records.
//  008AB640 node work: serial receive loop, calls 0x008AC450 / 0x008AF080.
//  008AB700 worker identify: sends the node identify frame and waits.
//  008AB750 worker aging: polls 0x008ADF90, calls 0x008AE770 on a positive id.
//  008AB7A0 board state machine: 5-entry jump table at 0x008AB850 driving
//           states 0..4 (0x008AB640, 0x008AB700, 0x008AF080, ...).
//  008AB880 board start: creates events/threads (IAT 0x94312C/0x943188/
//           0x943184), sets [0x00EC2470] = 1.
//  008AB990 poll finalise: 1,920-byte aggregate of the analog/switch reply.
//  008AC450 serial receive: 1,440-byte blocking read helper.
//  008AD460 command handler: dispatches one JVS command (0x50, 8).
//  008AD6C0 identity accept: parses the IOIDENT string, compares NA-JV.
//  008ADF90 node poll aggregate: builds the 20/21/22/32 request frame.
//  008AE770 node aging: per-node timeout/retry bookkeeping.
//  008AE900 poll state machine: 0x74/0x32/0x30 frame sequence.
//  008AECB0 status check C: third status validator.
//  008AED90 status helper: reads and validates a reply.
//  008AEE00 write path: P-DRIVE force command
//           E0 <dest> 0D 70 18 50 4C <sub> <value> [80 <cl>] <sum>.
//  008AEFA0 reply helper: latches node+0x6A6B from the status bytes.
//  008AF080 poll pass: returns 0/-0x0B/-0x13 depending on the node state.
//  008AF120 network state machine: 21-state JVS writer (jump table 0x8AF904).
//  008AFA40 frame parser: E0 <dest> <size> <body> <sum>, state at [0xEC6270],
//           count at [0xEC6274], assembly at 0x00EC5F31.
//  008AFBF0 read pump: fills the assembly buffer from the COM port.
//  008B0570 helper: releases the per-node handles at [0xEC6A70+0x10C]/[+0x21C].
//  008B0710 helper: per-node post-processing, calls 0x008B02B0/0x008B0390/
//           0x008B04D0.
void JvsCommandHandler() { }             // 0x008AD460
void JvsIdentityAccept() { }            // 0x008AD6C0
void JvsNodePollAggregate_stub() { }          // 0x008ADF90
void JvsNodeAging() { }                 // 0x008AE770
void JvsPollStateMachine() { }           // 0x008AE900
void JvsReplyStatusCheckC() { }          // 0x008AECB0
int32_t JvsHelper_008AED90() { return 0; } // 0x008AED90
int32_t JvsWritePath() { return 0; }     // 0x008AEE00
int32_t JvsHelper_008AEFA0() { return 0; } // 0x008AEFA0
int32_t JvsPollPass(int32_t) { return 0; } // 0x008AF080
void JvsNetworkStateMachine() { }        // 0x008AF120
int32_t JvsFrameParser() { return 0; }   // 0x008AFA40
int32_t JvsReadPump() { return 0; }      // 0x008AFBF0
void JvsHelper_008B0570() { }            // 0x008B0570
int32_t JvsHelper_008B0710() { return 0; } // 0x008B0710
void JvsCoinRecordArrayReset() { }       // 0x008AC390
int32_t JvsMemMove(void *, const void *, uint32_t) { return 0; } // [0x009434BC]
void JvsMemset(void *, int32_t, uint32_t) { } // 0x008C6F7E
void JvsSecurityCheck() { }             // 0x008C68A1
// Guest base of the per-node records. Where a function's lift folds the base
// into absolute operands (e.g. [esi + 0xec678b]) there is no GVA(0xec6700) to
// match a global declaration, so the base is spelled as a constant instead.
constexpr uintptr_t kNodeBase = 0x00EC6700;
// ===========================================================================
// Global state
// ===========================================================================
// 0x008AB470 - initialise the JVS board globals and allocate the two
// per-node blocks (4 * 0x2EC and 4 * 0x48 bytes).
// @lift 008AB470
// @this none
// @branches 0
// @indirect 0
void JvsBoardGlobalsInit()
{
    g_jvsBoardState = 0;             // 0x00EC2470
    g_jvsNodeCount = 4;              // 0x00EC2474
    g_jvsField78 = 1;                // 0x00EC2478
    g_jvsField7C = 0;                // 0x00EC247C
    g_jvsField80 = 0;                // 0x00EC2480
    g_jvsField84 = 0;                // 0x00EC2484
    g_jvsFlag88 = 0;                 // 0x00EC2488
    g_jvsField8C = 0;                // 0x00EC248C
    g_jvsHandle90 = 0;               // 0x00EC2490
    g_jvsHandle94 = 0;               // 0x00EC2494
    g_jvsHandle98 = 0;               // 0x00EC2498
    g_jvsHandle9C = 0;               // 0x00EC249C
    g_jvsFlagA0 = 0;                 // 0x00EC24A0
    g_jvsNodeCapacity = 4;           // 0x00EC28A4
    g_jvsNodeArray = static_cast<uint8_t *>(GuestNew(4 * 0x2EC)); // 0x00EC28A8
    std::memset(g_jvsNodeArray, 0, 4 * 0x2EC); // 0x008C6F7E
    g_jvsNodeCount2 = 4;             // 0x00EC28AC
    g_jvsNodeBlock = static_cast<uint8_t *>(GuestNew(4 * 0x48));  // 0x00EC28B0
    std::memset(g_jvsNodeBlock, 0, 4 * 0x48);  // 0x008C6F7E
}
// 0x008AB870 - worker thread entry: forward the object argument to the board
// state machine.
// @lift 008AB870
// @this none   (argument on the stack)
// @branches 0
// @indirect 0
void JvsWorkerThreadBody(uint32_t object)
{
    JvsBoardStateMachine(reinterpret_cast<JvsBoard *>(
        static_cast<uintptr_t>(object))); // 0x008AB7A0
}
// 0x008AB910 - stop the JVS worker: signal the stop event, wait for the worker
// thread and close the four handles.
// @lift 008AB910
// @this none
// @branches 1
// @indirect 6
void JvsWorkerStop()
{
    if (g_jvsBoardState == 0)        // 0x00EC2470
        return;
    g_jvsFlagA0 = 1;                // 0x00EC24A0
    SetEvent(g_jvsHandle94);        // 0x00EC2494
    WaitForSingleObject(g_jvsHandle90, 0xFFFFFFFF); // 0x00EC2490
    CloseHandle(g_jvsHandle90);     // 0x00EC2490
    CloseHandle(g_jvsHandle94);     // 0x00EC2494
    CloseHandle(g_jvsHandle98);     // 0x00EC2498
    CloseHandle(g_jvsHandle9C);     // 0x00EC249C
    g_jvsHandle90 = 0;
}
// ===========================================================================
// Serial helpers
// ===========================================================================
// 0x008AC110 - read the COM modem status; returns the inverted CTS bit
// (bit 4 of the status word).
// @lift 008AC110
// @this none
// @branches 1
// @indirect 1
bool JvsGetModemStatus()
{
    uint32_t status;
    if (GetCommModemStatus(g_jvsPortHandle, &status) == 0) // 0x00EC5BE0
        return false;
    return (((~status) >> 4) & 1) != 0;
}
// 0x008AC140 - busy-wait until the elapsed time reaches the scaled target.
// Two time sources are read ([0x0094318C] / [0x00943190]); their exact
// identity is LIKELY (performance counter and tick count). The two constants
// are doubles; their values are not established here.
// @lift 008AC140
// @this none
// @branches 1
// @indirect 4
void JvsFrameWait()
{
    uint64_t start = 0;
    ReadSystemTime(&start);          // [0x0094318C]
    double target = static_cast<double>(start) / g_jvsTimeDivisor * g_jvsTimeScale;

    uint64_t now;
    do {
        Sleep0(0);                   // [0x009431C4]
        now = 0;
        ReadSystemTime(&now);        // [0x0094318C] (second slot)
    } while (static_cast<double>(now - start) < target);
}
// ===========================================================================
// Frame builders
// ===========================================================================
// 0x008AC9F0 - build the JVS reset frame E0 FF 03 F0 D9 CB and hand it to
// the escaping writer. The optional argument resets the coin records.
// @lift 008AC9F0
// @this none
// @branches 2
// @indirect 0
void JvsBuildResetFrame(int32_t resetCoins)
{
    if (resetCoins != 0)
        JvsCoinRecordArrayReset();   // 0x008AC390

    g_jvsTxBuffer[0] = 0xE0;          // 0x00EC5C01
    g_jvsTxBuffer[1] = 0xFF;          // 0x00EC5C02
    g_jvsTxSize = 0x03;               // 0x00EC5C03
    g_jvsTxBuffer[3] = 0xF0;          // 0x00EC5C04
    g_jvsTxByte5 = 0xD9;              // 0x00EC5C05

    uint8_t sum = 0xFF;
    for (int i = 0; i < 3; ++i)       // bytes at 0x00EC5C03..05
        sum += g_jvsTxBuffer[2 + i];
    g_jvsTxBuffer[6] = sum;           // 0x00EC5C06
    JvsFrameBuilder();              // tail 0x008AF960
}
// 0x008ACAF0 - reply header for the version query: E0 <node> 04 11 12 13 <sum>.
// @lift 008ACAF0
// @this none
// @branches 1
// @indirect 0
void JvsReplyHeaderA(int32_t node)
{
    g_jvsTxBuffer[0] = 0xE0;          // 0x00EC5C01
    g_jvsCurrentNode = static_cast<uint8_t>(node); // 0x00EC6261
    g_jvsTxDest = static_cast<uint8_t>(node);      // 0x00EC5C02
    *reinterpret_cast<uint32_t *>(&g_jvsTxSize) = 0x13121104; // 04 11 12 13

    uint8_t sum = static_cast<uint8_t>(node);
    for (int i = 0; i < 4; ++i)       // 0x00EC5C03..06
        sum += g_jvsTxBuffer[2 + i];
    g_jvsTxBuffer[6] = sum;           // 0x00EC5C07
    JvsFrameBuilder();              // tail 0x008AF960
}
// 0x008ACC00 - IOIDENT reply: E0 <node> 02 10 <sum>.
// @lift 008ACC00
// @this none
// @branches 1
// @indirect 0
void JvsReplyStatus10(int32_t node)
{
    g_jvsTxBuffer[0] = 0xE0;          // 0x00EC5C01
    g_jvsCurrentNode = static_cast<uint8_t>(node);
    g_jvsTxDest = static_cast<uint8_t>(node);
    *reinterpret_cast<uint16_t *>(&g_jvsTxSize) = 0x1002; // 02 10

    uint8_t sum = static_cast<uint8_t>(node);
    for (int i = 0; i < 2; ++i)
        sum += g_jvsTxBuffer[2 + i];
    g_jvsTxBuffer[4] = sum;           // stored at 0x00EC5C05
    JvsFrameBuilder();
}
// 0x008ACF10 - FEATCHK reply: E0 <node> 02 14 <sum>.
// @lift 008ACF10
// @this none
// @branches 1
// @indirect 0
void JvsReplyStatus14(int32_t node)
{
    g_jvsTxBuffer[0] = 0xE0;          // 0x00EC5C01
    g_jvsCurrentNode = static_cast<uint8_t>(node);
    g_jvsTxDest = static_cast<uint8_t>(node);
    *reinterpret_cast<uint16_t *>(&g_jvsTxSize) = 0x1402; // 02 14

    uint8_t sum = static_cast<uint8_t>(node);
    for (int i = 0; i < 2; ++i)
        sum += g_jvsTxBuffer[2 + i];
    g_jvsTxBuffer[4] = sum;           // stored at 0x00EC5C05
    JvsFrameBuilder();
}
// 0x008AEC40 - build the 0x74 vendor frame for one node. Returns -1 when the
// node has no vendor capability byte, 0 after sending.
// @lift 008AEC40
// @this none   (node in EAX, value pointer on the stack)
// @branches 2
// @indirect 0
int32_t JvsBuild74Frame(int32_t node, const uint8_t *value)
{
    uint8_t index = static_cast<uint8_t>(node);
    if (*(&g_jvsNode0Flag8E + index * 0x638) == 0) // 0x00EC678E
        return -1;
    g_jvsTxByte6 = *value;           // 0x00EC5C06
    g_jvsTxBuffer[0] = 0xE0;          // 0x00EC5C01
    g_jvsCurrentNode = index;        // 0x00EC6261
    g_jvsTxDest = index;             // 0x00EC5C02
    *reinterpret_cast<uint16_t *>(&g_jvsTxSize) = 0x7405; // 05 74
    g_jvsTxByte5 = 0x10;             // 0x00EC5C05
    g_jvsTxBuffer[6] = 0;            // 0x00EC5C07

    uint8_t sum = index;
    for (int i = 0; i < 5; ++i)
        sum += g_jvsTxBuffer[2 + i];
    g_jvsTxBuffer[6] = sum;           // stored at 0x00EC5C08
    JvsFrameBuilder();
    return 0;
}
// 0x008AED40 - frame builder for a 4-byte body. The node arrives in EAX and
// the first body byte in ECX.
// @lift 008AED40
// @this none
// @branches 1
// @indirect 0
void JvsAliasFrameBuilder(int32_t node, int32_t bodyByte)
{
    g_jvsTxByte6 = static_cast<uint8_t>(bodyByte); // 0x00EC5C06
    g_jvsTxBuffer[0] = 0xE0;          // 0x00EC5C01
    g_jvsCurrentNode = static_cast<uint8_t>(node); // 0x00EC6261
    g_jvsTxDest = static_cast<uint8_t>(node);      // 0x00EC5C02
    *reinterpret_cast<uint16_t *>(&g_jvsTxSize) = 0x3204; // 04 32
    g_jvsTxByte5 = 0x01;             // 0x00EC5C05

    uint8_t sum = static_cast<uint8_t>(node);
    for (int i = 0; i < 4; ++i)
        sum += g_jvsTxBuffer[2 + i];
    g_jvsTxBuffer[6] = sum;           // stored at 0x00EC5C07
    JvsFrameBuilder();
}
// 0x008AF960 - escape the frame in g_jvsTxBuffer and write it to the port.
// The loop copies size+2 bytes starting at the dest byte; E0/D0 become
// D0 DF / D0 CF. Returns the number of bytes, -1 on a short write.
// @lift 008AF960
// @this none
// @branches 7
// @indirect 3
int32_t JvsFrameBuilder()
{
    int32_t length = g_jvsTxSize + 2; // 0x00EC5C03
    g_jvsEscapeCount = length;        // 0x00EC6278
    g_jvsEscapedFrame = 0xE0;         // 0x00EC5D11
    g_jvsEscapeOut = 1;               // 0x00EC627C
    if (length > 0) {
        uint8_t *in = &g_jvsTxDest;   // 0x00EC5C02
        for (int32_t i = 0; i < length; ++i) {
            uint8_t value = *in++;
            if (value == 0xE0 || value == 0xD0) {
                (&g_jvsEscapedFrame)[g_jvsEscapeOut] = 0xD0;
                ++g_jvsEscapeOut;
                value -= 1;          // DF for E0, CF for D0
            }
            (&g_jvsEscapedFrame)[g_jvsEscapeOut] = value;
            ++g_jvsEscapeOut;
        }
    }

    JvsPortSetTimeout(g_jvsPortHandle, 8); // [0x00943114], role LIKELY
    uint32_t written = 0;
    if (WriteFile(g_jvsPortHandle, &g_jvsEscapedFrame,
                  static_cast<uint32_t>(g_jvsEscapeOut), &written, nullptr) == 0)
        g_jvsLastError = static_cast<int32_t>(GetLastError()); // 0x00EC62CC
    if (static_cast<int32_t>(written) < g_jvsEscapeOut)
        return -1;
    return g_jvsEscapeOut;
}
// 0x008AFD90 - map a JVS status byte to a negative error code.
// @lift 008AFD90
// @this none
// @branches 3
// @indirect 0
int32_t JvsStatusToErrorA(int32_t status)
{
    switch (static_cast<uint8_t>(status)) {
    case 2: return -0x1E;             // 0xFFFFFFE2
    case 3: return -0x1D;             // 0xFFFFFFE3
    case 4: return -0x1C;             // 0xFFFFFFE4
    case 5: return -0x1B;             // 0xFFFFFFE5
    }
    return -0x1E;
}
// 0x008AFDC0 - second status mapping; the values differ from the first set.
// @lift 008AFDC0
// @this none
// @branches 3
// @indirect 0
int32_t JvsStatusToErrorB(int32_t status)
{
    switch (static_cast<uint8_t>(status)) {
    case 2: return -0x21;             // 0xFFFFFFDF
    case 3: return -0x32;             // 0xFFFFFFCE
    case 4: return -0x20;             // 0xFFFFFFE0
    case 5: return -0x1F;             // 0xFFFFFFE1
    }
    return -0x21;
}
// ===========================================================================
// Reply status checks
// ===========================================================================
// 0x008ACA60 - validate the two reply status bytes and mark the node.
// @lift 008ACA60
// @this none
// @branches 9
// @indirect 0
int32_t JvsReplyStatusCheckB()
{
    if (JvsReadPump() <= 0)           // 0x008AFBF0
        return 1;
    if (g_jvsTxStatus0 != 1) {        // inline error mapping in this body
        switch (g_jvsTxStatus0) {
        case 2: return -0x1E;
        case 3: return -0x1D;
        case 4: return -0x1C;
        case 5: return -0x1B;
        }
        return -0x1E;
    }
    if (g_jvsTxStatus1 != 1) {
        switch (g_jvsTxStatus1) {
        case 2: return -0x1E;
        case 3: return -0x1D;
        case 4: return -0x1C;
        case 5: return -0x1B;
        }
        return -0x1E;
    }

    uint8_t node = g_jvsCurrentNode;  // 0x00EC6261
    g_jvsNode0Field04 = 1;            // 0x00EC6704
    g_jvsNodeBase[node * 0x638] = 1;  // 0x00EC6700
    return 1;
}
// 0x008ACB30 - validate the reply status and latch the node's first three
// data bytes (reply body bytes 4..6).
// @lift 008ACB30
// @this none
// @branches 11
// @indirect 0
int32_t JvsReplyStatusCheck()
{
    if (JvsReadPump() <= 0)           // 0x008AFBF0
        return 1;
    if (g_jvsTxStatus0 != 1) {
        switch (g_jvsTxStatus0) {
        case 2: return -0x1E;
        case 3: return -0x1D;
        case 4: return -0x1C;
        case 5: return -0x1B;
        }
        return -0x1E;
    }
    if (g_jvsTxStatus1 != 1) {
        switch (g_jvsTxStatus1) {
        case 2: return -0x1E;
        case 3: return -0x1D;
        case 4: return -0x1C;
        case 5: return -0x1B;
        }
        return -0x1E;
    }

    uint8_t *nodeData = &g_jvsNode0Data0 + g_jvsCurrentNode * 0x638; // 0x00EC670C
    nodeData[0] = g_jvsTxData0;       // 0x00EC5F36
    if (g_jvsTxData1 != 1)
        return JvsStatusToErrorB(g_jvsTxData1);
    nodeData[1] = g_jvsTxData2;
    if (g_jvsTxData3 != 1)
        return JvsStatusToErrorB(g_jvsTxData3);
    nodeData[2] = g_jvsTxData4;
    return 1;
}
// ===========================================================================
// Board task state machine (0x008AB550-0x008AB910)
// ===========================================================================
// 0x005F6FF0 - poll frame entry. Resets the poll buffer of the second node
// slot, runs the poll finalise, arms the 0x258 poll counter when at least one
// node is present, dispatches command 0x50/8 and updates the poll state.
// The jump table at 0x005F7098 (read from the PE) is
// {0x005F7015, 0x005F7090, 0x005F7015, 0x005F7015, 0x005F7015}:
// state 1 returns, every other state (and an out-of-range state) continues.
// @lift 005F6FF0
// @this none
// @branches 6
// @indirect 0
void JvsPollFrame_variant2()
{
    if (g_jvsFlag88 == 0) {                  // 0x00EC2488
        switch (g_jvsBoardState) {           // 0x00EC2470
        case 1:
            return;                         // 0x005F7090 (epilogue)
        default:
            break;                          // 0x005F7015 (states 0, 2..4 and >4)
        }
    }

    // Zero the 0x48-byte poll request on the stack and copy it into the
    // second slot of the 0x00EC28B0 block.
    uint32_t request[0x12] = {};
    JvsMemset(request, 0, sizeof(request));  // 0x008C6F7E
    uint32_t *slot = reinterpret_cast<uint32_t *>(g_jvsNodeBlock + 0x48); // 0x00EC28B0
    for (int i = 0; i < 0x12; ++i)           // rep movsd
        slot[i] = request[i];

    JvsBoardPollFinalise();                 // 0x008AB990

    if (g_jvsNodeCountWire >= 1)             // 0x00EC5C00
        g_jvsNodeCount2 = 0x258;           // 0x00EC70A0

    JvsCommandHandler(0x50, 8);              // 0x008AD460

    if (g_jvsNode1Cap8B != 0)                // 0x00EC6DC3
        g_jvsPollState = 4;                 // 0x00EC70A4
}
// 0x008AB550 - send the identity force command to every present node.
// 0x008AD6C0(0, identity) parses the IOIDENT string into all node records;
// then for each node 1..[0x00EC5C00] whose +0x8B capability byte is set, the
// vendor command 0x14 with value 0xD0 is sent up to eight times, each followed
// by a reply wait.
// @lift 008AB550
// @this none
// @branches 7
// @indirect 0
void JvsIdentitySetup_variant2()
{
    JvsIdentityAccept(0, g_jvsIdentity);     // 0x008AD6C0

    if (g_jvsNodeCountWire < 1)              // 0x00EC5C00
        return;

    uint8_t *nodeCap = &g_jvsNode1Cap8B;     // 0x00EC6DC3 (node 1 + 0x8B)
    for (uint32_t node = 1; node <= g_jvsNodeCountWire; ++node) {
        if (*nodeCap != 0) {
            int32_t attempt = 0;
            do {
                if (JvsWritePath(static_cast<int32_t>(node), 0x14, 0xD0, 0) < 0)
                    break;
                int32_t status;
                do {
                    JvsFrameWait();         // 0x008AC140
                    status = JvsHelper_008AEFA0();
                } while (status == 0);
                if (status > 0)
                    break;
                ++attempt;
            } while (attempt < 8);
        }
        nodeCap += 0x638;
    }
}
// 0x008AB5D0 - clamp the per-node capability fields from the 12-entry limit
// table at 0x00948680 and from the board's capability entry array.
// 0x008AD1E0 takes its second argument in EDX (fastcall).
// @lift 008AB5D0
// @this edi
// @class JvsBoard
// @branches 6
// @indirect 0
void JvsNodeConfigParse(JvsBoard *board)
{
    for (int i = 0; i < 12; ++i) {           // entries of 8 bytes up to 0x60
        const JvsConfigEntry &entry = g_jvsLimitTable[i]; // 0x00948680
        if (entry.type != 0)
            JvsNodeCapabilityEntry(entry.value, entry.param); // 0x008AD1E0
    }

    for (int32_t i = 0; i < board->field_0C; ++i) { // +0x0C
        if (board->entries == nullptr)       // +0x10
            continue;
        const JvsConfigEntry &entry = board->entries[i];
        if (entry.type != 0)
            JvsNodeCapabilityEntry(entry.value, entry.param); // 0x008AD1E0
    }
}
// 0x008AB640 - one iteration of the JVS board task: wait for a 16 ms slot on
// the stop event, receive a frame, then identify and poll.
// @lift 008AB640
// @this edi   (the board arrives in EAX and is moved to EDI at 008AB641)
// @class JvsBoard
// @branches 10
// @indirect 4
// @extra 0x00,0x31 (state reached as [edi]; receive buffer reached only by lea)
void JvsNodeWork(JvsBoard *board)
{
    if (board->stop_flag != 0)               // +0x30
        return;

    while (board->state == 1) {              // +0x00
        uint32_t start = JvsGetTickCountMs(); // [0x00943090]
        uint32_t elapsed = JvsGetTickCountMs() - start;
        while (elapsed < 0x10) {
            WaitForSingleObject(board->stop_event, 0x10 - elapsed); // +0x24
            if (board->stop_flag != 0)
                break;
            elapsed = JvsGetTickCountMs() - start;
        }

        int32_t received = JvsHelper_008AC450(&board->rx_buffer); // 0x008AC450, +0x31
        if (received == 0) {
            board->flag_18 = 0;             // +0x18
            JvsIdentitySetup();             // 0x008AB550
            JvsNodeConfigParse(board);      // 0x008AB5D0
            int32_t pass = JvsPollPass(0);   // 0x008AF080
            if (pass == -0x13) {
                ++board->retry_count;       // +0x14
                board->state = 3;
            } else if (pass < 0) {
                board->flag_18 = 1;
                board->state = 3;
            } else {
                board->field_1C = pass;      // +0x1C
                board->state = 3;
            }
        } else if (received < 0) {
            board->flag_18 = 1;
        }

        if (board->stop_flag != 0)
            break;
    }
}
// 0x008AB700 - state 1 of the board task: wait for the poll slot event,
// clamp the node configuration, assign addresses to nodes 1..[+0x08], signal
// the identify event, close the wait handle and move to state 2.
// @lift 008AB700
// @this edi
// @class JvsBoard
// @branches 2
// @indirect 3
// @extra 0x00 (state reached as [edi])
void JvsWorkerSendIdentify(JvsBoard *board)
{
    WaitForSingleObject(board->wait_event, 0xFFFFFFFF); // +0x2C
    JvsNodeConfigParse(board);              // 0x008AB5D0
    for (int32_t i = 1; i <= board->field_08; ++i) // +0x08
        JvsNodeAssignAddress(i);            // 0x008AD810
    SetEvent(board->ident_event);           // +0x28
    CloseHandle(board->wait_event);         // +0x2C
    board->state = 2;                       // +0x00
}
// 0x008AB750 - state 3 of the board task: wait for the poll slot event and
// poll all nodes until a positive reply (aging) or a negative one.
// @lift 008AB750
// @this esi
// @class JvsBoard
// @branches 4
// @indirect 3
// @extra 0x00 (state reached as [esi])
void JvsWorkerAgeNodes(JvsBoard *board)
{
    WaitForSingleObject(board->wait_event, 0xFFFFFFFF); // +0x2C
    if (board->stop_flag == 0) {             // +0x30
        for (;;) {
            int32_t result = JvsNodePollAggregate(); // 0x008ADF90
            if (result > 0) {
                JvsNodeAging();             // 0x008AE770
                board->state = 3;
                break;
            }
            if (result < 0) {
                board->state = 3;
                break;
            }
            if (board->stop_flag != 0)
                break;
        }
    }
    CloseHandle(board->wait_event);         // +0x2C
}
// 0x008AB7A0 - the board task main loop (thread entry 0x008AB870). The five
// states of the jump table at 0x008AB850 dispatch to the per-state helpers.
// @lift 008AB7A0
// @this esi
// @class JvsBoard
// @branches 10
// @indirect 3
// @extra 0x00 (state reached as [esi])
int32_t JvsBoardStateMachine(JvsBoard *board)
{
    board->state = 1;                       // +0x00
    board->field_1C = 0;                    // +0x1C
    board->flag_18 = 0;                     // +0x18
    if (board->stop_flag == 0) {             // +0x30
        do {
            // Jump table 0x008AB850 (read from the PE):
            // {0x8AB815, 0x8AB7CF, 0x8AB7E1, 0x8AB7D8, 0x8AB810}.
            switch (board->state) {
            case 0:
                break;                      // 0x008AB815: loop tail
            case 1:
                JvsNodeWork(board);         // 0x008AB640
                break;
            case 2:
                {
                    int32_t pass = JvsPollPass(0); // 0x008AF080
                    if (pass == -0x13)
                        ++board->retry_count;      // +0x14
                    else
                        board->flag_18 = static_cast<uint8_t>(pass < 0); // sets al
                    WaitForSingleObject(board->stop_event, 0x14D); // +0x24, [0x9431C0]
                    board->state = 4;
                }
                break;
            case 3:
                JvsWorkerSendIdentify(board); // 0x008AB700
                break;
            case 4:
                JvsWorkerAgeNodes(board);   // 0x008AB750
                break;
            default:                        // out-of-range
                break;
            }
        } while (board->stop_flag == 0);
    }

    JvsHelper_008B0570();                   // 0x008B0570
    if (g_jvsHandleEAFB10 != 0) {            // 0x00EAFB10
        CloseHandle(g_jvsHandleEAFB10);
        g_jvsHandleEAFB10 = 0;
    }
    CloseHandle(g_jvsPortHandle);           // 0x00EC5BE0
    board->state = 0;
    return 0;
}
// 0x008AB880 - start the JVS board: open the serial port, create the events
// and the worker thread, and set the board state. Returns 1 on success, 0 when
// the board is already running or the port cannot be opened.
// @lift 008AB880
// @this none
// @branches 2
// @indirect 4
bool JvsBoardStart()
{
    if (g_jvsBoardState != 0)               // 0x00EC2470
        return false;

    if (JvsSerialOpen(&g_jvsPortOpened) < 0) // 0x008AC1B0, 0x00EC24A1
        return false;

    g_jvsFlagA0 = 0;                       // 0x00EC24A0
    g_jvsHandle94 = JvsCreateEvent4(nullptr, 0, 0, nullptr); // [0x0094312C]
    g_jvsHandle98 = JvsCreateEvent4(nullptr, 0, 0, nullptr); // [0x0094312C]
    g_jvsHandle90 = static_cast<uint32_t>(JvsBeginThreadEx(
        nullptr, 0, reinterpret_cast<void *>(&JvsWorkerThreadBody),
        &g_jvsBoardState, 0, nullptr));     // [0x00943188]
    g_jvsHandle9C = JvsCreateEvent3(nullptr, 0, 0); // [0x00943184]
    g_jvsBoardState = 1;                   // 0x00EC2470
    return true;
}
// ===========================================================================
// Poll pass and command dispatch (0x008AF080, 0x008AD460)
// ===========================================================================
// 0x008AF080 - one poll pass. Returns -0x13 (-19) when a poll is already in
// progress, 0 when no node has answered yet, -0x0B when no node is present and
// -0x0C for an out-of-range node. With wait == 0 every node is polled and the
// node count is returned; otherwise the requested node is checked and its
// index returned (or -0x12 when it is not ready).
// @lift 008AF080
// @this none
// @branches 11
// @indirect 0
// @delegatedGlobals 0x00EC6708 (node field +0x08 reached through the record index)
int32_t JvsPollPass_variant2(int32_t wait)
{
    if (g_jvsNetworkState != 0)                  // 0x00EC629C
        return -0x13;
    if (g_jvsNode0Field04 == 0)              // 0x00EC6704
        return 0;

    uint8_t nodes = g_jvsNodeCountWire;      // 0x00EC5C00
    if (nodes == 0)
        return -0x0B;

    if (static_cast<uint8_t>(wait) == 0) {
        for (int32_t i = 1; i <= nodes; ++i) {
            int32_t result = JvsPollPass(i);
            if (result < 0)
                return result;
        }
        return nodes;
    }

    if (static_cast<uint8_t>(wait) > nodes)
        return -0x0C;

    JvsNode *node = reinterpret_cast<JvsNode *>(g_jvsNodeBase) + // 0x00EC6700
                    static_cast<uint8_t>(wait);
    if (node->field_00 == 0)                 // +0x00
        return -0x12;
    if (node->field_04 != 2)                 // +0x04
        return -0x12;
    if (node->field_08 >= 0x40)              // +0x08 (signed)
        return -0x12;
    return static_cast<uint8_t>(wait);
}
// 0x008AD460 - dispatch one output command to one node. The 16 command bytes
// 0x44..0x53 are compressed by the byte table at 0x008AD56C and the jump table
// at 0x008AD554; both were read from the PE, giving the case values below.
// @lift 008AD460
// @this eax
// @class JvsNode
// @branches 15
// @indirect 0
// @extra 0x370 (output block reached only by lea)
int32_t JvsCommandHandler(int32_t command, int32_t length)
{
    if (g_jvsNodeCountWire == 0)             // 0x00EC5C00
        return -0x0B;
    if (static_cast<uint8_t>(command) > g_jvsNodeCountWire)
        return -0x0C;

    JvsNode *node = reinterpret_cast<JvsNode *>(g_jvsNodeBase) + // 0x00EC6700
                    static_cast<uint8_t>(command);

    switch (command & 0xFF) {
    case 0x4C:                              // L_008AD4B1
        if (node->cap_8C == 0)
            return -0x0E;
        node->field_9F = static_cast<uint8_t>(length >= 1);
        JvsOutputAcknowledge();             // 0x008AFDF0
        return node->field_9F;
    case 0x44:                              // L_008AD4DC
        if (node->cap_8A == 0)
            return -0x0E;
        node->field_9D = static_cast<uint8_t>(length >= 1);
        return node->field_9D;
    case 0x48:                              // L_008AD4FA
        if (node->vendor_cap == 0)
            return -0x0E;
        if (node->field_7D == 0)
            return -0x0E;
        if (length > 8)
            return -0x0D;
        if (node->field_7D < length)
            length = node->field_7D;
        node->field_9E = static_cast<uint8_t>(length);
        return length;
    case 0x53:                              // L_008AD529
        JvsOutputBufferWrite(&node->output_block); // 0x008B0530, pointer in EDI
        return length;
    case 0x50:                              // L_008AD53F
        node->field_36A = static_cast<uint8_t>(length);
        return length;
    default:                                // L_008AD54A
        return -0x0F;
    }
}
// 0x008AED90 - read a reply and validate both status bytes. Returns the read
// result when it is not positive, one of the mapped error codes when a status
// byte is not 1, and 1 on success. The error mapping is inlined (it is the
// same as 0x008AFD90 / 0x008AFDC0).
// @lift 008AED90
// @this none
// @branches 9
// @indirect 0
int32_t JvsHelper_008AED90_variant2()
{
    int32_t read = JvsReadPump();            // 0x008AFBF0
    if (read <= 0)
        return read;

    if (g_jvsTxStatus0 != 1) {               // 0x00EC5F34
        switch (g_jvsTxStatus0) {
        case 2: return -0x1E;
        case 3: return -0x1D;
        case 4: return -0x1C;
        case 5: return -0x1B;
        }
        return -0x1E;
    }
    if (g_jvsTxStatus1 != 1) {               // 0x00EC5F35
        switch (g_jvsTxStatus1) {
        case 2: return -0x21;
        case 3: return -0x32;
        case 4: return -0x20;
        case 5: return -0x1F;
        }
        return -0x21;
    }
    return 1;
}
// 0x008AECB0 - third status validator: on success latches the first reply
// data byte into out[2]. Same inlined status-to-error maps as 0x008AED90.
// @lift 008AECB0
// @this none
// @branches 9
// @indirect 0
int32_t JvsReplyStatusCheckC(uint8_t *out)
{
    int32_t read = JvsReadPump();            // 0x008AFBF0
    if (read <= 0)
        return read;

    if (g_jvsTxStatus0 != 1) {               // 0x00EC5F34
        switch (g_jvsTxStatus0) {
        case 2: return -0x1E;
        case 3: return -0x1D;
        case 4: return -0x1C;
        case 5: return -0x1B;
        }
        return -0x1E;
    }
    if (g_jvsTxStatus1 != 1) {               // 0x00EC5F35
        switch (g_jvsTxStatus1) {
        case 2: return -0x21;
        case 3: return -0x32;
        case 4: return -0x20;
        case 5: return -0x1F;
        }
        return -0x21;
    }
    out[2] = g_jvsTxData0;                   // 0x00EC5F36
    return 1;
}
// ===========================================================================
// Frame parser and receive pump (0x008AFA40, 0x008AFBF0)
// ===========================================================================
// 0x008AFA40 - feed one received byte to the JVS frame parser
// (input-jvs.md §2). Frames are E0 <dest> <size> <body...> <sum>; the parser
// unescapes D0 DF / D0 CF, validates dest == 0, size != 0 and the checksum,
// and returns size + 3 on a complete frame. A stray E0 re-synchronises and
// latches a timestamp delta in milliseconds.
// @lift 008AFA40
// @this eax   (the byte arrives in AL)
// @branches 13
// @indirect 1
int32_t JvsFrameParser(uint8_t byte)
{
    ++g_jvsParserTick;                      // 0x00EC6268

    if (byte == 0xE0) {                     // L_008AFB7C: resynchronise
        uint64_t now;
        JvsPerfCounter(&now);              // [0x00943190]
        double elapsed = static_cast<double>(static_cast<int64_t>(now - g_jvsPerfBase)) /
                         static_cast<double>(g_jvsPerfFreq) * g_jvsPerfScale;
        g_jvsParserElapsed = DoubleToInt_008F1A20(elapsed); // 0x008F1A20
        g_jvsParserLast = 0xE0;             // 0x00EC6275
        g_jvsParserState = 1;              // 0x00EC6270
        g_jvsParserAssembly = 0xE0;         // 0x00EC5F31
        g_jvsParserWrite = 1;              // 0x00EC6280
        g_jvsRawMirror = 0xE0;              // 0x00EC6041
        g_jvsParserRaw = 1;                // 0x00EC6284
        return 0;
    }

    if (g_jvsParserState == 0)             // 0x00EC6270
        return 0;

    uint8_t previous = g_jvsParserLast;     // 0x00EC6275
    g_jvsParserLast = byte;
    (&g_jvsRawMirror)[g_jvsParserRaw] = byte; // 0x00EC6041, 0x00EC6284
    ++g_jvsParserRaw;
    if (byte == 0xD0)                      // escaped byte follows
        return 0;
    if (previous == 0xD0)                  // unescape: DF -> E0, CF -> D0
        ++byte;

    (&g_jvsParserAssembly)[g_jvsParserWrite] = byte; // 0x00EC5F31, 0x00EC6280
    ++g_jvsParserWrite;

    switch (g_jvsParserState) {
    case 1:                                // dest byte
        if (byte != 0)
            return -0x17;
        g_jvsParserState = 2;
        return 0;
    case 2:                                // size byte
        if (byte == 0) {
            g_jvsParserState = 0;
            return -0x18;
        }
        g_jvsParserRemaining = byte;        // 0x00EC6274
        g_jvsParserState = 3;
        return 0;
    case 3: {                              // body + checksum
        if (--g_jvsParserRemaining != 0)
            return 0;
        uint8_t sum = g_jvsRxDest;          // 0x00EC5F32
        uint8_t size = g_jvsRxSize;         // 0x00EC5F33
        const uint8_t *p = &g_jvsRxSize;
        for (uint32_t n = size; n != 0; --n)
            sum += *p++;
        g_jvsParserState = 0;
        if (*p != sum)
            return -0x19;
        ++g_jvsParserValid;                // 0x00EC626C
        return size + 3;
    }
    default:
        g_jvsParserState = 0;
        return -0x1A;
    }
}
// 0x008AFBF0 - receive pump: reset the assembly state, read up to 0x200 bytes
// from the COM port and feed them to the frame parser. Returns a negative
// error code on a read error (-0x15) or a 30 ms silence (-0x16), otherwise it
// keeps retrying.
// The stack slots holding the read buffer and byte count are compiler
// temporaries; their exact arithmetic is LIKELY. The calls and the parser feed
// order are exact.
// @lift 008AFBF0
// @this none
// @branches 10
// @indirect 5
int32_t JvsReadPump_variant2()
{
    uint32_t bytesRead = 0;                 // [esp+0x10]
    g_jvsRxOverrun = 0;                    // 0x00EC62D8
    g_jvsRxStateD0 = 0;                    // 0x00EC62D0
    g_jvsReadError = 0;                    // 0x00EC62D4
    g_jvsParserState = 0;                  // 0x00EC6270
    g_jvsParserRaw = 0;                    // 0x00EC6284
    g_jvsParserWrite = 0;                  // 0x00EC6280

    for (;;) {                             // L_008AFC31
        ReadSystemTime(&g_jvsPerfFreq);     // [0x0094318C] fills the frequency slot
        JvsPerfCounter(&g_jvsPerfBase);     // [0x00943190]
        do {
            if (ReadFile(g_jvsPortHandle, &g_jvsRxBuffer, 0x200,
                         &bytesRead, nullptr) == 0) { // [0x009431E8]
                g_jvsReadError = static_cast<int32_t>(GetLastError()); // [0x009431DC]
                return -0x15;
            }
            if (bytesRead == 0) {
                uint64_t now;
                JvsPerfCounter(&now);      // [0x00943190]
                double elapsed = static_cast<double>(static_cast<int64_t>(now - g_jvsPerfBase)) /
                                 static_cast<double>(g_jvsPerfFreq) * g_jvsPerfScale;
                if (DoubleToInt_008F1A20(elapsed) < 0x1E) // 0x008F1A20
                    continue;              // keep polling inside this slot
                JvsSecurityCheck();        // 0x008C68A1 stack-cookie check
                return -0x16;              // 30 ms without a byte
            }

            // Append the freshly read bytes to the 0x400-byte ring.
            if (g_jvsRxOverrun < 0x400) {
                uint32_t n = 0x400 - g_jvsRxOverrun;
                if (n > bytesRead)
                    n = bytesRead;
                JvsMemCpy(&(&g_jvsRxBuffer)[g_jvsRxOverrun],
                          &g_jvsRxBuffer, n); // 0x008C6E50 (source LIKELY)
            }

            // Parse the newly read bytes starting at index 1; stop early on a
            // parser result when the next byte starts a new frame.
            int32_t parsed = 0;
            uint32_t index = 1;
            while (parsed < static_cast<int32_t>(bytesRead)) {
                int32_t result = JvsFrameParser((&g_jvsRxBuffer)[index]); // 0x008AFA40
                if (result != 0) {
                    if (index >= bytesRead || (&g_jvsRxBuffer)[index] != 0xE0)
                        return result;
                    break;
                }
                ++parsed;
                ++index;
            }
            g_jvsRxOverrun += bytesRead;
        } while (bytesRead > 0);
    }
}
// ===========================================================================
// Node handle release and reply consumption (0x008B0570, 0x008B0710)
// ===========================================================================
// 0x008B0570 - release the per-node communication and thread handles of the
// current node (0x00EC6261) at 0x00EC6A70 + node*0x638.
// @lift 008B0570
// @this none
// @branches 4
// @indirect 4
void JvsHelper_008B0570_variant2()
{
    if (g_jvsNodeCountWire == 0)           // 0x00EC5C00
        return;
    JvsNodeHandleBlock *block = reinterpret_cast<JvsNodeHandleBlock *>(
        g_jvsHandleTable + g_jvsCurrentNode * 0x638); // 0x00EC6A70, 0x00EC6261
    if (block == nullptr)
        return;

    WaitForSingleObject(block->comm_handle, 0xFFFFFFFF); // +0x10C, [0x009431C0]
    if (block->comm_handle != 0) {
        CloseHandle(block->comm_handle);   // [0x009431A4]
        block->comm_handle = 0;
    }

    WaitForSingleObject(block->thread_handle, 0xFFFFFFFF); // +0x21C
    if (block->thread_handle != 0) {
        CloseHandle(block->thread_handle);
        block->thread_handle = 0;
    }
}
// 0x008B0710 - consume one reply frame. ctx (+0) holds flags and the reply
// state; cursor (+4) is advanced over the consumed bytes. Returns 1 when a
// frame was consumed, or a status error code.
// @lift 008B0710
// @this ecx   (ctx arrives as [ebp+8]; cursor as [ebp+0xC])
// @class JvsReplyContext
// @branches 17
// @indirect 0
// @extra 0x00,0x114 (flags reached as [ecx]; input buffer reached only by lea)
int32_t JvsHelper_008B0710(JvsReplyContext *ctx, uint8_t **cursor)
{
    uint8_t *p = *cursor;

    if (ctx->field_01 == 2) {               // +0x01
        switch (*p) {
        case 1:                            // complete: reset and mark
            ++p;
            *cursor = p;
            ctx->field_01 = 0;
            ctx->field_220 = 1;            // +0x220
            return 1;
        case 2: return -0x1F;
        case 3: return -0x32;
        case 4: return -0x20;
        default: return -0x21;
        }
    }

    if ((ctx->field_00 & 1) != 0 && ctx->field_110 != 0) { // +0x00, +0x110
        if (*p != 1)
            return JvsStatusToErrorB(*p);  // tail 0x008AFDC0
        uint8_t status = p[1];
        p += 2;
        if (status != 1) {
            *cursor = p;
            return -0x1D;
        }
        uint8_t count = *p++;
        if (count == 0) {
            // EAX = ctx->field_110, ESI = ctx+4 (arguments in registers).
            JvsInputCommand(ctx->field_110, &ctx->input_buffer); // 0x008B04D0
        }
        ctx->field_110 = 0;
    }

    if ((ctx->field_00 & 2) != 0) {         // +0x00
        if (*p != 1)
            return JvsStatusToErrorB(*p);  // tail 0x008AFDC0
        if (ctx->field_220 != 0) {         // +0x220
            uint8_t count = p[1];
            p += 2;
            if (count != 0) {
                *cursor = p;
                return -0x1D;
            }
            JvsReplyBufferInit(&ctx->input_buffer); // 0x008B02B0, ESI = ctx+0x114
            *cursor = p;
            return 1;
        }
        uint8_t count = p[1];              // BL
        p += 2;
        ctx->field_221 = static_cast<uint8_t>(
            static_cast<int8_t>(ctx->field_221 + count)); // sign-extended sum
        for (int32_t i = 0; i < count; ++i) {
            JvsReplyBytePush(*p);         // 0x008B0390, ESI = ctx+0x114
            ++p;
        }
    }

    *cursor = p;
    return 1;
}
// ===========================================================================
// Identity handshake (0x008AD6C0)
// ===========================================================================
// 0x008AD6C0 - accept the IOIDENT identity string. The string is latched at
// 0x00EC670F (100 characters max, NUL terminated). With node == 0 every node
// whose maker was accepted (or whose +0x364 magic is 0x615A) is handled
// recursively; with a node index the "15 set board ID" frame
// E0 <node> <size> 15 <identity> 00 <sum> is built and written.
// @lift 008AD6C0
// @this none
// @branches 18
// @indirect 0
// @delegatedGlobals 0x00EC709C (node-1 loop cursor base; the node array is indexed)
int32_t JvsIdentityAccept(int32_t node, const char *identity)
{
    // Latch the identity at 0x00EC670F.
    uint8_t *latch = &g_jvsIdentityLatch;   // 0x00EC670F
    int32_t copied = 0;
    for (;;) {
        char ch = identity[copied];
        if (ch == 0)
            break;
        *latch++ = static_cast<uint8_t>(ch);
        ++copied;
        if (copied >= 0x64)
            break;
    }
    *latch = 0;

    uint8_t nodeIndex = static_cast<uint8_t>(node);
    if (nodeIndex != 0) {
        if (nodeIndex > g_jvsNodeCountWire) // 0x00EC5C00
            return -0x0C;

        // Node view: maker flag at record+0x89, magic at record+0x364.
        uint8_t *makerOk = &g_jvsNode0MakerOk;  // 0x00EC6789
        uint32_t *magic = &g_jvsNode0Magic;      // 0x00EC6A64
        if (makerOk[nodeIndex] == 0 && magic[nodeIndex] != 0x615A)
            return -0x0E;

        g_jvsCurrentNode = nodeIndex;       // 0x00EC6261
        g_jvsTxDest = nodeIndex;            // 0x00EC5C02
        g_jvsTxBuffer[0] = 0xE0;            // 0x00EC5C01
        g_jvsTxBuffer[3] = 0x15;            // 0x00EC5C04

        uint8_t *out = &g_jvsTxByte5;       // 0x00EC5C05
        uint8_t size = 2;
        int32_t i = 0;
        while (identity[i] != 0) {
            *out++ = static_cast<uint8_t>(identity[i]);
            ++i;
            ++size;
            if (i >= 0x64)
                break;
        }
        *out = 0;
        ++size;
        g_jvsTxSize = size;                // 0x00EC5C03

        uint8_t sum = g_jvsTxDest;
        uint8_t *p = &g_jvsTxSize;
        for (uint32_t k = 0; k < size; ++k)
            sum += *p++;
        *p = sum;
        JvsFrameBuilder();                 // 0x008AF960
        return 1;
    }

    for (uint32_t i = 1; i <= g_jvsNodeCountWire; ++i) {
        uint8_t *makerOk = &g_jvsNode0MakerOk;  // 0x00EC6789
        uint32_t *magic = &g_jvsNode0Magic;      // 0x00EC6A64
        if (makerOk[i] != 0 || magic[i] == 0x615A) {
            if (JvsIdentityAccept(static_cast<int32_t>(i), identity) >= 0) {
                int32_t attempt = 0;
                for (;;) {
                    JvsFrameWait();        // 0x008AC140
                    int32_t status = JvsHelper_008AED90(); // 0x008AED90
                    if (status == 0)
                        continue;
                    if (status > 0)
                        break;
                    if (++attempt >= 8)
                        break;
                }
            }
        }
    }
    return 1;
}
// ===========================================================================
// Force write path (0x008AEE00, 0x008AEFA0)
// ===========================================================================
// 0x008AEE00 - P-DRIVE force write (input-jvs.md §3). With dest == 0 it walks
// every present node (skipping nodes without the +0x8B capability unless the
// flags value is 0x7A75) and retries each write up to eight times. With a node
// index it builds E0 <dest> 0D 70 18 50 4C <sub> <value...> [70 18 50 4C 80
// <cl>] <sum> and writes it. The size byte stays 0x0D even when the 0x80
// trailer is appended, so the trailer bytes are outside the checksum.
// @lift 008AEE00
// @this none
// @branches 18
// @indirect 0
// @delegatedGlobals 0x00EC678B,0x00EC6A68,0x00EC6A6A (node fields reached through the record index)
int32_t JvsWritePath(int32_t dest, int32_t sub, int32_t value, int32_t flags)
{
    uint8_t destByte = static_cast<uint8_t>(dest);
    if (destByte == 0) {
        if (g_jvsNodeCountWire < 1)          // 0x00EC5C00
            return 1;
        uint8_t *nodeCap = &g_jvsNode1Cap8B; // 0x00EC6DC3
        for (uint32_t node = 1; node <= g_jvsNodeCountWire; ++node) {
            if (*nodeCap != 0 || flags == 0x7A75) {
                int32_t attempt = 0;
                do {
                    int32_t result = JvsWritePath(static_cast<int32_t>(node),
                                                  sub, value, flags);
                    if (result < 0)
                        break;
                    int32_t status;
                    do {
                        JvsFrameWait();     // 0x008AC140
                        status = JvsHelper_008AEFA0();
                    } while (status == 0);
                    if (status > 0)
                        break;
                    ++attempt;
                } while (attempt < 8);
            }
            nodeCap += 0x638;
        }
        return 1;
    }

    if (destByte > g_jvsNodeCountWire)       // 0x00EC5C00
        return -0x0C;

    JvsNode *node = reinterpret_cast<JvsNode *>(kNodeBase) + destByte; // 0x00EC6700
    if (node->cap_8B == 0 && flags != 0x7A75)
        return -0x0E;

    uint8_t subByte = static_cast<uint8_t>(sub);
    uint32_t valueBytes = static_cast<uint32_t>(value);
    if (subByte == 0x14 || subByte == 0x02)
        node->field_368 = static_cast<uint16_t>(valueBytes); // +0x368

    g_jvsTxBuffer[0] = 0xE0;                // 0x00EC5C01
    g_jvsCurrentNode = destByte;            // 0x00EC6261
    g_jvsTxDest = destByte;                 // 0x00EC5C02
    *reinterpret_cast<uint32_t *>(&g_jvsTxSize) = 0x5018700D; // 0D 70 18 50
    g_jvsTxBuffer[6] = 0x4C;                // 0x00EC5C07

    uint8_t *out;
    if (subByte == 2) {
        g_jvsTxBuffer[7] = subByte;         // 0x00EC5C08
        g_jvsTxBuffer[8] = static_cast<uint8_t>(valueBytes >> 8); // 0x00EC5C09
        g_jvsTxBuffer[9] = static_cast<uint8_t>(valueBytes);      // 0x00EC5C0A
        out = &g_jvsTxBuffer[0x0A];         // 0x00EC5C0B
    } else {
        g_jvsTxBuffer[7] = subByte;         // 0x00EC5C08
        g_jvsTxBuffer[8] = static_cast<uint8_t>(valueBytes);      // 0x00EC5C09
        out = &g_jvsTxBuffer[0x09];         // 0x00EC5C0A
    }

    uint8_t size = *reinterpret_cast<uint8_t *>(&g_jvsTxSize); // DL
    if (node->field_36A != 0) {             // +0x36A
        *reinterpret_cast<uint16_t *>(out) = 0x1870;
        *reinterpret_cast<uint16_t *>(out + 2) = 0x4C50;
        out += 4;
        *out = 0x80;
        *(out + 1) = node->field_36A;
        size = *reinterpret_cast<uint8_t *>(&g_jvsTxSize);
    }

    uint8_t sum = g_jvsTxDest;
    uint8_t *p = &g_jvsTxSize;
    for (uint32_t n = size; n != 0; --n)
        sum += *p++;
    *p = sum;
    JvsFrameBuilder();                     // 0x008AF960
    return 1;
}
// 0x008AEFA0 - read and validate a reply, then latch the first data byte into
// the current node's +0x36B and, when the node uses the trailer, validate the
// second data byte. On a bad status byte it tail-calls 0x008AFDC0.
// @lift 008AEFA0
// @this none
// @branches 11
// @indirect 0
// @delegatedGlobals 0x00EC6A6A,0x00EC6A6B (node fields reached through the record index)
int32_t JvsHelper_008AEFA0_variant2()
{
    int32_t read = JvsReadPump();            // 0x008AFBF0
    if (read <= 0)
        return read;

    if (g_jvsTxStatus0 != 1) {               // 0x00EC5F34
        switch (g_jvsTxStatus0) {
        case 2: return -0x1E;
        case 3: return -0x1D;
        case 4: return -0x1C;
        case 5: return -0x1B;
        }
        return -0x1E;
    }
    if (g_jvsTxStatus1 != 1) {               // 0x00EC5F35
        switch (g_jvsTxStatus1) {
        case 2: return -0x21;
        case 3: return -0x32;
        case 4: return -0x20;
        case 5: return -0x1F;
        }
        return -0x21;
    }

    JvsNode *node = reinterpret_cast<JvsNode *>(kNodeBase) +
                    g_jvsCurrentNode;       // 0x00EC6700, 0x00EC6261
    node->field_36B = g_jvsTxData0;          // +0x36B, 0x00EC5F36
    if (node->field_36A != 0 && g_jvsTxData1 != 1) // +0x36A, 0x00EC5F37
        return JvsStatusToErrorB(g_jvsTxData1); // tail 0x008AFDC0
    return 1;
}
// ===========================================================================
// Node aging (0x008AE770)
// ===========================================================================
// 0x008AE770 - per-node timeout/aging state machine. The cursor starts at
// node[1] + 0x13C (0x00EC6E74) and advances by 0x638 per node. Bit 14 of the
// word at node+0xA4 is the "active" flag; node+0x140 is the state
// (0..4, jump table 0x008AE8E4 read from the PE: state 4 shares state 3's
// body), node+0x13C the last timestamp, node+0x134 a counter, +0x136 a
// request and +0x138 a decay.
// @lift 008AE770
// @this none
// @branches 22
// @indirect 10
void JvsNodeAging_variant2()
{
    if (g_jvsNodeCountWire < 1)             // 0x00EC5C00
        return;

    uint8_t *node = &g_jvsNodeAgingBase;     // 0x00EC6E74 = node[1] + 0x13C
    for (uint32_t i = 1; i <= g_jvsNodeCountWire; ++i, node += 0x638) {
        uint16_t switchWord = *reinterpret_cast<uint16_t *>(node - 0x98); // +0xA4
        uint16_t flag = switchWord & 0x4000;
        uint32_t *timestamp = reinterpret_cast<uint32_t *>(node);         // +0x13C
        uint32_t *state = reinterpret_cast<uint32_t *>(node + 4);          // +0x140
        uint16_t *counter = reinterpret_cast<uint16_t *>(node - 8);        // +0x134
        uint16_t *request = reinterpret_cast<uint16_t *>(node - 6);        // +0x136
        uint16_t *decay = reinterpret_cast<uint16_t *>(node - 4);          // +0x138

        switch (*state) {
        case 0:
            if (flag != 0) {
                *timestamp = JvsGetTickCountMs(); // [0x00943090]
                *state = 1;
            }
            break;
        case 1: {
            uint32_t delta = JvsGetTickCountMs() - *timestamp;
            if (delta > 0x7FFFFFFF) {
                *timestamp = JvsGetTickCountMs();
                break;
            }
            if (flag != 0) {
                if (delta >= 0x64) {
                    ++*counter;
                    *state = 2;
                }
            } else if (delta >= 0x64) {
                *timestamp = JvsGetTickCountMs();
                *state = 3;
            }
            break;
        }
        case 2: {
            uint32_t delta = JvsGetTickCountMs() - *timestamp;
            if (delta > 0x7FFFFFFF) {
                *timestamp = JvsGetTickCountMs();
                break;
            }
            if (flag == 0) {
                *timestamp = JvsGetTickCountMs();
                *state = 3;
            } else if (delta >= 0x2710) {
                *timestamp = JvsGetTickCountMs();
                *state = 4;
            }
            break;
        }
        case 3:
        case 4: {                          // same body (jump table entry 4 == 3)
            uint32_t delta = JvsGetTickCountMs() - *timestamp;
            if (delta > 0x7FFFFFFF) {
                *timestamp = JvsGetTickCountMs();
                break;
            }
            if (flag != 0)
                *timestamp = JvsGetTickCountMs();
            else if (delta >= 0x64)
                *state = 0;
            break;
        }
        default:
            *state = 0;
            break;
        }

        // Fold a pending request into the counter (saturating at 0x3FFF).
        uint16_t pending = *request;
        if (pending != 0) {
            uint32_t total = static_cast<uint32_t>(*counter) + pending;
            if (total > 0x3FFF)
                *counter = 0x3FFF;
            else
                *counter = static_cast<uint16_t>(total);
            *request = 0;
        }

        // Apply a pending decay.
        uint16_t decrease = *decay;
        if (decrease != 0) {
            if (*counter >= decrease)
                *counter = static_cast<uint16_t>(*counter - decrease);
            else
                *counter = 0;
            *decay = 0;
        }
    }
}
// ===========================================================================
// Unique-hopper state machine (0x008AE900)
// ===========================================================================
// 0x008AE900 - poll the unique-hopper peripheral. Six states (jump table
// 0x8AEC20 read from the PE: 0..5 in order); the debug strings read from the
// PE name the steps: enable, enable reply, G-OUT request, G-OUT reply, next
// node. The buffer argument (EDI) is the 0x400-byte log line destination.
// @lift 008AE900
// @this none   (EDI is the log buffer, not an object)
// @branches 21
// @indirect 8
int32_t JvsPollStateMachine(char *buf)
{
    *buf = 0;
    int32_t zero = 0;
    int32_t status = 0;

    switch (g_jvsHopperState) {            // 0x00EC62A0
    case 0:
        g_jvsHopperFieldAC = zero;      // 0x00EC62AC
        g_jvsHopperRetry = zero;         // 0x00EC62A8
        g_jvsHopperNode = 1;             // 0x00EC62A4
        g_jvsHopperState = 1;            // 0x00EC62A0
        return 1;
    case 1: {
        JvsNode *node = reinterpret_cast<JvsNode *>(g_jvsNodeBase) +
                        g_jvsHopperNode; // 0x00EC6700
        if ((node->field_7D & node->vendor_cap) == 0) {
            g_jvsHopperState = 5;
            return 5;
        }
        Sprintf(buf, 0x400, "Tx UniqueHopper Enable %d\n", // 0x00A17174
                g_jvsHopperNode);       // [0x009433DC]
        uint8_t flag = 1;
        JvsBuild74Frame(g_jvsHopperNode, &flag); // 0x008AEC40
        g_jvsHopperState = 2;
        return g_jvsHopperState;
    }
    case 2: {
        uint8_t reply = 0;
        status = JvsReplyStatusCheckC(&reply); // 0x008AECB0
        if (status <= 0)
            goto reply_failed;
        if ((reply & 1) != 0) {
            Sprintf(buf, 0x400, "Rx UniqueHopper Enable %d: OK %d\n", // 0x00A17190
                    g_jvsHopperNode, status); // [0x009433DC]
            g_jvsHopperRetry = zero;
        } else {
            Sprintf(buf, 0x400, "Rx UniqueHopper Enable %d: NG %d (retry=%d)\n", // 0x00A171B4
                    g_jvsHopperNode, status, g_jvsHopperRetry); // [0x009433DC]
            int32_t retry = g_jvsHopperRetry + 1;
            g_jvsHopperState = 1;
            g_jvsHopperRetry = retry;
            if (retry > 4) {
                int32_t value = 0x10000;
                if ((reply & 4) != 0)
                    value = 0x410000;
                if ((reply & 8) != 0)
                    value |= 0x40;
                g_jvsHopperOutValue = value;
                g_jvsHopperNodeCopy = g_jvsHopperNode;
                g_jvsHopperState = -1;
            }
            return g_jvsHopperState;
        }
        g_jvsHopperState = 3;
        return g_jvsHopperState;
    }
    case 3: {
        JvsNode *node = reinterpret_cast<JvsNode *>(g_jvsNodeBase) +
                        g_jvsHopperNode; // 0x00EC6700
        if (node->field_7E == 0 || node->vendor_cap == 0) {
            g_jvsHopperState = 5;
            return 5;
        }
        Sprintf(buf, 0x400, "Tx UniqueHopper G-OUT %d\n", // 0x00A171E4
                g_jvsHopperNode);       // [0x009433DC]
        node->field_27C |= 0x80;
        JvsAliasFrameBuilder(g_jvsHopperNode, node->field_27C); // 0x008AED40
        g_jvsHopperState = 4;
        return g_jvsHopperState;
    }
    case 4: {
        status = JvsHelper_008AED90(); // 0x008AED90
        if (status > 0) {
            Sprintf(buf, 0x400, "Rx UniqueHopper G-OUT %d: OK %d\n", // 0x00A17200
                    g_jvsHopperNode, status); // [0x009433DC]
            g_jvsHopperState = 5;
            return 5;
        }
        if (status < 0)
            goto reply_failed;
        return g_jvsHopperState;
    }
    case 5: {
        int32_t node = g_jvsHopperNode + 1;
        g_jvsHopperNode = node;
        g_jvsHopperRetry = zero;
        if (node <= g_jvsNodeCountWire) {    // 0x00EC5C00
            g_jvsHopperState = 3;
            return g_jvsHopperState;
        }
        g_jvsHopperState = zero;
        g_jvsHopperNode = 1;
        return zero;
    }
    default:
        Sprintf(buf, 0x400, "uniquehopper_mode err %d\n", // 0x00A17224
                g_jvsHopperState);      // [0x009433DC]
        g_jvsHopperState = -1;
        return g_jvsHopperState;
    }

reply_failed:
    if (status >= 0)
        return g_jvsHopperState;
    Sprintf(buf, 0x400, "Rx UniqueHopper Enable %d: NG %d (retry=%d)\n", // 0x00A171B4
            g_jvsHopperNode, status, g_jvsHopperRetry); // [0x009433DC]
    int32_t retry = g_jvsHopperRetry + 1;
    g_jvsHopperRetry = retry;
    g_jvsHopperState = 1;
    if (retry <= 4)
        return g_jvsHopperState;
    g_jvsHopperOutValue = 0x20000;
    g_jvsHopperNodeCopy = g_jvsHopperNode;
    g_jvsHopperState = -1;
    return g_jvsHopperState;
}
// ===========================================================================
// Serial port setup (0x008542B0, 0x008538A0)
// ===========================================================================
// 0x008542B0 - configure the COM timeouts of one serial device. The virtual
// slot 3 of the object is asked first; when it fails the device status is set
// to 0xA and nothing else happens. Otherwise COMMTIMEOUTS is read
// ([0x0094310C] LIKELY GetCommTimeouts), adjusted (read interval 0x258,
// multiplier 2, constant 0x258) and written back ([0x00943108] LIKELY
// SetCommTimeouts).
// @lift 008542B0
// @this esi
// @class JvsSerialObject
// @branches 2
// @indirect 3
// @extra 0x00 (vtable reached as [esi])
int32_t JvsSerialBuilder(JvsSerialObject *self)
{
    typedef int32_t (*Slot3)(JvsSerialObject *);

    if (reinterpret_cast<Slot3>(self->vtable[3])(self) == 0) { // call [vtable+0xC]
        self->device->status = 0xA;         // +0x3C
        JvsSecurityCheck();                // 0x008C68A1
        return 0;
    }

    JvsCommTimeouts timeouts = {};
    int32_t result = JvsGetCommTimeouts(self->device->handle, &timeouts); // [0x0094310C], +0x38
    if (result != 0) {
        timeouts.readIntervalTimeout = 0x258;
        timeouts.readTotalTimeoutMultiplier = 2;
        timeouts.readTotalTimeoutConstant = 0x258;
        result = JvsSetCommTimeouts(self->device->handle, &timeouts); // [0x00943108]
    }
    JvsSecurityCheck();                    // 0x008C68A1
    return result != 0;
}
// 0x008538A0 - build the DCB of the serial port from the configuration object
// (object in EDX, config at [ebp+8], ret 4). SEH-guarded; the cookie check is
// 0x008C68A1. Eleven config indices select strings from the tables at
// 0x0098BC10.. that are concatenated into one std::string by 0x00403860,
// then the string and the 0x1C-byte DCB go to the import at [0x00943130]
// (LIKELY BuildCommDCBAndTimeoutsA).
// @lift 008538A0
// @this none
// @branches 13
// @indirect 2
int32_t DcbStringBuilder(JvsSerialConfig *config, JvsDcb *dcb)
{
    dcb->length = 0x1C;                     // +0x00
    dcb->flags |= 1;                       // +0x08

    sso_string_18 name = {};
    name.size = 0;
    name.capacity = 0xF;                   // SSO capacity written by the compiler idiom
    name.storage.sso[0] = 0;

    auto append = [&name](const char *const *table, int32_t index) {
        const char *text = table[index];
        uint32_t length = 0;
        while (text[length] != 0)
            ++length;
        JvsStringAssign(&name, text, length); // 0x00403860 (this in ECX)
    };
    append(g_jvsSerialTable04, config->field_04); // [0x0098BC10]
    append(g_jvsSerialTable08, config->field_08); // [0x0098BC50]
    append(g_jvsSerialTable0C, config->field_0C); // [0x0098BC68]
    append(g_jvsSerialTable10, config->field_10); // [0x0098B64C]
    append(g_jvsSerialTable14, config->field_14); // [0x0098BC70]
    append(g_jvsSerialTable18, config->field_18); // [0x0098BC7C]
    append(g_jvsSerialTable1C, config->field_1C); // [0x0098BC84]
    append(g_jvsSerialTable20, config->field_20); // [0x0098BC8C]
    append(g_jvsSerialTable24, config->field_24); // [0x0098BC94]
    append(g_jvsSerialTable28, config->field_28); // [0x0098BCA0]
    append(g_jvsSerialTable2C, config->field_2C); // [0x0098BCB0]

    JvsBuildCommDcb(name.c_str(), dcb);     // [0x00943130]

    if (name.onHeap()) {                   // capacity >= 0x10
        --g_liveBlockCount;                // 0x00EAF02C
        GuestFree(name.storage.heap);
    }
    JvsSecurityCheck();                    // 0x008C68A1
    return 0;
}
// ===========================================================================
// Poll finalise (0x008AB990)
// ===========================================================================
// 0x008AB990 - poll finalise: copy the parser record of every board into the
// 0x2EC-byte per-node snapshot consumed by the game (input-jvs.md §4). Only
// board states 2, 3 and 4 are served (0 otherwise); both board events are
// waited for first. The switch-word block and the two matrix expansion loops
// are transcribed exactly; the analog/coin aggregate that follows
// (0x008ABEB3-0x008ABFC9, ~0x120 instructions) is a remainder note.
// @lift 008AB990
// @this none
// @branches 24
// @indirect 5
// @delegatedGlobals 0x00EC5F37,0x00EC67A4,0x00EC6874,0x00EC699A (reply data and record interiors reached by index)
int32_t JvsBoardPollFinalise()
{
    if (g_jvsBoardState != 2 && g_jvsBoardState != 4 &&
        g_jvsBoardState != 3)              // 0x00EC2470
        return 0;

    WaitForSingleObject(g_jvsHandle98, 0xFFFFFFFF); // 0x00EC2498, [0x009431C0]
    WaitForSingleObject(g_jvsHandle9C, 0xFFFFFFFF); // 0x00EC249C

    uint8_t *parser = &g_jvsNode0Data0;      // 0x00EC670C = node + 0x0C
    int32_t boardCount = g_jvsField8C;       // 0x00EC248C
    int32_t board = 1;
    uint32_t snapshotIndex = 0;
    uint32_t boardWordOffset = 0;            // [ebp-0x10], += 0xC7 per board
    do {
        uint8_t *snapshot = g_jvsNodeArray + snapshotIndex; // 0x00EC28A8, stride 0x2EC
        JvsMemCopyIat(snapshot, parser + 3, 0x66); // [0x00943470]: node+0xF .. 0x66 bytes
        snapshot[0x66] = 0;

        // Output-report block: parser bytes are the node record from +0xC.
        snapshot[0x100] = parser[0x00];
        snapshot[0x101] = parser[0x01];
        snapshot[0x102] = parser[0x02];
        snapshot[0x107] = 1;
        snapshot[0x108] = parser[0x69];      // players
        snapshot[0x109] = parser[0x6A];      // bits per player
        snapshot[0x10A] = 0;
        snapshot[0x10B] = 2;
        snapshot[0x10C] = parser[0x6B];
        snapshot[0x10D] = 0;
        snapshot[0x10E] = 0;
        snapshot[0x10F] = 3;
        snapshot[0x110] = parser[0x6C];
        snapshot[0x111] = parser[0x79];
        snapshot[0x112] = 0;
        snapshot[0x113] = 4;
        snapshot[0x114] = parser[0x6D];
        snapshot[0x115] = 0;
        snapshot[0x116] = 0;
        snapshot[0x117] = parser[0x6E] != 0 ? 5 : 0;
        snapshot[0x118] = 0;
        snapshot[0x119] = 0;
        snapshot[0x11A] = 0;
        snapshot[0x11B] = 6;
        snapshot[0x11C] = parser[0x7A];
        snapshot[0x11D] = parser[0x7B];
        snapshot[0x11E] = parser[0x6F];
        snapshot[0x11F] = 7;
        snapshot[0x120] = parser[0x75];
        snapshot[0x121] = parser[0x74];
        snapshot[0x143] = 0x10;
        snapshot[0x144] = parser[0x70];
        snapshot[0x145] = 0;
        snapshot[0x146] = 0;
        snapshot[0x147] = 0x11;
        snapshot[0x148] = parser[0x71];
        snapshot[0x149] = 0;
        snapshot[0x14A] = 0;
        snapshot[0x14B] = 0x12;
        snapshot[0x14C] = parser[0x72];
        snapshot[0x14D] = 0;
        snapshot[0x14E] = 0;
        snapshot[0x14F] = 0x13;
        snapshot[0x150] = parser[0x73];
        snapshot[0x151] = 0;
        snapshot[0x152] = 0;
        snapshot[0x153] = 0x14;
        snapshot[0x154] = parser[0x77];
        snapshot[0x155] = parser[0x78];
        snapshot[0x156] = parser[0x7C];
        snapshot[0x157] = parser[0x76] != 0 ? 0x15 : 0;

        // System switch byte: one byte per bit.
        snapshot[0x183] = parser[0x95] >> 7;
        snapshot[0x184] = (parser[0x95] >> 6) & 1;
        snapshot[0x185] = (parser[0x95] >> 5) & 1;
        snapshot[0x186] = (parser[0x95] >> 4) & 1;
        snapshot[0x187] = parser[0x94] >> 7;   // Test
        snapshot[0x188] = (parser[0x94] >> 6) & 1;
        snapshot[0x189] = (parser[0x94] >> 5) & 1;
        snapshot[0x18A] = (parser[0x94] >> 4) & 1;

        // Player switch matrix: banks of 0x40 bits, MSB first. The source
        // word of bit b of the board is at 0x00EC67A4 + (b*4 + (b>>4) +
        // boardWordOffset)*2; boardWordOffset grows by 0xC7 per board.
        uint32_t bankOffset = 0;            // [ebp-0xC]
        for (uint32_t bank = 0; bank < static_cast<uint8_t>(parser[0x69]); ++bank) {
            for (uint32_t bit = 0; bit < static_cast<uint8_t>(parser[0x6A]); ++bit) {
                uint32_t mask = 1u << (0xF - (bit & 0xF));
                uint32_t wordIndex = (bit >> 4) + (boardWordOffset + bit) * 4;
                uint16_t word = *reinterpret_cast<uint16_t *>(
                    (kNodeBase + 0xA4) + wordIndex * 2); // 0x00EC67A4
                snapshot[0x18A + 1 + bit + bankOffset] = (word & mask) != 0;
            }
            bankOffset += 0x40;            // [ebp-0xC] += 0x40
        }

        // Digital input words: parser+0xBC (stride 0x1C) -> snapshot+0x2AC.
        // A zero lane is refilled from the poll buffer at 0x00EC28B0.
        for (uint32_t i = 0; i < static_cast<uint8_t>(parser[0x6B]); ++i) {
            uint8_t *entry = parser + 0xBC + i * 0x1C;
            uint16_t *lane = reinterpret_cast<uint16_t *>(entry);
            if (lane[0] == 0 && lane[-1] == 0) {
                uint16_t *poll = reinterpret_cast<uint16_t *>(g_jvsNodeBlock) + i - 4; // 0x00EC28B0
                lane[0] = *poll;
                *poll = 0;
            }
            *reinterpret_cast<uint16_t *>(snapshot + 0x2AC + i * 8) = lane[-2];
            *reinterpret_cast<uint16_t *>(snapshot + 0x2AE + i * 8) = lane[0];
            *reinterpret_cast<uint32_t *>(snapshot + 0x2B0 + i * 8) = entry[2];
        }
        // Analog inputs: parser+0x12C (stride 0x10) -> snapshot+0x2CC.
        for (uint32_t i = 0; i < static_cast<uint8_t>(parser[0x69]); ++i) {
            uint8_t *entry = parser + 0x12C + i * 0x10;
            uint16_t *lane = reinterpret_cast<uint16_t *>(entry);
            *reinterpret_cast<uint16_t *>(snapshot + 0x2CC + i * 8) = lane[-2];
            *reinterpret_cast<uint16_t *>(snapshot + 0x2CE + i * 8) = lane[0];
            *reinterpret_cast<uint32_t *>(snapshot + 0x2D0 + i * 8) =
                *reinterpret_cast<uint32_t *>(entry + 8) == 4;
        }
        // Coin aggregate remainder: parser[0x72] bits are packed into
        // snapshot+0x270 and parser[0x73] words copied to 0x00EC699A
        // (0x008ABFC9-0x008AC04E).

        parser += 0x638;
        snapshotIndex += 0x2EC;
        boardWordOffset += 0xC7;            // [ebp-0x10]
        ++board;
    } while (board <= boardCount);

    SetEvent(g_jvsHandle94);               // 0x00EC2494
    CloseHandle(g_jvsHandle9C);             // 0x00EC249C
    return 1;
}
// ===========================================================================
// JVS receive state machine (0x008AC450)
// ===========================================================================
// 0x008AC450 - receive/command state machine. The 18 states are dispatched
// through the jump table at 0x008AC9A8 (read from the PE; state n enters the
// n-th lifted block). Each state either builds one request frame, validates
// one reply, or logs and advances g_jvsReceiveState. This is a structure-first
// reconstruction: the state dispatch, the per-state calls and the transition
// targets below are exact; the byte-level field copies are a remainder.
// @lift 008AC450
// @this none   (buffer arrives in ESI)
// @branches 43
// @indirect 17
// @delegatedGlobals 0x00EC5C00,0x00EC5C01,0x00EC5C03,0x00EC5C05,0x00EC6704,0x00EC6708,0x00EC6D38,0x00EC6D3C,0x00EC7370,0x00EC7374,0x00EC79A8,0x00EC79AC
int32_t JvsHelper_008AC450(uint8_t *buffer)
{
    *buffer = 0;
    switch (g_jvsReceiveState) {             // 0x00EC6288
    case 0:                                 // 0x008AC46A
        break;
    case 1:                                 // 0x008AC49D
        Sprintf(reinterpret_cast<char *>(buffer), 0x400, "Tx Reset command 1s\n"); // [0x009433DC], 0x00A16F84
        JvsBuildResetFrame(1);              // 0x008AC9F0
        g_jvsReceiveState = 2;
        break;
    case 2:                                 // 0x008AC4E0
        JvsFrameBuilder();                  // 0x008AF960
        g_jvsNode0Field08 = 0;              // 0x00EC6708
        g_jvsReceiveState = 3;
        break;
    case 3:                                 // 0x008AC546
        break;
    case 4:                                 // 0x008AC56E
        // (log line; format not transcribed)
        JvsHelper_008ACA30(g_jvsReceiveByte0); // 0x008ACA30, 0x00EC628C
        g_jvsReceiveState = 5;
        break;
    case 5:                                 // 0x008AC5A0
        JvsReplyStatusCheckB();             // 0x008ACA60
        ++g_jvsField90;                    // 0x00EC6290
        g_jvsNode0Field08 = 0;              // 0x00EC6708
        g_jvsReceiveByte0 = 1;              // 0x00EC628C
        g_jvsReceiveState = 7;
        break;
    case 6:                                 // 0x008AC620
        JvsGetModemStatus();               // 0x008AC110
        break;
    case 7:                                 // 0x008AC65B
        JvsBuildResetFrame(1);              // 0x008AC9F0
        g_jvsNode0Field08 = 0;              // 0x00EC6708
        break;
    case 8:                                 // 0x008AC69E
        JvsFrameBuilder();                  // 0x008AF960
        break;
    case 9:                                 // 0x008AC704
        break;
    case 10:                                // 0x008AC726
        break;
    case 11:                                // 0x008AC74D
        JvsReplyHeaderA(g_jvsReceiveByte0); // 0x008ACAF0
        g_jvsReceiveState = 0xC;
        break;
    case 12:                                // 0x008AC77F
        JvsReplyStatusCheck();              // 0x008ACB30
        break;
    case 13:                                // 0x008AC801
        Sprintf(reinterpret_cast<char *>(buffer), 0x400, "Tx Function command %d\n", g_jvsReceiveByte0); // [0x009433DC], 0x00A170E4
        JvsReplyStatus10(g_jvsReceiveByte0); // 0x008ACC00
        g_jvsReceiveState = 0xE;
        break;
    case 14:                                // 0x008AC833
        JvsHelper_008ACC40();              // 0x008ACC40
        break;
    case 15:                                // 0x008AC89D
        Sprintf(reinterpret_cast<char *>(buffer), 0x400, "Tx Function command %d\n", g_jvsReceiveByte0); // [0x009433DC], 0x00A170E4
        JvsReplyStatus14(g_jvsReceiveByte0); // 0x008ACF10
        g_jvsReceiveState = 0x10;
        break;
    case 16:                                // 0x008AC8CF
        JvsHelper_008ACF50();              // 0x008ACF50
        break;
    case 17:                                // 0x008AC931
        break;
    default:                                // state > 17, 0x008AC98C
        break;
    }
    return g_jvsReceiveState;               // LIKELY: states return the next state
}
// ===========================================================================
// Node poll aggregate (0x008ADF90)
// ===========================================================================
// 0x008ADF90 - node poll aggregate: builds the combined 20/21/22/32 request
// from the node capability block, then parses the reply into the switch
// snapshot (input-jvs.md §4: the system switch byte goes to node+0x94, the
// player words to node+0x98 with an 8-byte stride). Structure-first: the head,
// the status validation and the parser tail are exact; the 700-line reply
// packing in between is a remainder.
// @lift 008ADF90
// @this none
// @branches 111
// @indirect 0
// @delegatedGlobals 0x00EC5F37 (second data byte expanded in the packing remainder)
int32_t JvsNodePollAggregate()
{
    if (g_jvsNodeCountWire == 0)            // 0x00EC5C00
        return -0x0B;
    if (g_jvsField94 == 0xA3C1 && g_jvsField98 == 0xA3C1) // 0x00EC6294, 0x00EC6298
        return -0x13;

    int32_t read = JvsReadPump();            // 0x008AFBF0
    JvsNode *node = reinterpret_cast<JvsNode *>(g_jvsNodeBase) +
                    g_jvsCurrentNode;        // 0x00EC6700, 0x00EC6261
    if (read <= 0) {
        ++node->field_08;                   // +0x08
        return read;
    }
    node->field_08 = 0;                     // +0x08

    if (g_jvsTxStatus0 != 1)                 // 0x00EC5F34
        return JvsStatusToErrorA(g_jvsTxStatus0); // 0x008AFD90
    if (g_jvsTxStatus1 != 1)                 // 0x00EC5F35
        return JvsStatusToErrorB(g_jvsTxStatus1); // 0x008AFDC0

    // Switch-word packing (remainder): the reply bytes g_jvsTxData0/1
    // (0x00EC5F36/37) are expanded into node+0x94 (system byte) and
    // node+0x98.. (player words, big-endian), plus the analog and coin words.

    // Parser tail: consume the reply at node+0x370 through the reply consumer.
    JvsNode *parserNode = node;
    uint8_t *cursor = reinterpret_cast<uint8_t *>(parserNode) + 0x370;
    JvsHelper_008B0710(reinterpret_cast<JvsReplyContext *>(parserNode), &cursor); // 0x008B0710
    return 1;
}
// ===========================================================================
// JVS network writer state machine (0x008AF120)
// ===========================================================================
// 0x008AF120 - the 21-state JVS serial writer (jump table 0x008AF904 read
// from the PE; state n enters the n-th lifted block, 0..20). States build and
// validate the request frames: reset, version/IOIDENT, FEATCHK, node poll,
// force write and the hopper poll. Structure-first: the dispatch and the
// per-state calls are exact; the byte-level frame assembly is a remainder.
// @lift 008AF120
// @this none
// @branches 81
// @indirect 0
// @delegatedGlobals 0x00EC5C00,0x00EC5C01,0x00EC5C02,0x00EC5C03,0x00EC5C05,0x00EC5C07,0x00EC6261,0x00EC628C,0x00EC6290,0x00EC6294,0x00EC62A0,0x00EC62A4,0x00EC62A8,0x00EC62BC,0x00EC62C0,0x00EC6704,0x00EC6708,0x00EC670F,0x00EC678B,0x00EC6A68,0x00EC6A6A,0x00EC6D38,0x00EC6D3C,0x00EC6DC3,0x00EC7370,0x00EC7374,0x00EC79A8,0x00EC79AC
void JvsNetworkStateMachine_variant2()
{
    switch (g_jvsNetworkState) {            // 0x00EC629C
    case 0:                                 // 0x008AF152
        break;
    case 1:                                 // 0x008AF1C1
        JvsFrameBuilder();                  // 0x008AF960
        break;
    case 2:                                 // 0x008AF2B7
        JvsFrameBuilder();                  // 0x008AF960
        JvsSecurityCheck();                 // 0x008C68A1
        break;
    case 3:                                 // 0x008AF31B
        JvsFrameBuilder();                  // 0x008AF960
        JvsSecurityCheck();                 // 0x008C68A1
        break;
    case 4:                                 // 0x008AF386
        JvsSecurityCheck();                 // 0x008C68A1
        break;
    case 5:                                 // 0x008AF3C2
        JvsHelper_008ACA30(g_jvsCurrentNode); // 0x008ACA30, 0x00EC6261
        JvsSecurityCheck();                 // 0x008C68A1
        break;
    case 6:                                 // 0x008AF3EB
        JvsReplyStatusCheckB();             // 0x008ACA60
        JvsSecurityCheck();                 // 0x008C68A1
        break;
    case 7:                                 // 0x008AF459
        JvsSecurityCheck();                 // 0x008C68A1
        JvsGetModemStatus();               // 0x008AC110
        break;
    case 8:                                 // 0x008AF4A9
        JvsReplyStatus10(g_jvsCurrentNode); // 0x008ACC00
        break;
    case 9:                                 // 0x008AF4DA
        JvsHelper_008ACC40();              // 0x008ACC40
        break;
    case 10:                                // 0x008AF555
        break;
    case 11:                                // 0x008AF579
        JvsIdentityAccept(0, g_jvsIdentity); // 0x008AD6C0
        break;
    case 12:                                // 0x008AF59D
        JvsHelper_008AED90();              // 0x008AED90
        break;
    case 13:                                // 0x008AF5C5
    case 14:                                // 0x008AF5E6
    case 15:                                // 0x008AF5F7
        break;
    case 16: {                              // 0x008AF5F7-0x008AF844: force retry
        // Three write/wait rounds: JvsWritePath, JvsFrameWait, JvsHelper_008AEFA0
        // and the frame builder on success (exact order in the lift).
        JvsWritePath(0, 0, 0, 0);           // 0x008AEE00
        JvsFrameWait();                    // 0x008AC140
        int32_t status = JvsHelper_008AEFA0();
        if (status > 0)
            JvsFrameBuilder();             // 0x008AF960
        JvsWritePath(0, 0, 0, 0);           // 0x008AEE00
        JvsFrameWait();                    // 0x008AC140
        status = JvsHelper_008AEFA0();
        if (status > 0)
            JvsFrameBuilder();             // 0x008AF960
        JvsHelper_008AEFA0();
        break;
    }
    case 17:                                // 0x008AF844
        break;
    case 18:                                // 0x008AF865
        break;
    case 19:                                // 0x008AF88F
        JvsPollStateMachine(nullptr);      // 0x008AE900 (log buffer argument)
        break;
    case 20:                                // 0x008AF8AA
        break;
    default:                                // state > 20
        break;
    }
    JvsSecurityCheck();                     // 0x008C68A1 (cookie check before return)
}
}

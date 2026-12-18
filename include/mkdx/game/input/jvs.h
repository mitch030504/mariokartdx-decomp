// ---------------------------------------------------------------------------
// jvs.h - JVS (Namco NA-JV) board: serial framing, node polling, state machine
//
// The guest talks JVS on COM3 (input-jvs.md). The globals below are the board's
// file-scope state; only the ones named by the reconstructed functions are
// declared. Aggregate objects are declared at their base address and the
// interior addresses are listed as delegated globals where a function only
// reaches them with an index.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/game/input/common.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// Board state (0x00EC2470 block, initialised by 0x008AB470)
// ---------------------------------------------------------------------------
extern int32_t g_jvsBoardState;      // 0x00EC2470  state index (jump table 0x5F7098)
extern int32_t g_jvsNodeCount;       // 0x00EC2474  = 4
extern int32_t g_jvsField78;         // 0x00EC2478  = 1
extern int32_t g_jvsField7C;         // 0x00EC247C
extern int32_t g_jvsField80;         // 0x00EC2480
extern int32_t g_jvsField84;         // 0x00EC2484
extern uint8_t g_jvsFlag88;          // 0x00EC2488
extern int32_t g_jvsField8C;         // 0x00EC248C
extern uint32_t g_jvsHandle90;       // 0x00EC2490  Win32 handle
extern uint32_t g_jvsHandle94;       // 0x00EC2494  Win32 handle
extern uint32_t g_jvsHandle98;       // 0x00EC2498  Win32 handle
extern uint32_t g_jvsHandle9C;       // 0x00EC249C  Win32 handle
extern uint8_t g_jvsFlagA0;          // 0x00EC24A0
extern int32_t g_jvsNodeCapacity;    // 0x00EC28A4  = 4
extern uint8_t *g_jvsNodeArray;      // 0x00EC28A8  base of 4 * 0x2EC bytes
extern int32_t g_jvsNodeCount2;      // 0x00EC28AC  = 4
extern uint8_t *g_jvsNodeBlock;      // 0x00EC28B0  base of 4 * 0x48 bytes

// ---------------------------------------------------------------------------
// Serial port and JVS frame state
// ---------------------------------------------------------------------------
extern uint32_t g_jvsPortHandle;     // 0x00EC5BE0  COM3 handle
extern uint8_t g_jvsNodeCountWire;   // 0x00EC5C00  nodes present in this poll
extern uint8_t g_jvsTxBuffer[];      // 0x00EC5C01  E0 ... frame start
extern uint8_t g_jvsTxDest;           // 0x00EC5C02
extern uint8_t g_jvsTxSize;           // 0x00EC5C03
extern uint8_t g_jvsTxByte5;          // 0x00EC5C05
extern uint8_t g_jvsTxByte6;          // 0x00EC5C06
extern uint8_t g_jvsTxStatus0;       // 0x00EC5F34  reply status byte 0
extern uint8_t g_jvsTxStatus1;       // 0x00EC5F35  reply status byte 1
extern uint8_t g_jvsTxData0;         // 0x00EC5F36
extern uint8_t g_jvsTxData1;         // 0x00EC5F37
extern uint8_t g_jvsTxData2;         // 0x00EC5F38
extern uint8_t g_jvsTxData3;         // 0x00EC5F39
extern uint8_t g_jvsTxData4;         // 0x00EC5F3A
extern uint8_t g_jvsCurrentNode;     // 0x00EC6261  active node index (0x638 stride)
extern int32_t g_jvsEscapeCount;     // 0x00EC6278
extern int32_t g_jvsEscapeOut;       // 0x00EC627C
extern uint8_t g_jvsEscapedFrame;    // 0x00EC5D11
extern uint8_t g_jvsNodeBase[];      // 0x00EC6700  per-node records, stride 0x638
extern uint32_t g_jvsNode0Field04;   // 0x00EC6704
extern uint32_t g_jvsNode0Field08;   // 0x00EC6708
extern uint8_t g_jvsNode0Data0;      // 0x00EC670C (0x0D/0x0E are reached by index)
extern uint8_t g_jvsNode0Flag8E;     // 0x00EC678E
extern int32_t g_jvsLastError;       // 0x00EC62CC
extern int32_t g_jvsNetworkState;         // 0x00EC629C  poll in progress (0x008AF080)
extern int32_t g_jvsReceiveState;     // 0x00EC6288  receive state machine index (0..17)
extern uint8_t g_jvsReceiveByte0;     // 0x00EC628C  node byte of the current receive
extern int32_t g_jvsField90;          // 0x00EC6290
extern int32_t g_jvsField94;          // 0x00EC6294  poll stall counter (0xA3C1 = stalled)
extern int32_t g_jvsField98;          // 0x00EC6298  poll stall counter (0xA3C1 = stalled)

// Node 1 capability byte 0x8B (0x00EC6D38 + 0x8B): gates the identity force
// command (0x008AB550) and the poll state (0x005F6FF0). Role LIKELY.
extern uint8_t g_jvsNode1Cap8B;      // 0x00EC6DC3

// Identity handshake fields (0x008AD6C0), viewed from node 0.
extern uint8_t g_jvsIdentityLatch;   // 0x00EC670F  IOIDENT string latch (100 chars + NUL)
extern uint8_t g_jvsNode0MakerOk;    // 0x00EC6789  node[0] + 0x89 maker accepted
extern uint32_t g_jvsNode0Magic;     // 0x00EC6A64  node[0] + 0x364 (0x615A accepted)
extern uint8_t g_jvsNodeAgingBase;   // 0x00EC6E74  node[1] + 0x13C aging cursor

// Poll bookkeeping written by 0x005F6FF0. Roles LIKELY.
extern uint16_t g_jvsPollCounter;    // 0x00EC70A0  set to 0x258 after a poll
extern int32_t g_jvsPollState;       // 0x00EC70A4  set to 4 on a node-1 event

// Unique-hopper state machine (0x008AE900). The names come from the debug
// strings it formats ("Tx UniqueHopper Enable", "Rx UniqueHopper G-OUT", ...).
extern int32_t g_jvsHopperState;     // 0x00EC62A0  0..5, -1 on error
extern int32_t g_jvsHopperNode;      // 0x00EC62A4  node being polled
extern int32_t g_jvsHopperRetry;     // 0x00EC62A8  retry counter
extern int32_t g_jvsHopperFieldAC;   // 0x00EC62AC
extern int32_t g_jvsHopperOutValue;  // 0x00EC62BC  last G-OUT value
extern int32_t g_jvsHopperNodeCopy;  // 0x00EC62C0  node of the last G-OUT

// Serial-open flag byte at board +0x31 (0x008AB880 passes its address to
// 0x008AC1B0). Role LIKELY.
extern uint8_t g_jvsPortOpened;      // 0x00EC24A1

// Handle closed by the board task exit path (0x008AB7A0).
extern uint32_t g_jvsHandleEAFB10;   // 0x00EAFB10

// Identity string passed to 0x008AD6C0 by 0x008AB550.
extern const char g_jvsIdentity[];  // [0x00A16EA8] identity string

// Time/sleep constants used by the frame wait (0x008AC140).
extern const double g_jvsTimeDivisor; // 0x00A176B8
extern const double g_jvsTimeScale;   // 0x00A176B0

// ---------------------------------------------------------------------------
// Aggregate views used by the reconstructed board and node functions
// ---------------------------------------------------------------------------

// One 8-byte entry of the 12-entry limit table at 0x00948680 (input-jvs.md §4:
// "clamped once at start-up by the 12-entry limit table"). The entry is passed
// to 0x008AD1E0; the field roles are LIKELY.
struct JvsConfigEntry {
    uint8_t type;        // +0x00  tested for zero before the entry is used
    uint8_t value;       // +0x01  first argument of 0x008AD1E0
    uint8_t pad_02[2];   // +0x02
    uint32_t param;      // +0x04  second argument (in EDX) of 0x008AD1E0
};

// 12-entry limit table of 0x008AB5D0 (input-jvs.md §4).
extern JvsConfigEntry g_jvsLimitTable[12]; // 0x00948680

// ---------------------------------------------------------------------------
// Frame parser and receive state (0x008AFA40 / 0x008AFBF0)
// ---------------------------------------------------------------------------
extern int32_t g_jvsParserTick;       // 0x00EC6268  bytes fed to the parser
extern int32_t g_jvsParserState;      // 0x00EC6270  0 idle, 1 dest, 2 size, 3 body/checksum
extern int32_t g_jvsParserRemaining;  // 0x00EC6274  bytes left in the frame
extern uint8_t g_jvsParserLast;       // 0x00EC6275  previous unescaped byte
extern int32_t g_jvsParserWrite;      // 0x00EC6280  assembly write index
extern int32_t g_jvsParserRaw;        // 0x00EC6284  raw write index
extern uint8_t g_jvsParserAssembly;   // 0x00EC5F31  assembly buffer, E0 at +0
extern uint8_t g_jvsRxDest;           // 0x00EC5F32  assembled dest byte
extern uint8_t g_jvsRxSize;           // 0x00EC5F33  assembled size byte
extern int32_t g_jvsParserValid;      // 0x00EC626C  valid frames parsed
extern int32_t g_jvsParserElapsed;    // 0x00EC6264  resync timestamp delta (ms)
extern uint8_t g_jvsRawMirror;        // 0x00EC6041  raw mirror of the assembly
extern int32_t g_jvsRxStateD0;        // 0x00EC62D0
extern int32_t g_jvsReadError;        // 0x00EC62D4  GetLastError of the last read
extern int32_t g_jvsRxOverrun;        // 0x00EC62D8  bytes accumulated in the rx buffer
extern uint8_t g_jvsRxBuffer;         // 0x00EC62DC  rx assembly buffer (0x400 bytes)
extern uint64_t g_jvsPerfBase;        // 0x00EABB88  performance-counter base
extern uint64_t g_jvsPerfFreq;        // 0x00EABB90  performance-counter frequency
extern double g_jvsPerfScale;         // 0x00A176C0  counter-to-ms scale

// Per-node handle blocks at 0x00EC6A70 (stride 0x638; the same base as
// JvsNode + 0x370). Only the two handles released by 0x008B0570 are named.
struct JvsNodeHandleBlock {
    uint8_t pad_000[0x10C];        // +0x000
    uint32_t comm_handle;         // +0x10C
    uint8_t pad_110[0x21C - 0x110]; // +0x110
    uint32_t thread_handle;       // +0x21C
};
extern uint8_t g_jvsHandleTable[]; // 0x00EC6A70

// Serial port object used by 0x008542B0: a vtable at +0x00 and a device
// object at +0x04 whose handle is at +0x38.
struct JvsSerialDevice {
    uint8_t pad_000[0x38];       // +0x00
    uint32_t handle;            // +0x38
    int32_t status;             // +0x3C
};
struct JvsSerialObject {
    void **vtable;              // +0x00
    JvsSerialDevice *device;    // +0x04
};

// Serial configuration object read by 0x008538A0 ([ebp+8]). Each field is an
// index into one of the string tables at 0x0098BC10..; roles LIKELY.
struct JvsSerialConfig {
    uint8_t pad_00[4];          // +0x00
    int32_t field_04;          // +0x04
    int32_t field_08;          // +0x08
    int32_t field_0C;          // +0x0C
    int32_t field_10;          // +0x10
    int32_t field_14;          // +0x14
    int32_t field_18;          // +0x18
    int32_t field_1C;          // +0x1C
    int32_t field_20;          // +0x20
    int32_t field_24;          // +0x24
    int32_t field_28;          // +0x28
    int32_t field_2C;          // +0x2C
};

// Reply-consumer context of 0x008B0710 (base of a per-node block).
struct JvsReplyContext {
    uint8_t field_00;             // +0x00  flags (& 1, & 2)
    uint8_t field_01;             // +0x01  reply state
    uint8_t pad_02[0x110 - 0x02];  // +0x02
    uint8_t field_110;            // +0x110
    uint8_t pad_111[0x114 - 0x111]; // +0x111
    uint8_t input_buffer;         // +0x114
    uint8_t pad_115[0x220 - 0x115]; // +0x115
    uint8_t field_220;            // +0x220
    uint8_t field_221;            // +0x221
};

// The 0x00EC2470 board block as a struct. Every member has the same byte
// offset as the flat g_jvs* global of that address; the two views are used
// depending on whether the function receives the block as a pointer.
struct JvsBoard {
    int32_t state;              // +0x00
    int32_t node_count;         // +0x04
    int32_t field_08;           // +0x08  identify loop bound (init 1)
    int32_t field_0C;           // +0x0C  capability entry count
    JvsConfigEntry *entries;    // +0x10  capability entry array (stride 8)
    int32_t retry_count;        // +0x14
    uint8_t flag_18;            // +0x18  error/identity flag
    uint8_t pad_19[3];           // +0x19
    int32_t field_1C;           // +0x1C  last poll status
    uint32_t thread_handle;     // +0x20
    uint32_t stop_event;       // +0x24
    uint32_t ident_event;      // +0x28
    uint32_t wait_event;       // +0x2C
    uint8_t stop_flag;         // +0x30
    uint8_t rx_buffer;         // +0x31  serial receive buffer (0x400 bytes)
};

// One per-node JVS record at 0x00EC6700, stride 0x638. Only the fields the
// reconstructed functions touch are named; a field whose role is not proven
// keeps a descriptive name.
struct JvsNode {
    uint32_t field_00;         // +0x00  status/state word (byte 0 = reply status 0)
    uint32_t field_04;         // +0x04  identity/valid flag
    uint32_t field_08;         // +0x08  poll request flag / reply size
    uint8_t pad_0C[0x69 - 0x0C]; // +0x0C
    uint8_t players;           // +0x69  switch players
    uint8_t bits;              // +0x6A  switch bits per player
    uint8_t pad_6B[0x7D - 0x6B]; // +0x6B
    uint8_t field_7D;          // +0x7D  output count limit (LIKELY)
    uint8_t field_7E;          // +0x7E  hopper output enable (LIKELY)
    uint8_t pad_7F[0x83 - 0x7F]; // +0x7F
    uint8_t cap_83;            // +0x83  capability bytes from FEATCHK
    uint8_t pad_84[0x89 - 0x84];
    uint8_t maker_ok;          // +0x89  identity maker accepted
    uint8_t cap_8A;            // +0x8A
    uint8_t cap_8B;            // +0x8B
    uint8_t cap_8C;            // +0x8C
    uint8_t pad_8D;
    uint8_t vendor_cap;        // +0x8E  vendor command capability
    uint8_t pad_8F[0x94 - 0x8F];
    uint8_t sys_switch;        // +0x94  system switch byte (Test = bit 7)
    uint8_t sys_switch2;       // +0x95
    uint8_t pad_96[0x9D - 0x96];
    uint8_t field_9D;          // +0x9D
    uint8_t field_9E;          // +0x9E
    uint8_t field_9F;          // +0x9F
    uint8_t pad_A0[0x27C - 0xA0]; // +0xA0  parser data and board payload
    uint8_t field_27C;        // +0x27C  hopper G-OUT handshake byte
    uint8_t pad_27D[0x368 - 0x27D]; // +0x27D
    uint16_t field_368;        // +0x368  last force value written (sub 2 / 0x14)
    uint8_t field_36A;         // +0x36A  trailer capability (force 0x80 trailer)
    uint8_t field_36B;         // +0x36B  trailer value
    uint8_t pad_36C[0x370 - 0x36C]; // +0x36C
    uint8_t output_block;      // +0x370  output command buffer
    uint8_t pad_371[0x638 - 0x371]; // +0x371
};

// ---------------------------------------------------------------------------
// Imports (IAT slots), declared as plain functions
// ---------------------------------------------------------------------------
int32_t ReadSystemTime(uint64_t *out);   // [0x0094318C]
void JvsPerfCounter(uint64_t *out);      // [0x00943190]  performance counter
void Sleep0(uint32_t milliseconds);      // [0x009431C4]
uint32_t SetEvent(uint32_t handle);      // [0x00943140]
uint32_t WaitForSingleObject(uint32_t handle, uint32_t ms); // [0x009431C0]
uint32_t CloseHandle(uint32_t handle);   // [0x009431A4]
uintptr_t JvsBeginThreadEx(void *security, uint32_t stackSize, void *start,
                           void *arg, uint32_t flags, uint32_t *threadId); // [0x00943188]
uint32_t JvsCreateEvent3(void *attr, int32_t manual, int32_t initial); // [0x00943184] (3 args in the lift)
uint32_t JvsCreateEvent4(void *attr, int32_t manual, int32_t initial, void *name); // [0x0094312C]
uint32_t JvsGetTickCountMs();        // [0x00943090]  elapsed-time source (role LIKELY)
uint32_t JvsPortSetTimeout2(uint32_t handle); // [0x00943180] role LIKELY
void JvsNodeCapabilityEntry(uint32_t value, uint32_t param); // 0x008AD1E0 (fastcall: param in EDX)
void JvsNodeAssignAddress(int32_t node); // 0x008AD810
int32_t JvsSerialOpen(void *flag);    // 0x008AC1B0  opens COM3, sets 115200 8N1
int32_t DoubleToInt_008F1A20(double value); // 0x008F1A20 (x87 fistp helper)
void JvsMemCpy(void *dst, const void *src, uint32_t n); // 0x008C6E50
void JvsInputCommand(uint32_t value, void *buffer); // 0x008B04D0 (args in EAX/ESI)
void JvsReplyBufferInit(void *buffer); // 0x008B02B0 (pointer in ESI)
void JvsReplyBytePush(uint8_t value);  // 0x008B0390 (ESI = buffer)
int Sprintf(char *buf, uint32_t size, const char *format, ...); // [0x009433DC]
void JvsHelper_008ACA30(uint8_t value); // 0x008ACA30
void JvsHelper_008ACC40();            // 0x008ACC40
void JvsHelper_008ACF50();            // 0x008ACF50
void JvsMemCopyIat(void *dst, const void *src, uint32_t n); // [0x00943470]
uint32_t JvsGetCommTimeouts(uint32_t handle, void *timeouts); // [0x0094310C]
uint32_t JvsSetCommTimeouts(uint32_t handle, void *timeouts); // [0x00943108]
uint32_t JvsBuildCommDcb(const char *name, void *dcb); // [0x00943130]
void JvsStringAssign(void *self, const char *text, uint32_t length); // 0x00403860 (this in ECX)

// COMMTIMEOUTS (5 dwords).
struct JvsCommTimeouts {
    uint32_t readIntervalTimeout;        // +0x00
    uint32_t readTotalTimeoutMultiplier;  // +0x04
    uint32_t readTotalTimeoutConstant;    // +0x08
    uint32_t writeTotalTimeoutMultiplier; // +0x0C
    uint32_t writeTotalTimeoutConstant;   // +0x10
};

// DCB prefix touched by 0x008538A0 (the rest is opaque to this batch).
struct JvsDcb {
    uint32_t length;            // +0x00
    uint32_t baudRate;          // +0x04
    uint8_t flags;              // +0x08
    uint8_t pad_09[0x1C - 0x09]; // +0x09
};

// String tables indexed by the serial config fields (0x0098BC10..). The
// addresses are documented here as plain text so they are not guest globals.
extern const char *const g_jvsSerialTable04[/* 0x0098BC10 */ 1];
extern const char *const g_jvsSerialTable08[/* 0x0098BC50 */ 1];
extern const char *const g_jvsSerialTable10[/* 0x0098B64C */ 1];
extern const char *const g_jvsSerialTable0C[/* 0x0098BC68 */ 1];
extern const char *const g_jvsSerialTable14[/* 0x0098BC70 */ 1];
extern const char *const g_jvsSerialTable18[/* 0x0098BC7C */ 1];
extern const char *const g_jvsSerialTable1C[/* 0x0098BC84 */ 1];
extern const char *const g_jvsSerialTable20[/* 0x0098BC8C */ 1];
extern const char *const g_jvsSerialTable24[/* 0x0098BC94 */ 1];
extern const char *const g_jvsSerialTable28[/* 0x0098BCA0 */ 1];
extern const char *const g_jvsSerialTable2C[/* 0x0098BCB0 */ 1];
int32_t JvsIdentityAccept(int32_t node, const char *identity); // 0x008AD6C0
int32_t JvsPollPass(int32_t wait);   // 0x008AF080 (defined in this file)
uint32_t WriteFile(uint32_t handle, const void *buf, uint32_t len, void *written, void *overlapped); // [0x00943088]
uint32_t ReadFile(uint32_t handle, void *buf, uint32_t len, void *read, void *overlapped); // [0x0094308C]
uint32_t GetOverlappedResult(uint32_t handle, void *ov, void *transferred, int32_t wait); // [0x00943114]
uint32_t GetCommModemStatus(uint32_t handle, uint32_t *status); // [0x0094308C]
uint32_t GetLastError();               // [0x009431DC]
uint32_t JvsPortSetTimeout(uint32_t handle, uint32_t value); // [0x00943114] role LIKELY
uint32_t WaitForMultipleObjects(uint32_t count, const uint32_t *handles, int32_t waitAll, uint32_t ms); // [0x0094311C]

// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------
void JvsBoardGlobalsInit();              // 0x008AB470
void JvsWorkerThreadBody(uint32_t object); // 0x008AB870
void JvsPollFrame();                    // 0x005F6FF0
void JvsIdentitySetup();                // 0x008AB550
void JvsNodeConfigParse(JvsBoard *board); // 0x008AB5D0
void JvsNodeWork(JvsBoard *board);       // 0x008AB640
void JvsWorkerSendIdentify(JvsBoard *board); // 0x008AB700
void JvsWorkerAgeNodes(JvsBoard *board); // 0x008AB750
int32_t JvsBoardStateMachine(JvsBoard *board); // 0x008AB7A0
bool JvsBoardStart();                   // 0x008AB880
void JvsWorkerStop();                   // 0x008AB910
bool JvsGetModemStatus();                // 0x008AC110
void JvsFrameWait();                    // 0x008AC140
void JvsBuildResetFrame(int32_t broadcast); // 0x008AC9F0
void JvsReplyHeaderA(int32_t node);      // 0x008ACAF0
void JvsReplyStatus10(int32_t node);     // 0x008ACC00
void JvsReplyStatus14(int32_t node);     // 0x008ACF10
int32_t JvsBuild74Frame(int32_t node, const uint8_t *value); // 0x008AEC40
void JvsAliasFrameBuilder(int32_t node, int32_t bodyByte); // 0x008AED40
int32_t JvsFrameBuilder();              // 0x008AF960
int32_t JvsStatusToErrorA(int32_t status); // 0x008AFD90
int32_t JvsStatusToErrorB(int32_t status); // 0x008AFDC0
int32_t JvsReplyStatusCheckB();         // 0x008ACA60
int32_t JvsReplyStatusCheck();          // 0x008ACB30

// ---------------------------------------------------------------------------
// Documented stubs (summarized in MAPPING.tsv / SELFCHECK.md)
// ---------------------------------------------------------------------------
void JvsCoinRecordArrayReset();         // 0x008AC390
int32_t JvsBoardPollFinalise();          // 0x008AB990
int32_t JvsHelper_008AC450(uint8_t *buffer); // 0x008AC450
int32_t JvsCommandHandler(int32_t command, int32_t length); // 0x008AD460
void JvsOutputAcknowledge();           // 0x008AFDF0
void JvsOutputBufferWrite(void *block); // 0x008B0530 (pointer in EDI)
int32_t JvsNodePollAggregate();         // 0x008ADF90
void JvsNodeAging();                   // 0x008AE770
void JvsPollStateMachine();             // 0x008AE900
int32_t JvsReplyStatusCheckC(uint8_t *out); // 0x008AECB0
int32_t JvsHelper_008AED90();           // 0x008AED90
int32_t JvsWritePath(int32_t dest, int32_t sub, int32_t value, int32_t flags); // 0x008AEE00
int32_t JvsHelper_008AEFA0();           // 0x008AEFA0
void JvsNetworkStateMachine();          // 0x008AF120
int32_t JvsFrameParser();               // 0x008AFA40
int32_t JvsReadPump();                  // 0x008AFBF0
void JvsHelper_008B0570();              // 0x008B0570
int32_t JvsHelper_008B0710();           // 0x008B0710
int32_t JvsMemMove(void *dst, const void *src, uint32_t n); // [0x009434BC]
void JvsMemset(void *dst, int32_t value, uint32_t n);      // 0x008C6F7E
void JvsSecurityCheck();               // 0x008C68A1

extern int32_t g_jvsNodeCount2;         // 0x00EC28AC  = 4
} // namespace mkdx

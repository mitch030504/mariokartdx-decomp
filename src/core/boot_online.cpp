// ---------------------------------------------------------------------------
// boot_online.cpp - B09-core continuation: the boot online/auto-control state
// machine 0x00465BC0.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86).
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md.
// ---------------------------------------------------------------------------
#include "mkdx/core/boot.h"
#include "mkdx/core/Common.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// 0x00465BC0 - one step of the boot online / auto-control state machine
// (`msg_x_00465BC0` in the symbol map; this at [ebp+8], held in EBX, ret 4).
// The state is +0xF40 and the deferred next state +0xF44. Every arm runs only
// while the online services report ready, logs its progress through
// 0x00830D10 (LogEnabled, message in EAX, level pushed) and 0x00464670
// (notify), and falls into the common tail at 0x466F57: when +0xDB0 is set
// and the window predicate 0x00468430 fires, the 0x37 error is raised
// through the queue at [0xAAAC3C].
//
// State roles (LIKELY, from the strings and the subsystem gates):
//   0  start the online connect            1  connect / play-data transfer
//   2..5  subsystem waits (5 = All.Net)    6  content (decompress) step
//   7..9  Sharek / online-file steps      10  ping / content-server step
//   11..12  decompress the contents file
// The log strings are named by VA only; their Shift-JIS text is in the PE.
// @lift 00465BC0
// @this ebx
// @class BootObject
// @branches 110
// @indirect 14
void Sub465BC0(BootObject *self)
{
    // ---- entry gates 00465C00..00465C4E ---------------------------------
    if (g_renderOwner != nullptr) {                        // [0x00EC2A04]
        void *owner = *(void **)g_renderOwner;
        if (*(u8 *)((u8 *)owner + 0xCDC) != 0)             // +0xCDC
            return;
    }
    if (g_renderClockOwner == nullptr)                     // [0x00EC2A00]
        return;
    if (g_sequenceManager == nullptr)                      // [0x00EAEE58]
        return;
    u32 sequenceMode = *(u32 *)((u8 *)g_sequenceManager + 0x3C);
    if ((sequenceMode < 4 || sequenceMode > 8) && sequenceMode != 0x39)
        return;

    // ---- deferred transition 00465C4E..00465C64 -------------------------
    if (self->fieldF44 != 0) {                             // +0xF44
        self->fieldF40 = self->fieldF44;                   // +0xF40
        self->fieldF44 = 0;
    }

    // ---- shared helpers -------------------------------------------------
    // Progress triple: LogEnabled(sep, 3), LogEnabled(msg, 3),
    // LogEnabled(sep, 3), then Sub464670(line, sep) - the second notify
    // argument arrives in EAX (the separator just logged), LIKELY.
    auto triple = [](const char *sep, const char *msg, const char *line) {
        LogEnabled((void *)sep, 3);                        // 0x00830D10
        LogEnabled((void *)msg, 3);
        LogEnabled((void *)sep, 3);
        Sub464670((u32)line, (u32)sep);                    // 0x00464670
    };
    // Common tail 00466F57..00466F96.
    auto tail = [&self]() {
        if (self->fieldDB0 == 0)                           // +0xDB0
            return;
        if (!self->CheckWindow())                         // 0x00468430
            return;
        LogEnabled((void *)0x009B10F4, 1);                 // 0x00830D10
        Sub464670(0x009B1130, 0x009B10F4);                // 0x00464670
        ErrorQueueEmit((ErrorQueue *)g_errorQueue, 0x37); // 0x006095C0, [0x00AAAC3C]
    };

    // Fixed guest bases used by the lift (not declared globals).
    u32 *const onlineState = (u32 *)0x00EC2A28;           // renderer online state
    u32 *const onlineStep = (u32 *)0x00EC2A20;            // content-server object
    u32 *const onlineLink = (u32 *)0x00EC2A18;            // Sharek link object
    u32 *const onlineShare = (u32 *)0x00EC2A14;           // share object
    u32 *const onlineService = (u32 *)0x00EC2A24;         // service object

    switch (self->fieldF40) {                              // +0xF40
    // =====================================================================
    case 0: {
        // 00465C72..00465D5C: start the online connect.
        self->fieldEFA = 0;                               // +0xEFA
        if (Sub4015C0((void *)g_amcusService)) return;     // 0x004015C0, [0x00EC29FC]
        if (Sub462830()) return;                           // 0x00462830
        void *service = (void *)g_amcusService;            // [0x00EC29FC]
        if (*(u8 *)service == 0)
            return;
        void *connection = *(void **)((u8 *)service + 4);  // [eax+4]
        void **vtable = *(void ***)connection;             // [eax]
        u32 result = 0;                                   // [esp+0x94]
        ((void (*)(void *, u32 *))vtable[0x24 / 4])(connection, &result);  // call [ecx+0x24]
        if (result != 0x0F)                                // cmp [esp+0x94], 0xf
            return;
        // 00465CC8..00465CFC: any pending slot flag needs the window flag.
        if (self->fieldDB2 != 0 || self->fieldDB3 != 0 || self->fieldDB4 != 0 ||
            self->fieldDB5 != 0 || self->fieldDB6 != 0) {  // +0xDB2..+0xDB6
            if (self->fieldDB1 == 0)                       // +0xDB1
                return;
        }
        if (self->UpdateSequenceWindow()) {                // 0x004647A0
            self->fieldF40 = 1;                           // +0xF40
            self->fieldDB2 = 1;                           // +0xDB2
            triple((const char *)0x009B1230, (const char *)0x009B1250,
                   (const char *)0x009B126C);
            return;
        }
        if (Sub464840(self)) {                             // 0x00464840
            self->fieldF40 = 7;
            triple((const char *)0x009B12A8, (const char *)0x009B12E0,
                   (const char *)0x009B1318);
            return;
        }
        if (Sub71F530((void *)*onlineService)) {           // 0x0071F530
            u32 n = *(u32 *)0x00A7AF18;                     // retry count
            if (n > 3) n = 3; else if ((s32)n < 0) n = 0;
            if (self->fieldD94 >= n * 0x1A4) {              // +0xD94
                self->fieldF40 = 3;
                self->fieldDB3 = 1;                        // +0xDB3
                self->fieldD94 = 0;
                triple((const char *)0x009B136C, (const char *)0x009B1398,
                       (const char *)0x009B13C0);
            }
            ++self->fieldD94;
            return;
        }
        if (Sub71F560()) {                                 // 0x0071F560
            u32 n = *(u32 *)0x00A7AF18;
            if (n > 3) n = 3; else if ((s32)n < 0) n = 0;
            if (self->fieldD94 >= n * 0x1A4) {
                self->fieldF40 = 4;
                self->fieldDB4 = 1;                        // +0xDB4
                self->fieldD94 = 0;
                triple((const char *)0x009B136C, (const char *)0x009B1404,
                       (const char *)0x009B1430);
            }
            ++self->fieldD94;
            return;
        }
        if (Sub71AF60((void *)*onlineStep)) {              // 0x0071AF60
            self->fieldF40 = 5;
            self->fieldDB5 = 1;                            // +0xDB5
            triple((const char *)0x009B136C, (const char *)0x009B1478,
                   (const char *)0x009B14A0);
            return;
        }
        // 00465F3B..00465F70: periodic retry bookkeeping.
        if (self->fieldDB0 != 0) {                          // +0xDB0
            tail();
            return;
        }
        u32 ticks = self->fieldD94;                         // +0xD94
        if (ticks % 0x3C == 0 && *onlineService != 0)       // div 0x3C
            Sub71F4C0();                                   // 0x0071F4C0
        ++self->fieldD94;
        tail();
        return;
    }
    // =====================================================================
    case 1: {
        // 00465F75..00466008: connect / play-data transfer.
        void *renderGlobal = (void *)g_renderGlobal;       // [0x00EC2A08]
        if (*(u8 *)((u8 *)renderGlobal + 0x198) != 0) {     // +0x198
            void *service = (void *)g_amcusService;
            if (service != nullptr && *(u8 *)service != 0) {
                void *object = *(void **)((u8 *)service + 4);
                void **vtable = *(void ***)object;
                ((void (*)(void *))vtable[0x34 / 4])(object);  // call [ecx+0x34]
            }
            service = (void *)g_amcusService;
            if (service != nullptr && *(u8 *)service != 0) {
                void *object = *(void **)((u8 *)service + 4);
                void **vtable = *(void ***)object;
                ((void (*)(void *))vtable[0x30 / 4])(object);  // call [ecx+0x30]
            }
        }
        OnlineRequest *request = (OnlineRequest *)self;    // esi = this
        request->req0A = 0;                                // +0x0A
        request->req00 = 0;                                // +0x00
        request->req0C = 0;                                // +0x0C
        request->req10 = 0;                                // +0x10
        request->req14 = 0;                                // +0x14
        request->req1C = 0;                                // +0x1C
        request->req20 = 0;                                // +0x20
        if (g_amcusService != nullptr)
            request->req24 = Sub401660((void *)g_amcusService);  // 0x00401660
        request->req2C = 0;                                // +0x2C
        request->req30 = 0x67;                             // +0x30
        request->req04 = 0;                                // +0x04
        request->req08 = 0;                                // +0x08
        request->req00 = 1;                                // +0x00
        self->fieldF40 = 2;                                // +0xF40
        tail();
        return;
    }
    // =====================================================================
    case 2: {
        // 00466008..004660A5: online-status wait.
        u32 *online = onlineState;
        u32 sub = *(u32 *)((u8 *)online + 0x0C);            // [eax+0xC]
        void *object = *(void **)((u8 *)sub + 0x54);        // [ecx+0x54]
        u8 flag = *(u8 *)((u8 *)object + 0x13B4);           // +0x13B4
        u32 status = Sub461EE0();                          // 0x00461EE0
        if (status == 5) {
            if (flag != 0) {
                self->fieldF40 = 6;                        // +0xF40
                self->fieldEFA = 1;                        // +0xEFA
                triple((const char *)0x009B1230, (const char *)0x009B14E8,
                       (const char *)0x009B1504);
                tail();
                return;
            }
            self->fieldDB2 = 0;                            // +0xDB2
            self->fieldF44 = self->fieldF40;                // +0xF44
            self->fieldF40 = 0;                            // +0xF40
            return;
        }
        if (status != 6)
            return;
        // 004660AE..00466107: transition request.
        self->fieldDB2 = 0;                                // +0xDB2
        self->fieldF44 = 0;                                // +0xF44
        self->fieldF40 = 0;                                // +0xF40
        self->UpdateStep(1, 1);                             // 0x004681D0 (this on stack)
        triple((const char *)0x009B136C, (const char *)0x009B1540,
               (const char *)0x009B1568);
        tail();
        return;
    }
    // =====================================================================
    case 3: {
        // 0046610C..0046620C: All.Net event-data update.
        u32 *online = onlineState;
        u32 sub = *(u32 *)((u8 *)online + 0x0C);
        u32 object = *(u32 *)((u8 *)sub + 0x24);            // [ecx+0x24]
        if (Sub483E50((void *)object)) {                    // 0x00483E50
            sub = *(u32 *)((u8 *)online + 0x0C);
            void *target = *(void **)((u8 *)sub + 0x24);
            Sub484080(target);                             // 0x00484080
            self->fieldDB2 = 0;                            // +0xDB2 (word store)
            self->fieldDB3 = 0;                            // +0xDB3
            self->fieldF44 = 0;                            // +0xF44
            self->fieldF40 = 0;                            // +0xF40
            triple((const char *)0x009B136C, (const char *)0x009B15B0,
                   (const char *)0x009B15D8);
            tail();
            return;
        }
        if (Sub6FD8D0((void *)online, 9)) {                 // 0x006FD8D0
            self->fieldDB2 = 0;
            self->fieldDB3 = 0;
            self->fieldF40 = 0;
            triple((const char *)0x009B136C, (const char *)0x009B161C,
                   (const char *)0x009B1640);
            tail();
            return;
        }
        if (Sub6FD870((void *)online, 9)) {                 // 0x006FD870
            tail();
            return;
        }
        Sub6FE0D0((void *)online);                         // 0x006FE0D0
        tail();
        return;
    }
    // =====================================================================
    case 4: {
        // 0046620C..0046631A: event-data update (second service).
        u32 *online = onlineState;
        u32 sub = *(u32 *)((u8 *)online + 0x0C);
        u32 object = *(u32 *)((u8 *)sub + 0x2C);            // [ecx+0x2C]
        if (Sub483E50((void *)object)) {                    // 0x00483E50
            sub = *(u32 *)((u8 *)online + 0x0C);
            void *target = *(void **)((u8 *)sub + 0x2C);
            Sub484080(target);                             // 0x00484080
            self->fieldDB4 = 0;                            // +0xDB4
            self->fieldDB2 = 0;                            // +0xDB2
            self->fieldF44 = 0;                            // +0xF44
            self->fieldF40 = 0;                            // +0xF40
            triple((const char *)0x009B136C, (const char *)0x009B1684,
                   (const char *)0x009B16B0);
            tail();
            return;
        }
        if (Sub6FD8D0((void *)online, 0x0B)) {              // 0x006FD8D0
            self->fieldDB4 = 0;
            self->fieldDB2 = 0;
            self->fieldF40 = 0;
            triple((const char *)0x009B136C, (const char *)0x009B16F8,
                   (const char *)0x009B1720);
            tail();
            return;
        }
        if (Sub6FD870((void *)online, 0x0B)) {              // 0x006FD870
            tail();
            return;
        }
        Sub6FE170((void *)online);                         // 0x006FE170
        tail();
        return;
    }
    // =====================================================================
    case 5: {
        // 0046631A..00466428: event-data update (third service).
        u32 *online = onlineState;
        u32 sub = *(u32 *)((u8 *)online + 0x0C);
        u32 object = *(u32 *)((u8 *)sub + 0x28);            // [ecx+0x28]
        if (Sub483E50((void *)object)) {                    // 0x00483E50
            sub = *(u32 *)((u8 *)online + 0x0C);
            void *target = *(void **)((u8 *)sub + 0x28);
            Sub484080(target);                             // 0x00484080
            self->fieldDB5 = 0;                            // +0xDB5
            self->fieldDB2 = 0;                            // +0xDB2
            self->fieldF44 = 0;                            // +0xF44
            self->fieldF40 = 0;                            // +0xF40
            triple((const char *)0x009B136C, (const char *)0x009B1768,
                   (const char *)0x009B1790);
            tail();
            return;
        }
        if (Sub6FD8D0((void *)online, 0x0A)) {              // 0x006FD8D0
            self->fieldDB5 = 0;
            self->fieldDB2 = 0;
            self->fieldF40 = 0;
            triple((const char *)0x009B136C, (const char *)0x009B17D8,
                   (const char *)0x009B1800);
            tail();
            return;
        }
        if (Sub6FD870((void *)online, 0x0A)) {              // 0x006FD870
            tail();
            return;
        }
        Sub6FE120((void *)online);                         // 0x006FE120
        tail();
        return;
    }
    // =====================================================================
    case 6: {
        // 00466428..004668AF: content step. The 0x1C-byte record array at
        // +0xED0/+0xED4 is drained while the online content objects report
        // ready; the frame string copies go through the [0x9431D4]
        // (strlen-like) + [0x94344C] (copy-like) IAT pair.
        void *(*const iatStrLen)(const char *) = *(void *(**)(const char *))0x009431D4;
        void (*const iatStrArg)(void *, const void *, size_t) =
            *(void (**)(void *, const void *, size_t))0x0094344C;
        void (*const iatFormat)(void *, const char *, ...) =
            *(void (**)(void *, const char *, ...))0x009434C4;
        u8 listScratch[0x1C] = {};
        u8 scratchA[0x100] = {};
        u8 scratchB[0x100] = {};
        u8 frame10[0x10] = {};
        u8 frame18[0x18] = {};
        u8 frame30[0x20] = {};
        u8 frame50[0x14] = {};
        u8 frame6C[0x14] = {};
        u8 frame54[0x20] = {};
        u8 frame88[0x14] = {};
        u8 frame90[0x14] = {};
        u8 frame94[0x20] = {};
        u32 recordValue = 0;                            // [eax] of the record
        u32 frame68Value = 0;                           // [esp+0x68] at 0x466899

        if (self->fieldED0 == self->fieldED4) {             // +0xED0/+0xED4
            // 0046643F..00466474: (re)build the record list helper.
            u32 listState = Sub469260(&listScratch);        // 0x00469260
            u32 *head = &self->fieldED0;
            listState = 0;                                 // [esp+0x2A8]
            Sub469640(head);                               // 0x00469640
            listState = 0xFFFFFFFFu;                       // [esp+0x2A8]
            Sub469670(&listScratch);                       // 0x00469670
            (void)listState;
        }
        if (self->fieldED0 == self->fieldED4) {
            // L_004668AF: nothing to hand over.
            triple((const char *)0x009B1230, (const char *)0x009B18E8,
                   (const char *)0x009B1904);
            self->fieldDB7 = 0;                            // +0xDB7
            self->fieldEFA = 0;                            // +0xEFA
            self->fieldF40 = 7;                            // +0xF40
            tail();
            return;
        }

        // 00466488..00466513: content sender 1 (object at renderer+0x40).
        u32 renderSub = *(u32 *)((u8 *)*onlineState + 0x0C);
        u32 sender = *(u32 *)(renderSub + 0x40);
        if (Sub483E50((void *)sender)) {                    // 0x00483E50
            u32 sub = *(u32 *)((u8 *)*onlineState + 0x0C);
            void *target = *(void **)(sub + 0x40);
            Sub484080(target);                             // 0x00484080
            u32 state = self->fieldF40;                     // +0xF40
            self->fieldDB7 = 0;                            // +0xDB7
            self->fieldDB2 = 0;                            // +0xDB2
            self->fieldF44 = state;                        // +0xF44
            self->fieldF40 = 0;                            // +0xF40
            self->fieldDA0 = 0;                            // +0xDA0
            triple((const char *)0x009B1230, (const char *)0x009B1848,
                   (const char *)0x009B1864);
            tail();
            return;
        }

        // 00466513..004666EC: content sender 2.
        if (Sub6FD8D0((void *)onlineState, 0x10)) {        // 0x006FD8D0
            if (self->fieldDB7 != 0) {                      // +0xDB7
                tail();
                return;
            }
            Memset(&scratchA, 0, 0xFF);                     // 0x008C6F7E
            // Copy the string at [fieldED0] into the frame buffer.
            u32 *record = (u32 *)self->fieldED0;            // +0xED0
            u32 *recordArray = &self->fieldED0;
            u32 stringObj = *record;
            const char *text = (*(u32 *)(stringObj + 0x14) < 8)
                                   ? (const char *)stringObj
                                   : *(const char **)stringObj;
            size_t length = (size_t)iatStrLen(text);        // [0x009431D4]
            iatStrArg(&scratchA, text, length);             // [0x0094344C]
            Sub468E30(&frame94);                           // 0x00468E30
            u32 value = *recordArray;
            u32 copyObj = *(u32 *)(&scratchA);
            const char *copy = (*(u32 *)(copyObj + 0x14) < 8)
                                   ? (const char *)copyObj
                                   : *(const char **)copyObj;
            length = (size_t)iatStrLen(copy);
            iatStrArg(&frame18, copy, length);
            Sub468990(&frame94);                           // 0x00468990
            Sub4697A0(recordArray, &frame18, (void *)value);  // 0x004697A0
            self->fieldDB7 = 1;                            // +0xDB7
            tail();
            return;
        }
        if (Sub6FD870((void *)onlineState, 0x10)) {        // 0x006FD870
            tail();
            return;
        }
        if (self->fieldD9C % 0x3C != 0) {                   // +0xD9C, div 0x3C
            return;
        }
        Memset(&scratchB, 0, 0xFF);                         // 0x008C6F7E
        {
            u32 *record = (u32 *)self->fieldED0;
            u32 *recordArray = &self->fieldED0;
            u32 stringObj = *record;
            const char *text = (*(u32 *)(stringObj + 0x14) < 8)
                                   ? (const char *)stringObj
                                   : *(const char **)stringObj;
            size_t length = (size_t)iatStrLen(text);
            iatStrArg(&scratchB, text, length);
            Sub468E30(&frame94);
            u32 value = *recordArray;
            u32 copyObj = *(u32 *)(&scratchB);
            const char *copy = (*(u32 *)(copyObj + 0x14) < 8)
                                   ? (const char *)copyObj
                                   : *(const char **)copyObj;
            length = (size_t)iatStrLen(copy);
            iatStrArg(&frame18, copy, length);
            Sub4697A0(recordArray, &frame18, (void *)value);
        }
        tail();
        return;

        // 004666EC..00466711: the same record as +0xDA0 is dropped.
        if (recordValue == self->fieldDA0) {                // +0xDA0
            Sub4697A0(&self->fieldED0, &frame10, (void *)recordValue);  // 0x004697A0
            tail();
            return;
        }

        // 00466711..004667FC: zero-length name -> format a "%s" name block.
        {
            char *scan = (char *)&frame54;
            char *start = scan + 1;
            while (*scan++ != 0) {
            }
            if ((u32)(scan - start) == 0) {
                u8 *name = (u8 *)&frame88;
                name[0] = 0;
                *(u32 *)(name + 1) = 0;
                *(u32 *)(name + 5) = 0;
                *(u16 *)(name + 9) = 0;
                name[0xB] = 0;
                if (!Sub4627C0()) {                        // 0x004627C0
                    LogEnabled((void *)0x009B18A0, 3);     // 0x00830D10
                    return;
                }
                u32 id = Sub462AF0();                      // 0x00462AF0
                iatFormat(&frame90, (const char *)0x009B0F98, id);   // "%s"
                iatFormat(&frame6C, (const char *)0x009B0F98, 0);    // "%s"
                if (Sub462DD0()) {                         // 0x00462DD0
                    iatFormat(&frame50, (const char *)0x009B0F98, 0);
                } else {
                    Sub830E90((const char *)0x009B18D4, 3);  // 0x00830E90
                }
            }
        }

        // 004667FC..004668AF: hand the record to the service.
        Sub830E90((const char *)0x009B1000, 3);            // 0x00830E90
        Sub830E90((const char *)0x009B1000, 3);
        Sub464670(0x009B1000, 0x009B1000);                  // 0x00464670
        if (Sub6FE4B0((void *)onlineState, &frame30, 1)) {  // 0x006FE4B0
            self->fieldDA0 = frame68Value;                 // +0xDA0
            self->fieldDB7 = 0;                            // +0xDB7
        } else {
            u32 state = self->fieldF40;
            self->fieldDB2 = 0;
            self->fieldF44 = state;
            self->fieldF40 = 0;
            triple((const char *)0x009B1230, (const char *)0x009B1848,
                   (const char *)0x009B1864);
            self->fieldDB7 = 0;
        }
        tail();
        return;
    }
    // =====================================================================
    case 7: {
        // 00466906..00466969: share step - decide 8/9 from +0xDB6.
        void *share = (void *)*onlineShare;
        Sub46C820(share);                                  // 0x0046C820
        self->fieldF40 = 8 + (self->fieldDB6 != 0 ? 1 : 0); // +0xF40, +0xDB6
        triple((const char *)0x009B1230, (const char *)0x009B1940,
               (const char *)0x009B1960);
        tail();
        return;
    }
    // =====================================================================
    case 8: {
        // 00466969..00466A32: share step 8.
        void *share = (void *)*onlineShare;
        if (Sub46C7D0(share)) {                             // 0x0046C7D0
            if (Sub46C910(share)) {                        // 0x0046C910
                tail();
                return;
            }
            self->fieldDB2 = 0;
            self->fieldF44 = self->fieldF40;
            self->fieldF40 = 0;
            triple((const char *)0x009B1230, (const char *)0x009B1A00,
                   (const char *)0x009B1A20);
            tail();
            return;
        }
        self->fieldF40 = 0x0A;
        triple((const char *)0x009B1230, (const char *)0x009B19A0,
               (const char *)0x009B19C0);
        tail();
        return;
    }
    // =====================================================================
    case 9: {
        // 00466A32..00466B08: share step 9 - stamp the clock on success.
        void *share = (void *)*onlineShare;
        if (Sub46C7D0(share)) {                             // 0x0046C7D0
            if (Sub46C910(share)) {                        // 0x0046C910
                tail();
                return;
            }
            self->fieldDB6 = 0;                            // +0xDB6
            self->fieldF40 = 0;                            // +0xF40
            triple((const char *)0x009B12A8, (const char *)0x009B1AEC,
                   (const char *)0x009B1B20);
            tail();
            return;
        }
        long long stamp = g_clockRead(0);                    // [0x009433AC]
        self->fieldDC8 = (u32)stamp;                        // +0xDC8
        self->fieldDCC = (u32)(stamp >> 32);                // +0xDCC
        self->fieldF40 = 0;
        self->fieldDB6 = 0;
        triple((const char *)0x009B12A8, (const char *)0x009B1A60,
               (const char *)0x009B1A98);
        tail();
        return;
    }
    // =====================================================================
    case 10: {
        // 00466B08..00466C52: ping / content-server step.
        u32 object = self->fieldEEC;                        // +0xEEC
        if (object == 0) {
            object = (u32)OperatorNew(0x170);                    // 0x00830CA0
            if (object != 0)
                Sub720190((void *)object);                 // 0x00720190
            self->fieldEEC = object;                        // +0xEEC
            Sub720310((void *)(*(u32 *)0x00EC2A00 + 0x78),
                      (void *)object);                     // 0x00720310
            triple((const char *)0x009B1B74, (const char *)0x009B1B98,
                   (const char *)0x009B1BB8);
            tail();
            return;
        }
        if (Sub720340((void *)object)) {                    // 0x00720340
            if (Sub4630F0((void *)*(u32 *)0x00EC2A00)) {    // 0x004630F0
                u32 owner = *(u32 *)0x00EC2A08;             // [0x00EC2A08]
                u32 share = *(u32 *)((u8 *)owner + 0x190);  // +0x190
                u32 *sub = (u32 *)(share + 0x38);
                long long stamp = g_clockRead(0);          // [0x009433AC]
                *(u32 *)(*(u32 *)(sub + 1) + 0x450) = (u32)stamp;  // [esi+4]+0x450
                u32 shareObject = self->fieldEEC;          // [ebx+0xEEC] via edi
                u32 stringPtr = *(u32 *)(shareObject + 0x150);
                Sub5FE0E0((void *)stringPtr);              // 0x005FE0E0, EAX = sub
                float scale = *(float *)(shareObject + 0x164) *
                              (float)*(double *)0x00A17CD8;
                Sub5FE120(sub, scale);                    // 0x005FE120
                ReleaseThreadSlot();                      // 0x0046A370
                Sub5FE170(sub);                          // 0x005FE170
            }
            // 00466C0C..00466E0D: link state decides 0x0B or the clear.
            u32 link = *onlineLink;
            if (link != 0) {
                u32 status = Sub480730((void *)link);        // 0x00480730
                if (status == 9 || Sub480730((void *)link) == 0x0A) {
                    if (g_offlineMode == 0) {                // [0x00EAD0D0]
                        self->fieldF40 = 0x0B;              // +0xF40
                        tail();
                        return;
                    }
                }
            }
            // L_00466E0D: clear and report.
            self->fieldDB1 = 0;                            // +0xDB1 (word store)
            self->fieldDB2 = 0;                            // +0xDB2
            self->fieldF40 = 0;
            self->fieldF44 = 0;
            triple((const char *)0x009B1230, (const char *)0x009B1BDC,
                   (const char *)0x009B1BFC);
            tail();
            return;
        }
        // 00466CC4..00466D9B: object not ready - report and drop the link.
        Sub830E90((const char *)0x009B1C38, 1);             // 0x00830E90
        LogEnabled((void *)0x009B1C7C, 3);                  // 0x00830D10
        u32 link = *onlineLink;
        u32 linkObject = *(u32 *)link;
        u32 step = *onlineStep;
        u32 value;
        if (step != 0) {
            value = *(u32 *)(*(u32 *)step + 0xAC4);
            *(u32 *)(linkObject + 0x298) = value;
            Sub4806C0();                                   // 0x004806C0
            Sub71B050((void *)step, (void *)(*(u32 *)step + 0x810));  // 0x0071B050
            *(u32 *)(*(u32 *)step + 0xAC0) = value;
            Sub71AFA0((void *)step, (void *)(*(u32 *)step + 0x810));  // 0x0071AFA0
        } else {
            *(u32 *)(linkObject + 0x298) = 0;
            Sub4806C0();
        }
        linkObject = *(u32 *)link;
        if (*(u8 *)(linkObject + 0x394) != 0) {
            *(u32 *)(linkObject + 0x3B8) = 0;
            *(u32 *)(*(u32 *)link + 0x294) = 0;
            Sub4806C0();
        }
        self->fieldF44 = 0;
        self->fieldF40 = 0;
        self->fieldDB1 = 0;                                // L_00466F4E (word store)
        self->fieldDB2 = 0;
        tail();
        return;
    }
    // =====================================================================
    case 11: {
        // 00466C52..00466D9B: decompress-file step.
        u32 link = *onlineLink;
        bool notReady = (link == 0);
        if (!notReady) {
            u32 status = Sub480730((void *)link);            // 0x00480730
            notReady = (status != 9 && Sub480730((void *)link) != 0x0A);
        }
        if (!notReady && Sub480EB0((void *)link)) {          // 0x00480EB0
            self->fieldF40 = 0x0C;                           // +0xF40
            u32 object = *(u32 *)link;
            if (*(u8 *)(object + 0x394) != 0) {
                *(u32 *)(object + 0x3B8) = 0;
                *(u32 *)(*(u32 *)link + 0x294) = 0x0A;
                Sub4806C0();                                // 0x004806C0
            }
            tail();
            return;
        }
        if (!notReady) {
            Sub830E90((const char *)0x009B1C38, 1);          // 0x00830E90
            LogEnabled((void *)0x009B1C7C, 3);               // 0x00830D10
            u32 linkObject = *(u32 *)link;
            u32 step = *onlineStep;
            u32 value;
            if (step != 0) {
                value = *(u32 *)(*(u32 *)step + 0xAC4);
                *(u32 *)(linkObject + 0x298) = value;
                Sub4806C0();
                Sub71B050((void *)step, (void *)(*(u32 *)step + 0x810));  // 0x0071B050
                *(u32 *)(*(u32 *)step + 0xAC0) = value;
                Sub71AFA0((void *)step, (void *)(*(u32 *)step + 0x810));  // 0x0071AFA0
            } else {
                *(u32 *)(linkObject + 0x298) = 0;
                Sub4806C0();
            }
            linkObject = *(u32 *)link;
            if (*(u8 *)(linkObject + 0x394) != 0) {
                *(u32 *)(linkObject + 0x3B8) = 0;
                *(u32 *)(*(u32 *)link + 0x294) = 0;
                Sub4806C0();
            }
            self->fieldF44 = 0;
            self->fieldF40 = 0;
            self->fieldDB1 = 0;
            self->fieldDB2 = 0;
            tail();
            return;
        }
        // L_00466D71: not a Sharek manager instance.
        Sub830E90((const char *)0x009B1C9C, 1);              // 0x00830E90
        self->fieldDB1 = 0;
        self->fieldDB2 = 0;
        self->fieldF40 = 0;
        self->fieldF44 = 0;
        triple((const char *)0x009B1230, (const char *)0x009B1BDC,
               (const char *)0x009B1BFC);
        tail();
        return;
    }
    // =====================================================================
    case 12: {
        // 00466D9B..00466F57: decompress-file step 2.
        u32 link = *onlineLink;
        if (link == 0) {
            // L_00466E63: no Sharek manager instance.
            Sub830E90((const char *)0x009B1CD8, 1);          // 0x00830E90
            self->fieldDB1 = 0;
            self->fieldDB2 = 0;
            self->fieldF40 = 0;
            self->fieldF44 = 0;
            triple((const char *)0x009B1230, (const char *)0x009B1BDC,
                   (const char *)0x009B1BFC);
            tail();
            return;
        }
        u32 status = Sub480280((void *)link);                 // 0x00480280
        if (status == 2) {
            Sub830E90((const char *)0x009B1D10, 3);          // 0x00830E90
            LogEnabled((void *)0x009B1D34, 3);               // 0x00830D10
            link = *onlineLink;
            u32 object = *(u32 *)link;
            if (*(u8 *)(object + 0x394) != 0) {
                *(u32 *)(object + 0x3B8) = 0;
                *(u32 *)(*(u32 *)link + 0x294) = 0x0B;
                Sub4806C0();                                // 0x004806C0
            }
            self->fieldDB1 = 0;
            self->fieldDB2 = 0;
            self->fieldF40 = 0;
            self->fieldF44 = 0;
            triple((const char *)0x009B1230, (const char *)0x009B1BDC,
                   (const char *)0x009B1BFC);
            tail();
            return;
        }
        if ((s32)status < 3) {                                // cmp eax, 3 / jl
            tail();
            return;
        }
        Sub830E90((const char *)0x009B1D54, 1);               // 0x00830E90
        LogEnabled((void *)0x009B1C7C, 3);                   // 0x00830D10
        link = *onlineLink;
        if (link != 0) {
            u32 linkObject = *(u32 *)link;
            u32 step = *onlineStep;
            if (step != 0) {
                u32 value = *(u32 *)(*(u32 *)step + 0xAC4);
                *(u32 *)(linkObject + 0x298) = value;
                Sub4806C0();
                Sub71B050((void *)step, (void *)(*(u32 *)step + 0x810));  // 0x0071B050
                *(u32 *)(*(u32 *)step + 0xAC0) = value;
                Sub71AFA0((void *)step, (void *)(*(u32 *)step + 0x810));  // 0x0071AFA0
            } else {
                *(u32 *)(linkObject + 0x298) = 0;
                Sub4806C0();
            }
            linkObject = *(u32 *)link;
            if (*(u8 *)(linkObject + 0x394) != 0) {
                *(u32 *)(linkObject + 0x3B8) = 0;
                *(u32 *)(*(u32 *)link + 0x294) = 0;
                Sub4806C0();
            }
        }
        self->fieldF44 = 0;
        self->fieldF40 = 0;
        self->fieldDB1 = 0;
        self->fieldDB2 = 0;
        tail();
        return;
    }
    // =====================================================================
    default:
        break;
    }
    CookieCheck(0);                                        // 0x008C68A1 /GS epilogue
}
}

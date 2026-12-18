// B17-net chunk2, part 2: mid-function entry points (no prologue).
//
// These 34 addresses are continuation entries / SEH funclets of the
// surrounding functions: they do not set up EBP and they read the *caller's*
// frame. They are documented here as @fragment entries instead of standalone
// functions; the frame slots named below are the caller's, and no attempt is
// made to pretend they form a complete function.
//
// The first 32 share one shape (the COM helper tail):
//   - EBP is the caller's frame; [ebp-X] slots are the caller's locals:
//       -0x64  ShareK object pointer (source of the message string)
//       -0x54  ShareK object pointer (other helpers)
//       -0x4C  ShareK object pointer
//       -0x48  ShareK object pointer
//       -0x3C  engine/argument pointer
//       -0x38  message buffer (MSVC string, capacity 0xF)
//   - the entry calls network_seen_in_caller_cluster_0047D570(object), builds
//     a formatted message with the IAT sprintf slot 0x009434CC, then
//     msg_sharekerrorlog_enqueue_err_0047CCC0(line, g_sharekErrorLog) when
//     [0x00EC2A1C] is set;
//   - it returns with EAX = the continuation address (the GVA constant below),
//     i.e. it returns into the caller's next region instead of returning to
//     its own caller.
// The @fragment table gives, per address: caller frame slots touched,
// continuation address, indirect dispatch sites, conditional jumps.
// @fragment 0047E8F8  frame: -0x64,-0x3C  continuation: 0x0047E8C8  indirect: 2  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00480870  frame: -0x54          continuation: 0x004808D4  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 004809E0  frame: -0x54          continuation: 0x00480A44  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00480B4C  frame: -0x54          continuation: 0x00480BB0  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00480CB0  frame: -0x54          continuation: 0x00480D14  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00480E20  frame: -0x54          continuation: 0x00480E84  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00480F90  frame: -0x54          continuation: 0x00480FF4  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 0048114E  frame: -0x64,-0x3C    continuation: 0x004811D4  indirect: 2  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 004812AF  frame: -0x44,-0x3C    continuation: 0x0048125F  indirect: 2  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 004813DB  frame: -0x4C          continuation: 0x00481440  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481502  frame: -0x4C          continuation: 0x00481567  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481631  frame: -0x4C          continuation: 0x00481696  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481752  frame: -0x4C          continuation: 0x004817B7  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 0048186A  frame: -0x48          continuation: 0x004818CF  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481982  frame: -0x4C          continuation: 0x004819E7  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481A9A  frame: -0x48          continuation: 0x00481AFF  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481BC8  frame: -0x4C          continuation: 0x00481C2D  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481CD4  frame: -0x48          continuation: 0x00481D39  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481E0E  frame: -0x4C          continuation: 0x00481E73  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00481F24  frame: -0x48          continuation: 0x00481F89  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482044  frame: -0x4C          continuation: 0x004820A9  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482166  frame: -0x4C          continuation: 0x004821CA  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482275  frame: -0x48          continuation: 0x004822DA  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482385  frame: -0x48          continuation: 0x004823EA  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482495  frame: -0x48          continuation: 0x004824FA  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 004825B9  frame: -0x4C          continuation: 0x0048261E  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 004826C5  frame: -0x48          continuation: 0x0048272A  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 004827E9  frame: -0x4C          continuation: 0x0048284E  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 004828FA  frame: -0x48          continuation: 0x0048295F  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482A1C  frame: -0x4C          continuation: 0x00482A81  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482B25  frame: -0x48          continuation: 0x00482B8A  indirect: 1  branches: 1
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
// @fragment 00482C9C  frame: -0x3C,-0x38    continuation: 0x00482D0E  indirect: 2  branches: 2
//   calls: network_seen_in_caller_cluster_0047D570(), msg_sharekerrorlog_enqueue_err_0047CCC0()
//   extra: frees a BSTR through g_sysFreeString (IAT 0x00943538) before the
//   error enqueue.
//
// The last two are continuation entries of the network-state helpers
// (00483E50 and 004840F0), not SEH funclets: they read no caller frame slots.
// @fragment 00483F50  frame: none  indirect: 4  branches: 3
//   calls: helper_clTestModeMenuEventCheck_00483E50()
//   globals: g_releaseMutex (0x00943180), g_waitForSingleObject (0x009431C0)
//   shape: mutex lock/unlock pairs around two state-field reads, then the test
//   mode predicate; tail-jumps back into the parent.
// @fragment 00484080  frame: none  indirect: 4  branches: 1
//   calls: msg_status_ls_s_004840F0(), log_printf_va()
//   globals: g_releaseMutex (0x00943180), g_waitForSingleObject (0x009431C0)
//   shape: one mutex-guarded read, a status trace through the 0x009B3440
//   message table (0x009A0170 selector), then the parent's epilogue.

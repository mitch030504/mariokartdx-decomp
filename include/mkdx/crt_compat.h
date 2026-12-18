// ---------------------------------------------------------------------------
// crt_compat.h - CRT declarations for reconstructed bodies
//
// The lifted bodies call imported MSVCR100/kernel32 functions through the IAT
// (docs/validation/C12/imports.tsv).  Guest pointers are flattened to 32-bit
// words in the reconstruction, so an import whose arguments are flattened is
// declared with the same variadic guest-import convention used by the
// per-family externals.h files: any argument list compiles, and a call with
// real pointer arguments still picks the genuine CRT overload from
// <cstdlib>/<cstring>/<cwchar>.
//
// Only functions with no usable libc declaration are declared here; for the
// rest the real CRT header is enough.
// ---------------------------------------------------------------------------
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>

// MSVCR100 imports reached through the IAT (slot address in the comment).
// The lift flattens guest pointers to 32-bit words, so these are declared
// variadic rather than with the real pointer signature.
uint32_t free(...);          // 0x00943480 MSVCR100.dll!free
uint32_t malloc(...);        // 0x00943374 MSVCR100.dll!malloc (call sites pass 0 or 2+ flattened args)
// The lifted rand call sites pass the modulus as an argument (rand(0x168));
// the CRT rand takes none, so provide the range overload explicitly.
inline int rand(int range) { return ::rand() % range; }
uint32_t sprintf(...);       // flattened call sites pass raw guest words
uint32_t wcsstr(...);        // MSVCR100.dll!wcsstr
// MSVC secure/wide variants that have no glibc equivalent.
uint32_t strcpy_s(...);      // MSVCR100.dll!strcpy_s
uint32_t sprintf_s(...);     // MSVCR100.dll!sprintf_s (IAT 0x009434C4)
uint32_t _vsnwprintf(...);   // MSVCR100.dll!_vsnwprintf
uint32_t _vswprintf_c_l(...); // MSVCR100.dll!_vswprintf_c_l
// Win32 kernel32/user32 imports used by the synchronization reconstructions.
uint32_t WaitForSingleObject(...);
uint32_t EnterCriticalSection(...);
uint32_t LeaveCriticalSection(...);
uint32_t ReleaseMutex(...);
uint32_t QueryPerformanceCounter(...);
uint32_t QueryPerformanceFrequency(...);
uint32_t InterlockedIncrement(...);
uint32_t InterlockedDecrement(...);
uint32_t ChangeDisplaySettingsW(...);
uint32_t SetThreadPriority(...);
uint32_t AdjustTokenPrivileges(...);
uint32_t ResumeThread(...);
uint32_t SetLocalTime(...);
uint32_t CreateFileA(...);
uint32_t __security_check_cookie(...);
uint32_t operator_new(...);
uint32_t player_input_locked(...);
uint32_t screen_label_append(...);
uint32_t sub_00410120(...);
uint32_t sub_00410140(...);
uint32_t sub_00410280(...);
uint32_t sub_004188E0(...);
uint32_t sub_005E3EB0(...);
uint32_t sub_00606A80(...);
uint32_t sub_006807C0(...);
uint32_t sub_0068D510(...);
uint32_t sub_007180D0(...);
uint32_t sub_0071D700(...);
uint32_t sub_007CE8F0(...);
uint32_t sub_00806010(...);
uint32_t sub_00837920(...);
uint32_t sub_00837A60(...);
uint32_t sub_00837BC0(...);
uint32_t sub_00837CA0(...);
uint32_t sub_008380C0(...);
uint32_t sub_00838240(...);
uint32_t sub_00847AC0(...);
uint32_t sub_008745D0(...);
uint32_t sub_008F1BFA(...);
uint32_t sub_008F1C00(...);
uint32_t ReadFile(...);
uint32_t CreateEventA(...);
uint32_t OpenProcessToken(...);
uint32_t CreateMutexW(...);
uint32_t _wcsicmp(...);
uint32_t strstr(...);   // flattened call sites pass raw words
uint32_t SetFilePointer(...);
uint32_t _beginthreadex(...);
uint32_t LookupPrivilegeValueW(...);
uint32_t GetLastError(...);
uint32_t imp__0exception_std_QAE_ABV01_Z_14a9(...);
uint32_t memmove(...);  // flattened call sites pass raw words
uint32_t fwrite(...);   // call sites pass a single flattened word
uint32_t fseek(...);
uint32_t fread(...);
uint32_t fopen(...);
uint32_t fclose(...);
uint32_t ftell(...);
uint32_t fflush(...);
uint32_t CloseHandle(...);
uint32_t closesocket(...);
uint32_t Sleep(...);
uint32_t CreateMutexA(...);
uint32_t GetCurrentProcess(...);
uint32_t lstrlenW(...);
uint32_t MessageBoxA(...);
uint32_t CM_Locate_DevNodeW(...);
uint32_t D3DX10CreateAsyncFileLoaderA(...);
uint32_t fopen_s(...);      // MSVCR100.dll!fopen_s
uint32_t memcpy_s(...);     // MSVCR100.dll!memcpy_s
uint32_t _errno(...);       // MSVCR100.dll!_errno
uint32_t Sprintf(...);      // reconstructed sprintf wrapper
// Mangled guest imports whose real declarations live in another family.
uint32_t imp__0exception_std_QAE_ABQBD_Z_5767(...);
uint32_t imp_nbamQrTerminate_YA_AW4nbamQr_retval_t_PAX_Z_652a(...);
uint32_t imp_nbamQrInitialize_YA_AW4nbamQr_retval_t_PAPAX_Z_a968(...);

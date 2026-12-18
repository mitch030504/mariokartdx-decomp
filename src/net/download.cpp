// download - download-package helpers (symbol-map bucket).
#include "mkdx/net/download.h"
namespace mkdx {
    namespace net {
// @lift 00480260
// @branches 0
// @indirect 1
//
// Calls MSVCR100 _waccess_s(L"G:/Contents/download.zip", 0) through the IAT
// slot 0x009433D0 and returns whether it reported success (EAX == 0 via
// `sete al`). The path is the UTF-16 literal at 0x009B2EF0; `_waccess_s`
// mode 0 tests existence. The only indirect call is the import.
bool DownloadZipExists()
{
    return g_waccess_s(g_downloadZipPath, 0) == 0;
}
    }
}

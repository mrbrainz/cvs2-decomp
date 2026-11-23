// P65 boot coverage: force-included into generated bodies by `tools/recomp_build.py --coverage` together with
// -DPS2_FUNCTION_LOG_TRACKER. PS2Recomp emits PS_LOG_ENTRY(name) at every generated function entry under that
// define; this header loads the runtime's ps2_log.h first (its include guard then makes the generated
// #include a no-op) and replaces the macro with a once-per-function first-hit record. PS2Recomp is not edited.
//
// CVS2_BOOT_COVERAGE=<file> appends "<flip> <name>" the first time each generated body runs (and, through
// port/tools/override_log.h, "<flip> override:<name>_0x<address>" for each host HLE override). Kept outside the
// recomp -I directories so adding or editing it does not mark every normal-build object stale.
#pragma once
#include "ps2_log.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>

namespace cvs2::recomp { uint64_t flip_count(); }

namespace cvs2::coverage {
inline void hit(const char *name) {
    static std::mutex lock;
    static FILE *out = [] {
        const char *path = std::getenv("CVS2_BOOT_COVERAGE");
        return path && *path ? std::fopen(path, "w") : nullptr;
    }();
    if (!out) return;
    std::lock_guard<std::mutex> guard(lock);
    std::fprintf(out, "%llu %s\n", (unsigned long long)cvs2::recomp::flip_count(), name);
    std::fflush(out);
}
/* host HLE overrides (port/tools/override_log.h): "<flip> override:<name>_0x<address>" */
inline void override_hit(const char *name, uint32_t address) {
    char line[160];
    std::snprintf(line, sizeof line, "override:%s_0x%x", name, (unsigned)address);
    hit(line);
}
}

#undef PS_LOG_ENTRY
#define PS_LOG_ENTRY(name) \
    do { static bool cvs2_coverage_seen_; if (!cvs2_coverage_seen_) { cvs2_coverage_seen_ = true; ::cvs2::coverage::hit(name); } } while (0)

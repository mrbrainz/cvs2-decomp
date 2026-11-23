// P65: first-hit logging for host HLE overrides, written to the same CVS2_BOOT_COVERAGE log as generated
// bodies (port/tools/boot_coverage.h). CVS2_OVR(address, handler) is a binding whose function is a
// captureless wrapper: a static first-call flag (re-armed by CVS2_BOOT_COVERAGE_FROM, P68), then the handler. Lives outside port/recomp so adding it
// does not invalidate every generated object.
#pragma once
#include "boot_coverage.h"
#define CVS2_OVR(address, handler) \
    {address, [](uint8_t *r_, R5900Context *c_, PS2Runtime *t_) { \
        static unsigned seen_; \
        if (::cvs2::coverage::first(seen_)) ::cvs2::coverage::override_hit(#handler, address); \
        handler(r_, c_, t_); }}

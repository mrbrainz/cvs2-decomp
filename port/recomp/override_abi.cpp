#include "override_abi.h"
#include "runtime/ee_scheduler.h"
#include <cstdio>
#include <cstring>

namespace cvs2::recomp {
Unimplemented::Unimplemented(uint32_t a, const char *name)
    : std::runtime_error(name), address(a) {}
uint8_t *span(uint8_t *ram, uint32_t a, uint32_t n) {
    // Accept physical RAM and KSEG0/KSEG1 aliases, reject MMIO and wraparound.
    uint32_t p = a;
    if ((a & 0xe0000000u) == 0x80000000u ||
        (a & 0xe0000000u) == 0xa0000000u) p &= 0x1fffffffu;
    if (!ram || !a || p >= ram_size || n > ram_size - p)
        throw std::out_of_range("override guest RAM span");
    return ram + p;
}
uint32_t word(const R5900Context &ctx, unsigned reg) {
    if (reg >= 32) throw std::out_of_range("override register");
    uint32_t value = 0;
    if (reg) std::memcpy(&value, &ctx.r[reg], 4);
    return value;
}
void result(R5900Context &ctx, uint32_t value) {
    // EE scalar writes sign-extend through bit 63 and preserve bits 64..127.
    int64_t extended = static_cast<int32_t>(value);
    std::memcpy(&ctx.r[2], &extended, 8);
    ctx.pc = word(ctx, 31);
}
uint32_t callback(uint8_t *ram, R5900Context &ctx, PS2Runtime &rt,
              uint32_t address, const uint32_t *args, unsigned count) {
    if (count > 4) throw std::invalid_argument("callback supports a0..a3 only");
    // lookupFunction returns a missing-target fallback; require a linked body.
    auto fn = rt.hasFunction(address) ? rt.lookupFunction(address) : nullptr;
    if (!fn) throw Unimplemented(address, "guest callback");
    // A host callback borrows a copy of the paused CPU context. Memory effects
    // survive; registers, ra, delay-slot state and pc of the paused call do not.
    R5900Context child = ctx;
    for (unsigned i = 0; i < count; ++i) {
        int64_t v = static_cast<int32_t>(args[i]);
        std::memcpy(&child.r[4+i], &v, 8);
    }
    child.pc = address;
    child.in_delay_slot = false;
    // Under EeScheduler, generated code returns early at checkpoints with pc
    // set to a resume label; keep dispatching the child until it returns.
    // Events stay pending until then. A wait cannot be resumed from a
    // borrowed context, so a blocking callee fails closed.
    const uint32_t ret = word(ctx, 31);
    try {
        for (;;) {
            fn(ram, &child, &rt);
            if (child.pc == ret) break;
            if (!child.pc || !rt.hasFunction(child.pc))
                throw Unimplemented(child.pc, "guest callback continuation");
            fn = rt.lookupFunction(child.pc);
        }
    } catch (const EeDispatcherTransfer &) {
        throw std::runtime_error("guest callback blocked: asynchronous resume required");
    }
    return word(child, 2);
}
}

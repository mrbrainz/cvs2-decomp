#include "override_abi.h"
// ELF32 program headers (System V ABI); no dependency on a platform elf.h.
#include <cstdint>
struct Elf32_Ehdr {
    uint8_t e_ident[16]; uint16_t e_type, e_machine; uint32_t e_version,
    e_entry, e_phoff, e_shoff, e_flags; uint16_t e_ehsize, e_phentsize,
    e_phnum, e_shentsize, e_shnum, e_shstrndx;
};
struct Elf32_Phdr { uint32_t p_type, p_offset, p_vaddr, p_paddr,
    p_filesz, p_memsz, p_flags, p_align; };
constexpr unsigned EM_MIPS=8, PT_LOAD=1;
static_assert(sizeof(Elf32_Ehdr)==52 && sizeof(Elf32_Phdr)==32);
#include <fstream>
#include <iostream>
#include <vector>
#include <cstring>
#include <limits>

extern const uint32_t g_ps2RecompiledFunctionTableBase = 0x100000;
extern const uint32_t g_ps2RecompiledFunctionTableEnd = 0x36b080;
extern const uint32_t g_ps2RecompiledFunctionTableSlotCount = (0x36b080-0x100000)/4;
PS2Runtime::RecompiledFunction g_ps2RecompiledFunctionTable[(0x36b080-0x100000)/4] = {};
void cvs2_register_closure(PS2Runtime &);
namespace {
void check(bool ok) { if (!ok) throw std::runtime_error("ABI check failed"); }
void callback_test(uint8_t *ram, R5900Context *c, PS2Runtime *) {
    *cvs2::recomp::span(ram, 0x100, 1) = static_cast<uint8_t>(cvs2::recomp::word(*c, 4));
    cvs2::recomp::result(*c, 99);
}
void abi_test(PS2Runtime &rt, uint8_t *ram) {
    using namespace cvs2::recomp;
    R5900Context c{};
    uint32_t ra = 0x145118;
    std::memcpy(&c.r[31], &ra, 4);
    result(c, 0xffffffff);
    int64_t scalar;
    std::memcpy(&scalar, &c.r[2], 8);
    check(scalar == -1 && c.pc == ra);
    check(span(ram, 0x80000100, 4) == ram+0x100);
    check(span(ram, 0xa0000100, 4) == ram+0x100);
    for (uint32_t a : {0u, 0x10000000u, 0x1ffffffu, 0xfffffffcu}) {
        bool rejected = false;
        try { span(ram, a, 8); } catch (const std::out_of_range &) { rejected = true; }
        check(rejected);
    }
    rt.replaceFunction(0x100000, callback_test);
    auto before = c;
    uint32_t arg = 42;
    callback(ram, c, rt, 0x100000, &arg, 1);
    check(ram[0x100] == 42 && std::memcmp(&before, &c, sizeof c) == 0);
    install(rt);
    auto invoke = [&](uint32_t address) { rt.lookupFunction(address)(ram, &c, &rt); };
    uint32_t dest=0x200, source=0x100, count=1;
    std::memcpy(&c.r[4], &dest, 4); std::memcpy(&c.r[5], &source, 4);
    std::memcpy(&c.r[6], &count, 4);
    invoke(0x124300);
    check(ram[dest] == 42 && word(c, 2) == dest);
    c.f[12] = 2; c.f[13] = 3;
    invoke(0x125c90);
    check(c.f[0] == 8 && c.pc == ra);
    bool blocked = false;
    try { invoke(0x134d00); } catch (const Unimplemented &e) {
        blocked = e.address == 0x134d00;
    }
    check(blocked);
    std::cout << "ABI checks OK: aliases, bounds, scalar return, callback isolation, memcpy, pow, fail-closed init\n";
}
}
int main(int argc, char **argv) {
    try {
        PS2Runtime rt;
        if (!rt.memory().initialize()) throw std::runtime_error("RAM initialization failed");
        auto ram = rt.memory().getRDRAM();
        abi_test(rt, ram);
        if (argc == 1) return 0;
        std::ifstream in(argv[1], std::ios::binary);
        std::vector<uint8_t> elf((std::istreambuf_iterator<char>(in)), {});
        if (elf.size() < sizeof(Elf32_Ehdr)) throw std::runtime_error("ELF missing/truncated");
        Elf32_Ehdr h; std::memcpy(&h, elf.data(), sizeof h);
        if (std::memcmp(h.e_ident, "\177ELF\1\1", 6) || h.e_machine != EM_MIPS ||
            h.e_phentsize != sizeof(Elf32_Phdr)) throw std::runtime_error("expected ELF32 LE MIPS");
        for (unsigned i=0; i<h.e_phnum; ++i) {
            size_t off = size_t(h.e_phoff)+i*sizeof(Elf32_Phdr);
            if (off > elf.size() || sizeof(Elf32_Phdr) > elf.size()-off) throw std::runtime_error("bad program header");
            Elf32_Phdr p; std::memcpy(&p, elf.data()+off, sizeof p);
            if (p.p_type != PT_LOAD) continue;
            if (p.p_filesz > p.p_memsz || p.p_offset > elf.size() || p.p_filesz > elf.size()-p.p_offset)
                throw std::runtime_error("bad ELF segment");
            // ELF can legitimately load the reset vector at physical address 0.
            if (p.p_vaddr >= cvs2::recomp::ram_size ||
                p.p_memsz > cvs2::recomp::ram_size-p.p_vaddr)
                throw std::runtime_error("ELF segment outside RAM");
            auto dest = ram+p.p_vaddr;
            std::memset(dest, 0, p.p_memsz);
            std::memcpy(dest, elf.data()+p.p_offset, p.p_filesz);
        }
        cvs2_register_closure(rt);
        cvs2::recomp::install(rt);
        R5900Context c{};
        uint32_t sp=0x1fff000, gp=0x3f7c70;
        std::memcpy(&c.r[29], &sp, 4); std::memcpy(&c.r[28], &gp, 4);
        c.pc=0x1450e0;
        auto fn=rt.lookupFunction(c.pc);
        if (!fn) throw std::runtime_error("main missing from closure");
        fn(ram, &c, &rt);
        std::cout << "Probe returned at 0x" << std::hex << c.pc << " (title not reached)\n";
        return 2;
    } catch (const cvs2::recomp::Unimplemented &e) {
        std::cout << "FIRST UNIMPLEMENTED: " << e.what() << " 0x" << std::hex << e.address << '\n';
        return 2;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n'; return 1;
    }
}

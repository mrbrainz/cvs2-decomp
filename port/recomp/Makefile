# Uses the existing runtime and shim archive; never configures/downloads tools.
ROOT := ../..
# ELF= overrides the guest image, e.g. ELF=../../disc/SLUS_202.46 (relative: abspath splits on spaces) when another
# session is rebuilding build/ (s80r2).
ELF ?= $(ROOT)/build/SLUS_202.46.elf
# Output of tools/recomp_regen.py (P32); override with GENERATED=...
GENERATED ?= $(wildcard $(ROOT)/port/build/recomp-gen/out2)
.PHONY: all test probe runtime
all:
	cd $(ROOT) && python3 tools/recomp_build.py $(if $(GENERATED),--generated "$(abspath $(GENERATED))",)
runtime:
	cmake --build $(ROOT)/tools/compilers/ps2recomp/out --target ps2_runtime -j8
test: all
	../build/recomp/probe
probe: all
	../build/recomp/probe "$(abspath $(ELF))" "$(abspath $(ROOT)/disc)"

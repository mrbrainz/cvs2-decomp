# Uses the existing runtime and shim archive; never configures/downloads tools.
ROOT := ../..
# OPT=1 builds the generated code at -O1 into port/build/recomp-O1 (about 2.5x the flips/s of the default -O0, P34).
OPT ?= 0
# COVERAGE=1 (P65) builds into port/build/recomp-cov-O<N>; run with CVS2_BOOT_COVERAGE=<file> (port/tools/boot_coverage.h).
COVERAGE ?= 0
PROBE := ../build/recomp$(if $(filter 1,$(COVERAGE)),-cov-O$(OPT),$(if $(filter-out 0,$(OPT)),-O$(OPT)))/probe
GAME := ../build/recomp$(if $(filter 1,$(COVERAGE)),-cov-O$(OPT),$(if $(filter-out 0,$(OPT)),-O$(OPT)))/cvs2
# ELF= overrides the guest image, e.g. ELF=../../disc/SLUS_202.46 (relative: abspath splits on spaces) when another
# session is rebuilding build/ (s80r2).
ELF ?= $(ROOT)/build/SLUS_202.46.elf
# Output of tools/recomp_regen.py (P32); override with GENERATED=...
GENERATED ?= $(wildcard $(ROOT)/port/build/recomp-gen/out2)
.PHONY: all test probe game runtime
all:
	cd $(ROOT) && python3 tools/recomp_build.py --opt $(OPT) $(if $(filter 1,$(COVERAGE)),--coverage,) $(if $(GENERATED),--generated "$(abspath $(GENERATED))",)
runtime:
	cmake --build $(ROOT)/tools/compilers/ps2recomp/out --target ps2_runtime -j8
test: all
	$(PROBE)
probe: all
	$(PROBE) "$(abspath $(ELF))" "$(abspath $(ROOT)/disc)"
game: all
	$(GAME)

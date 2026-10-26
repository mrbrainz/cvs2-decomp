# Uses the existing runtime and shim archive; never configures/downloads tools.
ROOT := ../..
.PHONY: all test probe runtime
all:
	cd $(ROOT) && python3 tools/recomp_build.py $(if $(GENERATED),--generated "$(abspath $(GENERATED))",)
runtime:
	cmake --build $(ROOT)/tools/compilers/ps2recomp/out --target ps2_runtime -j8
test: all
	../build/recomp/probe
probe: all
	../build/recomp/probe "$(abspath $(ROOT)/build/SLUS_202.46.elf)" "$(abspath $(ROOT)/disc)"

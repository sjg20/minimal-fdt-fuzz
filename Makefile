# SPDX-License-Identifier: GPL-2.0+

.PHONY: all runfuzz runfuzz-nocb runfuzz-abort seeds clean coverage coverage-html

LLVM_SUFFIX ?=
CORPUS_DIR ?= corpus/dtb

HARNESSES = fuzz_mfdt fuzz_mfdt_nocb fuzz_mfdt_abort
common_deps = minimal_fdt.h minimal_fdt.c Makefile

LLVM_OBJS = ./fuzz_mfdt -object=./fuzz_mfdt_nocb -object=./fuzz_mfdt_abort

SEED_DTS = $(wildcard seeds/*.dts)
SEED_DTB = $(SEED_DTS:seeds/%.dts=seeds/dtb/%.dtb) seeds/dtb/oversize.bin

all: $(HARNESSES)

runfuzz: fuzz_mfdt
	LLVM_PROFILE_FILE="cov/%p.profraw" afl-fuzz \
			  -i $(CORPUS_DIR) -o findings -- ./fuzz_mfdt

runfuzz-nocb: fuzz_mfdt_nocb
	LLVM_PROFILE_FILE="cov/%p.profraw" afl-fuzz \
			  -i $(CORPUS_DIR) -o findings-nocb -- ./fuzz_mfdt_nocb

runfuzz-abort: fuzz_mfdt_abort
	LLVM_PROFILE_FILE="cov/%p.profraw" afl-fuzz \
			  -i $(CORPUS_DIR) -o findings-abort -- ./fuzz_mfdt_abort

seeds: $(SEED_DTB)

seeds/dtb/%.dtb: seeds/%.dts | seeds/dtb
	dtc -q -I dts -O dtb -o $@ $<

seeds/dtb/oversize.bin: | seeds/dtb
	truncate -s 70000 $@

seeds/dtb:
	mkdir -p $@

$(HARNESSES): %: %.c $(common_deps)
	AFL_USE_ASAN=1 afl-clang-fast -o $@ $< \
	  -fsanitize=address,undefined -O2 -g \
	  -fprofile-instr-generate -fcoverage-mapping

clean:
	rm -rf cov/ seeds/dtb/
	rm -f $(HARNESSES)

define compute-coverage
	llvm-profdata${LLVM_SUFFIX} merge -sparse cov/*.profraw -o cov/merged.profdata && \
	llvm-cov${LLVM_SUFFIX} show $(LLVM_OBJS) \
	    -instr-profile=cov/merged.profdata \
	    -format=html \
	    -output-dir=cov/report \
	    -show-branches=count \
	    -show-line-counts-or-regions && \
	llvm-cov${LLVM_SUFFIX} report $(LLVM_OBJS) -instr-profile=cov/merged.profdata
endef

coverage: $(HARNESSES)
	$(compute-coverage)

coverage-html: $(HARNESSES)
	$(compute-coverage)
	xdg-open cov/report/index.html

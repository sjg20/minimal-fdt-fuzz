.PHONY: runfuzz clean coverage coverage-html

LLVM_SUFFIX ?=

deps = fuzz_mfdt.c minimal_fdt.h minimal_fdt.c Makefile

runfuzz: fuzz_mfdt
	LLVM_PROFILE_FILE="cov/%p.profraw" afl-fuzz \
			  -i corpus/dtb -o findings -- ./fuzz_mfdt

fuzz_mfdt: $(deps)
	AFL_USE_ASAN=1 afl-clang-fast -o $@ fuzz_mfdt.c \
	  -fsanitize=address,undefined -O2 -g \
	  -fprofile-instr-generate -fcoverage-mapping

clean:
	rm -rf cov/
	rm -f fuzz_mfdt

define compute-coverage
	llvm-profdata${LLVM_SUFFIX} merge -sparse cov/*.profraw -o cov/merged.profdata && \
	llvm-cov${LLVM_SUFFIX} show ./fuzz_mfdt \
	    -instr-profile=cov/merged.profdata \
	    -format=html \
	    -output-dir=cov/report \
	    -show-branches=count \
	    -show-line-counts-or-regions && \
	llvm-cov${LLVM_SUFFIX} report ./fuzz_mfdt -instr-profile=cov/merged.profdata
endef

coverage:
	$(compute-coverage)

coverage-html:
	$(compute-coverage)
	xdg-open cov/report/index.html

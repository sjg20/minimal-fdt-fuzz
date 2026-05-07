/*
 * AFL++ fuzzing harness for mfdt_parse with cb=NULL.
 *
 * Build:
 *   afl-clang-fast -o fuzz_mfdt_nocb fuzz_mfdt_nocb.c
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "minimal_fdt.h"
#include "minimal_fdt.c"

#ifndef __AFL_HAVE_MANUAL_CONTROL
#error harness supports only manual control
#endif

__AFL_FUZZ_INIT();

int main(int argc, char **argv)
{
	__AFL_INIT();
	const uint8_t *buf = __AFL_FUZZ_TESTCASE_BUF;

	while (__AFL_LOOP(10000)) {
		uint32_t len = (uint32_t)__AFL_FUZZ_TESTCASE_LEN;
		if (len == 0)
			continue;

		mfdt_parse(buf, len, NULL, NULL);
	}


	return 0;
}

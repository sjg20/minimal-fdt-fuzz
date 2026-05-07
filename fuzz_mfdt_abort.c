/*
 * AFL++ fuzzing harness for mfdt_parse with a callback that aborts.
 *
 * Build:
 *   afl-clang-fast -o fuzz_mfdt_abort fuzz_mfdt_abort.c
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

/* Use a code below -100 to avoid colliding with parser error codes. */
static int prop_cb(void *ctx, const char *name,
		   const uint8_t *value, uint32_t len)
{
	(void)ctx;
	(void)name;
	(void)value;
	(void)len;

	return -200;
}

__AFL_FUZZ_INIT();

int main(int argc, char **argv)
{
	__AFL_INIT();
	const uint8_t *buf = __AFL_FUZZ_TESTCASE_BUF;

	while (__AFL_LOOP(10000)) {
		uint32_t len = (uint32_t)__AFL_FUZZ_TESTCASE_LEN;
		if (len == 0)
			continue;

		mfdt_parse(buf, len, prop_cb, NULL);
	}


	return 0;
}

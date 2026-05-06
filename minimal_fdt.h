/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Minimal FDT parser for a constrained post-sign FIT trailer.
 *
 * The blob is expected to contain a single root node with properties
 * only - no sub-nodes, no phandles, no aliases.  This lets the parser
 * stay small and auditable.
 */

#ifndef MINIMAL_FDT_H
#define MINIMAL_FDT_H

#include <stdint.h>

/*
 * Error codes.  Numbers are chosen to match libfdt's (negated)
 * convention where the semantics overlap - see <libfdt.h>.  Codes
 * with no libfdt equivalent use values past FDT_ERR_MAX (19).
 */
#define MFDT_OK              0
#define MFDT_ERR_BADOFFSET  -4    /* property name offset OOB    */
#define MFDT_ERR_TRUNCATED  -8    /* blob too small, missing END */
#define MFDT_ERR_BADMAGIC   -9
#define MFDT_ERR_BADVERSION -10   /* version != 17               */
#define MFDT_ERR_BADSTRUCT  -11   /* tokens, nesting, root name  */
#define MFDT_ERR_BADLAYOUT  -12   /* bounds, overlap, totalsize  */
#define MFDT_ERR_ALIGNMENT  -19
#define MFDT_ERR_TOOLARGE   -50   /* blob exceeds MFDT_MAX_SIZE  */

/* Hard upper bound on trailer size (64 KB). */
#define MFDT_MAX_SIZE (64 * 1024)

/*
 * Callback fired once per property in the root node.  Return < 0 to
 * stop parsing; that value is propagated directly as the parse
 * return code - callbacks that want to avoid collision with parser
 * codes should use values below -100
 */
typedef int (*mfdt_prop_cb)(void *ctx, const char *name,
                            const uint8_t *value, uint32_t len);

/* Parse blob.  Returns MFDT_OK (0) on success, negative on failure. */
int mfdt_parse(const uint8_t *blob, uint32_t size,
               mfdt_prop_cb cb, void *cb_ctx);

/* Human-readable text for an error code. */
const char *mfdt_strerror(int err);

#endif /* MINIMAL_FDT_H */

#include "minimal_fdt.h"

const char *mfdt_strerror(int err)
{
	switch (err) {
	case MFDT_OK:             return "ok";
	case MFDT_ERR_BADOFFSET:  return "bad offset";
	case MFDT_ERR_TRUNCATED:  return "truncated";
	case MFDT_ERR_BADMAGIC:   return "bad magic";
	case MFDT_ERR_BADVERSION: return "bad version";
	case MFDT_ERR_BADSTRUCT:  return "bad structure";
	case MFDT_ERR_BADLAYOUT:  return "bad layout";
	case MFDT_ERR_ALIGNMENT:  return "alignment error";
	case MFDT_ERR_TOOLARGE:   return "blob too large";
	default:                  return "unknown error";
	}
}

#pragma once
#include "pgrm/head/impl/pm_include.h"

#if GHDV_OPERATING_SYSTEM == GHDV_OPERATING_SYSTEM_WINDOWS

uint64_t ghdv_utf32PathToOperatingSystemPath(struct ghdv_FileIO* fileIO);
#endif
#pragma once
#include "pgrm/head/gnrl/pg_universal.h"

struct ghdv_FileIO {
	FILE* GHDV_RESTRICT file;
	uint64_t pathsLength;
	uint64_t pathLength;
	uint32_t* GHDV_RESTRICT pathsUTF32;
	GHDV_CHAR* GHDV_RESTRICT pathsOperatingSystem;
};
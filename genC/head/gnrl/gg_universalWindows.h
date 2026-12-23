#pragma once
#include "pgrm/head/gnrl/pg_select.h"
#if GHDV_OPERATING_SYSTEM == GHDV_OPERATING_SYSTEM_WINDOWS
#include "windows.h"

#define GHDV_CHAR uint16_t
#define GHDV_FOPEN _wfopen
#define GHDV_RESTRICT __restrict
#endif
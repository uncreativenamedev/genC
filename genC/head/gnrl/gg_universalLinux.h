#pragma once
#include "pgrm/head/gnrl/pg_select.h"
#if GHDV_OPERATING_SYSTEM == GHDV_OPERATING_SYSTEM_LINUX

#define GHDV_CHAR uint8_t
#define GHDV_FOPEN fopen
#define GHDV_RESTRICT restrict
#endif
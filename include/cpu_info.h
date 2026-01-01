#ifndef CPU_H
#define CPU_H

#include <stdbool.h>
#include <stdint.h>

#include "cpu_feature_list.h"


enum CpuVendor {
	unknown = 0,
	amd,
	intel,
};


#define DEFINE_FEATURE_NAME(name) bool has_##name;
typedef struct {
	FOR_CPU_FEATURES_LIST( DEFINE_FEATURE_NAME )
} CpuFeatures;


typedef struct
{
	char vendor_string[13];  // 12 bytes + null terminator
	char processor_string[48];  // null-terminated on load
	enum CpuVendor vendor;
	uint32_t highest_function_id;
	uint32_t highest_ex_function_id;

	// cores / threads info

	bool has_hyperthreading;
	uint8_t logical_processors;
	uint8_t cores;

	// useful function return values

	uint32_t f_1_ecx;
	uint32_t f_1_edx;
	uint32_t f_7_ebx;
	uint32_t f_7_ecx;
	uint32_t f_81_ecx;
	uint32_t f_81_edx;

	// instruction set feature flags

	CpuFeatures features;
} CpuInfo;


void cpu_info_init(CpuInfo* cpu_info);
void cpu_info_get_all(CpuInfo* cpu_info);
void cpu_info_get_max_functions(CpuInfo* cpu_info);
void cpu_info_get_vendor(CpuInfo* cpu_info);
void cpu_info_get_processor(CpuInfo* cpu_info);
void cpu_info_get_features(CpuInfo* cpu_info);
void cpu_info_get_logical_processors(CpuInfo* cpu_info);


#endif  // CPU_H

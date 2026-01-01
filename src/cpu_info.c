#include "cpu_info.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "cpuid.h"


void cpu_info_init(CpuInfo* cpu_info);
void cpu_info_get_all(CpuInfo* cpu_info);
void cpu_info_get_max_functions(CpuInfo* cpu_info);
void cpu_info_get_vendor(CpuInfo* cpu_info);
void cpu_info_get_features(CpuInfo* cpu_info);


void cpu_info_init(CpuInfo* cpu_info)
{
	memset(cpu_info->vendor_string, 0, sizeof(cpu_info->vendor_string));
	memset(cpu_info->processor_string, 0, sizeof(cpu_info->processor_string));
	cpu_info->vendor = unknown;
	cpu_info->highest_function_id = 0;
	cpu_info->highest_ex_function_id = 0;
	
	cpu_info->has_hyperthreading = false;
	cpu_info->logical_processors = 0;
	cpu_info->cores = 0;

	cpu_info->f_1_ecx = 0;
	cpu_info->f_1_edx = 0;
	cpu_info->f_7_ebx = 0;
	cpu_info->f_7_ecx = 0;
	cpu_info->f_81_ecx = 0;
	cpu_info->f_81_edx = 0;

	memset(&cpu_info->features, 0, sizeof(cpu_info->features));
}

void cpu_info_get_all(CpuInfo* cpu_info)
{
	cpu_info_get_max_functions(cpu_info);
	cpu_info_get_vendor(cpu_info);
	cpu_info_get_processor(cpu_info);
	cpu_info_get_features(cpu_info);
	cpu_info_get_logical_processors(cpu_info);
}


void cpu_info_get_max_functions(CpuInfo* cpu_info)
{
	// Get highest non-extended ID
	uint32_t eax, ebx, ecx, edx;
	get_cpuid(0, &eax, &ebx, &ecx, &edx);
	cpu_info->highest_function_id = eax;

	// Get highest extended ID
	get_cpuid(0x80000000, &eax, &ebx, &ecx, &edx);
	cpu_info->highest_ex_function_id = eax;
}

void cpu_info_get_vendor(CpuInfo* cpu_info)
{
	// Standard function 0, load processor vendor
	uint32_t eax, ebx, ecx, edx;
	get_cpuid(0, &eax, &ebx, &ecx, &edx);

	// Vendor string is loaded in ebx:edx:ecx
	uint32_t* vendor = (uint32_t*)cpu_info->vendor_string;
	vendor[0] = ebx;
	vendor[1] = edx;
	vendor[2] = ecx;

	if (strncmp(cpu_info->vendor_string, "AuthenticAMD", sizeof(cpu_info->vendor_string)) == 0) {
		cpu_info->vendor = amd;
	}
	else if (strncmp(cpu_info->vendor_string, "GenuineIntel", sizeof(cpu_info->vendor_string)) == 0) {
		cpu_info->vendor = intel;
	}
	else {
		cpu_info->vendor = unknown;
	}

	// null terminator
	cpu_info->vendor_string[12] = '\0';
}

void cpu_info_get_processor(CpuInfo* cpu_info)
{
	const uint32_t EXTENDED_BASE = 0x80000000;

	if (cpu_info->highest_ex_function_id >= EXTENDED_BASE + 4u) {
		uint32_t eax, ebx, ecx, edx;
		
		for (uint32_t i = 0; i <= 2; i++) {
			uint32_t function = EXTENDED_BASE + 2u + i;
			get_cpuid(function, &eax, &ebx, &ecx, &edx);

			uint32_t* ptr = (uint32_t*)cpu_info->processor_string;
			ptr += i * 4;
			*ptr++ = eax;
			*ptr++ = ebx;
			*ptr++ = ecx;
			*ptr++ = edx;
		}
	}
}

void cpu_info_get_features(CpuInfo* cpu_info)
{
	uint32_t eax, ebx, ecx, edx;

	// Function 1 features
	if (cpu_info->highest_function_id >= 1) {
		get_cpuid(1, &eax, &ebx, &ecx, &edx);
		cpu_info->f_1_ecx = ecx;
		cpu_info->f_1_edx = edx;
	}

	// Function 7 features
	if (cpu_info->highest_function_id >= 7) {
		get_cpuid(7, &eax, &ebx, &ecx, &edx);
		cpu_info->f_7_ebx = ebx;
		cpu_info->f_7_ecx = ecx;
	}

	// Extended function features
	if (cpu_info->highest_ex_function_id >= 0x80000001) {
		get_cpuid(0x80000001, &eax, &ebx, &ecx, &edx);
		cpu_info->f_81_ecx = ecx;
		cpu_info->f_81_edx = edx;
	}


	cpu_info->features.has__3DNow    = cpu_info->f_81_ecx & 1 << 31;
	cpu_info->features.has__3DNowExt = cpu_info->f_81_edx & 1 << 30;

	cpu_info->features.has_ABM  = cpu_info->f_81_ecx & 1 << 5;
	cpu_info->features.has_ADX  = cpu_info->f_7_ebx  & 1 << 19;
	cpu_info->features.has_AES  = cpu_info->f_1_ecx  & 1 << 25;

	cpu_info->features.has_AVX      = cpu_info->f_1_ecx & 1 << 28;
	cpu_info->features.has_AVX2     = cpu_info->f_7_ebx & 1 << 5;
	cpu_info->features.has_AVX512BW = cpu_info->f_7_ebx & 1 << 30;
	cpu_info->features.has_AVX512CD = cpu_info->f_7_ebx & 1 << 28;
	cpu_info->features.has_AVX512DQ = cpu_info->f_7_ebx & 1 << 17;
	cpu_info->features.has_AVX512F  = cpu_info->f_7_ebx & 1 << 16;
	cpu_info->features.has_AVX512VL = cpu_info->f_7_ebx & 1 << 31;

	cpu_info->features.has_BMI1 = cpu_info->f_7_ebx & 1 << 3;
	cpu_info->features.has_BMI2 = cpu_info->f_7_ebx & 1 << 8;
	cpu_info->features.has_F16C = cpu_info->f_1_ecx & 1 << 29;
	cpu_info->features.has_FMA  = cpu_info->f_1_ecx & 1 << 12;
	cpu_info->features.has_FMA4 = cpu_info->f_81_ecx & 1 << 16;

	// Random / cyptographic
	cpu_info->features.has_RDRAND = cpu_info->f_1_ecx & 1 << 30;
	cpu_info->features.has_RDSEED = cpu_info->f_7_ebx & 1 << 18;
	cpu_info->features.has_SHA    = cpu_info->f_7_ebx & 1 << 29;

	// SSE
	cpu_info->features.has_SSE   = cpu_info->f_1_edx & 1 << 25;
	cpu_info->features.has_SSE2  = cpu_info->f_1_edx & 1 << 26;
	cpu_info->features.has_SSE3  = cpu_info->f_1_ecx & 1 << 0;
	cpu_info->features.has_SSSE3 = cpu_info->f_1_ecx & 1 << 9;
	cpu_info->features.has_SSE4A = cpu_info->f_81_ecx & 1 << 6;
	cpu_info->features.has_SSE41 = cpu_info->f_1_ecx & 1 << 19;
	cpu_info->features.has_SSE42 = cpu_info->f_1_ecx & 1 << 20;
}

void cpu_info_get_logical_processors(CpuInfo* cpu_info)
{
	uint32_t eax, ebx, ecx, edx;

	if (cpu_info->vendor == amd) {
		if (cpu_info->highest_ex_function_id >= 0x80000008) {
			get_cpuid(0x80000008, &eax, &ebx, &ecx, &edx);
			uint8_t nc = ecx & 0xFF;
			cpu_info->logical_processors = nc + 1;
		}
	}
	else if (cpu_info->vendor == intel) {
		if (cpu_info->highest_ex_function_id >= 0x0000001F) {
			get_cpuidex(0x0B, 1, &eax, &ebx, &ecx, &edx);
			cpu_info->logical_processors = ebx & 0x0000FFFF;
		}
	}
	else {
		// unknown vendor, set to zero
		cpu_info->logical_processors = 0;
	}

	cpu_info->has_hyperthreading = cpu_info->f_1_edx & 1 << 28;
	if (cpu_info->has_hyperthreading) {
		cpu_info->cores = cpu_info->logical_processors / 2;
	}
	else {
		cpu_info->cores = cpu_info->logical_processors;
	}
}

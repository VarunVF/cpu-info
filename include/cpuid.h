#ifndef CPUID_H
#define CPUID_H

#include <stdint.h>


void get_cpuid(
	uint32_t function_id,
	uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx
);

void get_cpuidex(
	uint32_t function_id,
	uint32_t subfunction_id,
	uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx
);


#endif  // CPUID_H

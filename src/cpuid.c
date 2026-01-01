#include "cpuid.h"

#include <stdint.h>
#include <stdio.h>

#ifdef _MSC_VER
#	include <intrin.h>
#endif // _MSC_VER


void get_cpuid(uint32_t function_id, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx);
void get_cpuidex(uint32_t function_id, uint32_t subfunction_id, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx);
void get_cpuidex_msvc(uint32_t function_id, uint32_t subfunction_id, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx);


void get_cpuid(uint32_t function_id, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx)
{
	get_cpuidex(function_id, 0, eax, ebx, ecx, edx);
}

void get_cpuidex(uint32_t function_id, uint32_t subfunction_id, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx)
{
#ifdef _MSC_VER
	get_cpuidex_msvc(function_id, subfunction_id, eax, ebx, ecx, edx);
#else
	fprintf(stderr, "Unknown platform, cannot call CPUID.\n");
#endif  // _MSC_VER
}


void get_cpuidex_msvc(uint32_t function_id, uint32_t subfunction_id, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx)
{
	uint32_t cpu_info[4];
	__cpuidex(cpu_info, function_id, subfunction_id);  // msvc compiler intrinsic
	*eax = cpu_info[0];
	*ebx = cpu_info[1];
	*ecx = cpu_info[2];
	*edx = cpu_info[3];
}

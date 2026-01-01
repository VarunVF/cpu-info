#include <stdio.h>
#include <stdint.h>

#include "cpu_info.h"
#include "cpu_has_feature.h"


void print_feature_info(const CpuInfo* cpu_info)
{
#define PRINT_FEATURE(feature)								\
	if (cpu_info_has_##feature(cpu_info)) {					\
		printf("Feature %s: supported\n", #feature);		\
	} else {												\
		printf("Feature %s: NOT supported\n", #feature);	\
	}

	FOR_CPU_FEATURES_LIST( PRINT_FEATURE )
}


int main(int argc, char* argv[])
{
	CpuInfo cpu_info;
	cpu_info_init(&cpu_info);
	cpu_info_get_all(&cpu_info);

	printf("CPU vendor: %s\n", cpu_info.vendor_string);
	printf("CPU processor: %s\n", cpu_info.processor_string);
	printf("Logical processors: %i\n", cpu_info.logical_processors);
	printf("Cores: %i\n", cpu_info.cores);
	print_feature_info(&cpu_info);

	return 0;
}

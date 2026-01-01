#include "cpu_has_feature.h"
#include "cpu_feature_list.h"


#define DEFINE_CPU_INFO_HAS_FEATURE(feature)			\
	bool cpu_info_has_##feature(CpuInfo* cpu_info) {	\
		return cpu_info->features.has_##feature;		\
	}

FOR_CPU_FEATURES_LIST( DEFINE_CPU_INFO_HAS_FEATURE )

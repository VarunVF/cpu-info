#ifndef CPU_HAS_FEATURE_H
#define CPU_HAS_FEATURE_H

#include "cpu_info.h"
#include "cpu_feature_list.h"


#define DECLARE_CPU_INFO_HAS_FEATURE(feature) bool cpu_info_has_##feature (const CpuInfo* cpu_info);
FOR_CPU_FEATURES_LIST( DECLARE_CPU_INFO_HAS_FEATURE )


#endif  // CPU_HAS_FEATURE_H

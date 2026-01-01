cmake_minimum_required(VERSION 3.10)
project(cpu_info)

add_executable(cpu_info
	"src/main.c"
	"src/cpuid.c"
	"src/cpu_info.c"
	"src/cpu_has_feature.c")

target_include_directories(cpu_info PRIVATE
	"include/"
)

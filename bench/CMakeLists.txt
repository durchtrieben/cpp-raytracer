add_executable(rt_bench bench_main.cpp)
target_link_libraries(rt_bench PRIVATE rt rt_build_flags benchmark::benchmark_main)

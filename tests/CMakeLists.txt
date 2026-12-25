add_executable(rt_tests
    camera_test.cpp
    image_test.cpp
    material_test.cpp
    options_test.cpp
    renderer_test.cpp
    scene_test.cpp
    vec3_test.cpp)
target_link_libraries(rt_tests PRIVATE rt rt_build_flags GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(rt_tests PROPERTIES TIMEOUT 30)

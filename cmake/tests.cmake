if(BUILD_TESTS)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/b66cffcd5f5d6ee34a4f96d57bf016d9a22cb023.zip
    )

    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(miniGIS_tests)

    target_sources(miniGIS_tests PRIVATE FILE_SET CXX_MODULES FILES
        src/test/test-base.cppm
        src/test/test-table.cppm
        src/test/test-throwing.cppm
        src/test/math/test-math_area.cppm
        src/test/math/test-math_distance.cppm
        src/test/math/test-math_intersection.cppm
        src/test/math/test-math_orientation.cppm
        src/test/math/test-math_predicates.cppm
        src/test/math/test-math_vectorops.cppm
        src/test/math/test-math_angles.cppm
        src/test/types/test-types_matrix3.cppm
        src/test/types/test-types_point.cppm
        src/test/types/test-types_vec2.cppm
        src/test/types/test-types_segment.cppm
        src/test/types/test-types_render.cppm
        src/test/compare/test-compare.cppm
        src/test/doc/test-doc.cppm
        src/test/camera/test-camera.cppm
        src/test/visit/test-visit.cppm
        src/test/input/test-input.cppm
        src/test/converter/test-converter_wkbtogeometry.cppm
        src/test/converter/test-converter_geometrytowkb.cppm
        src/test/converter/test-converter_wkbequivalent.cppm
    )

    target_precompile_headers(miniGIS_tests PRIVATE
        <gtest/gtest.h>
    )

    target_link_libraries(miniGIS_tests PRIVATE
        miniGIS_core
        miniGIS_options
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(miniGIS_tests)
endif()

cmake_minimum_required(VERSION 3.16)

project(credit_student_management LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_QT_APP "Build the native Qt Widgets desktop application" ON)

add_library(credit_backend_core STATIC
    backend/src/functions/HamUndo.cpp
    backend/src/functions/HamMonHoc.cpp
    backend/src/functions/HamLopTinChi.cpp
    backend/src/functions/HamLop.cpp
    backend/src/functions/HamSinhVien.cpp
    backend/src/functions/HamDangKy.cpp
    backend/src/functions/HamDiem.cpp
    backend/src/file/XuLyTep.cpp
    backend/src/utils/Utils.cpp
)
set_target_properties(credit_backend_core PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
target_include_directories(credit_backend_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/backend/src"
)

if(MSVC)
    target_compile_options(credit_backend_core PRIVATE /W4 /utf-8)
else()
    target_compile_options(credit_backend_core PRIVATE -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

include(CTest)

if(BUILD_QT_APP)
    add_subdirectory(frontend/qt)
endif()

if(BUILD_TESTING)
    add_executable(test_undo tests/cpp/test_undo.cpp)
    target_link_libraries(test_undo PRIVATE credit_backend_core)
    add_test(NAME test_undo COMMAND test_undo)

    add_executable(test_score tests/cpp/test_score.cpp)
    target_link_libraries(test_score PRIVATE credit_backend_core)
    add_test(NAME test_score COMMAND test_score)
    add_executable(test_student_sorting tests/cpp/test_student_sorting.cpp)
    target_link_libraries(test_student_sorting PRIVATE credit_backend_core)
    add_test(NAME test_student_sorting COMMAND test_student_sorting)
    add_executable(test_list_exports tests/cpp/test_list_exports.cpp)
    target_link_libraries(test_list_exports PRIVATE credit_backend_core)
    add_test(NAME test_list_exports COMMAND test_list_exports)
    add_executable(test_utils tests/cpp/test_utils.cpp)
    target_link_libraries(test_utils PRIVATE credit_backend_core)
    if(MSVC)
        target_compile_options(test_utils PRIVATE /utf-8)
    endif()
    add_test(NAME test_utils COMMAND test_utils)

    add_executable(test_mon_hoc tests/cpp/test_subject.cpp)
    target_link_libraries(test_mon_hoc PRIVATE credit_backend_core)
    add_test(NAME test_mon_hoc COMMAND test_mon_hoc)

    add_executable(test_lop_tin_chi tests/cpp/test_credit_class.cpp)
    target_link_libraries(test_lop_tin_chi PRIVATE credit_backend_core)
    add_test(NAME test_lop_tin_chi COMMAND test_lop_tin_chi)

    add_executable(test_lop_sinh_vien tests/cpp/test_student.cpp)
    target_link_libraries(test_lop_sinh_vien PRIVATE credit_backend_core)
    add_test(NAME test_lop_sinh_vien COMMAND test_lop_sinh_vien)

    add_executable(test_dang_ky tests/cpp/test_registration.cpp)
    target_link_libraries(test_dang_ky PRIVATE credit_backend_core)
    add_test(NAME test_dang_ky COMMAND test_dang_ky)


endif()

find_package(Qt6 6.6 REQUIRED COMPONENTS Widgets Svg SvgWidgets)

add_library(credit_qt_frontend STATIC
    MainWindow.cpp MainWindow.h
    Widgets.cpp Widgets.h
    CatalogPages.cpp CatalogPages.h
    AcademicPages.cpp AcademicPages.h
)
set_target_properties(credit_qt_frontend PROPERTIES AUTOMOC ON)
target_link_libraries(credit_qt_frontend PUBLIC credit_backend_core
    Qt6::Widgets Qt6::Svg Qt6::SvgWidgets)
target_compile_definitions(credit_qt_frontend PUBLIC
    QLTC_SOURCE_DATA_DIR="${PROJECT_SOURCE_DIR}/backend/data")
if(MSVC)
    target_compile_options(credit_qt_frontend PUBLIC /utf-8)
endif()

set(resource_dir "${CMAKE_CURRENT_SOURCE_DIR}/../resources")
set(assets
    styles/ptit.qss
    icons/building.svg icons/chevron_down.svg icons/chevron_right.svg
    icons/chevron_up.svg icons/delete.svg icons/edit.svg
    icons/erp_book.svg icons/erp_calendar.svg icons/erp_chart.svg
    icons/erp_chevron.svg icons/erp_graduation.svg icons/erp_pencil.svg
    icons/erp_users.svg icons/home.svg icons/info.svg
    icons/plus.svg icons/prohibited.svg icons/search.svg
    icons/undo.svg icons/warning.svg
)
list(TRANSFORM assets PREPEND "${resource_dir}/")

qt_add_executable(credit_student_management WIN32 main.cpp)
target_link_libraries(credit_student_management PRIVATE credit_qt_frontend)
qt_add_resources(credit_student_management ptit
    PREFIX "/ptit" BASE "${resource_dir}"
    FILES ${assets})

if(BUILD_TESTING)
    qt_add_executable(test_qt_smoke QtSmokeTest.cpp)
    target_link_libraries(test_qt_smoke PRIVATE credit_qt_frontend)
    qt_add_resources(test_qt_smoke ptit_smoke
        PREFIX "/ptit" BASE "${resource_dir}"
        FILES ${assets})
    add_test(NAME test_qt_smoke COMMAND test_qt_smoke)
    set_tests_properties(test_qt_smoke PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 45)
endif()

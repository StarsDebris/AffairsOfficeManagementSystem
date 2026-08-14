cmake_minimum_required(VERSION 3.16)
project(DutyScheduler VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── 本机路径配置 ─────────────────────────────
# 复制 local_paths.cmake.example 为 local_paths.cmake 并改成自己的 SDK 路径。
# local_paths.cmake 已被 .gitignore 忽略，不会提交到仓库。
if(EXISTS "${CMAKE_SOURCE_DIR}/local_paths.cmake")
    include(${CMAKE_SOURCE_DIR}/local_paths.cmake)
endif()

if(NOT DEFINED ENV{QT_DIR})
    message(FATAL_ERROR "请设置 QT_DIR：在 local_paths.cmake 中配置，或设置环境变量 QT_DIR")
endif()
if(NOT DEFINED ENV{MYSQL_DIR})
    message(FATAL_ERROR "请设置 MYSQL_DIR：在 local_paths.cmake 中配置，或设置环境变量 MYSQL_DIR")
endif()

set(CMAKE_PREFIX_PATH "$ENV{QT_DIR}")
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql PrintSupport Svg Test)

qt_standard_project_setup()

# ── 核心层源码（数据库 + 工具），主程序与测试程序共用 ──
set(CORE_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/ConnectionPool.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/StudentDAO.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/CourseDAO.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/DutySlotDAO.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/AssignmentDAO.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/AuditDAO.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/UserDAO.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/ConnectionGuard.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/qsql_mysql_driver.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/DateUtils.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/StringUtils.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/FileUtils.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/DbConfig.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/PasswordUtils.cpp
)

set(CORE_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/ConnectionPool.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/StudentDAO.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/CourseDAO.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/DutySlotDAO.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/AssignmentDAO.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/AuditDAO.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/UserDAO.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/ConnectionGuard.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database/qsql_mysql_p.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Student.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Course.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/models/DutySlot.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Assignment.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/models/User.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/Constants.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/DateUtils.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/StringUtils.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/FileUtils.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/DbConfig.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/PasswordUtils.h
)

set(SOURCES
    src/main.cpp
    ${CORE_SOURCES}

    # App
    src/app/Application.cpp
    
    # Import
    src/import/CsvImporter.cpp
    src/import/CsvValidator.cpp

    # Export
    src/export/PdfExporter.cpp
    src/export/ExcelExporter.cpp
    src/export/ExportManager.cpp

    # UI - Main
    src/ui/MainWindow.cpp
    src/ui/SchedulerView.cpp

    # UI - Pages
    src/ui/page/LoginPage.cpp
    src/ui/page/SettingsPage.cpp
    src/ui/page/UserManagementPage.cpp
    src/ui/page/UserProfilePage.cpp

    # UI - Widgets
    src/ui/widgets/WeekNavigator.cpp
    src/ui/widgets/DutyScheduleModel.cpp

    # UI - Panels
    src/ui/panels/StudentPanel.cpp
    src/ui/panels/DetailPanel.cpp

    # UI - Dialogs
    src/ui/dialogs/ImportDialog.cpp
    src/ui/dialogs/ExportDialog.cpp
    src/ui/dialogs/SlotDetailDialog.cpp
    src/ui/dialogs/StudentEditDialog.cpp
    src/ui/dialogs/UserEditDialog.cpp

    # UI - Theme
    src/ui/theme/ThemeManager.cpp

    # Utils
    src/utils/DateUtils.cpp
    src/utils/StringUtils.cpp
    src/utils/FileUtils.cpp
    src/utils/DbConfig.cpp
    src/utils/PasswordUtils.cpp
    
    # Resources
    resources/resources.qrc
    ${CMAKE_CURRENT_SOURCE_DIR}/resources/app_icon.rc
)

set(HEADERS
    ${CORE_HEADERS}
    src/app/Application.h
    src/import/CsvImporter.h
    src/import/CsvValidator.h
    src/export/PdfExporter.h
    src/export/ExcelExporter.h
    src/export/ExportManager.h
    src/ui/MainWindow.h
    src/ui/SchedulerView.h
    src/ui/page/LoginPage.h
    src/ui/page/SettingsPage.h
    src/ui/page/UserManagementPage.h
    src/ui/page/UserProfilePage.h
    src/ui/widgets/WeekNavigator.h
    src/ui/widgets/DutyScheduleModel.h
    src/ui/panels/StudentPanel.h
    src/ui/panels/DetailPanel.h
    src/ui/dialogs/ImportDialog.h
    src/ui/dialogs/ExportDialog.h
    src/ui/dialogs/SlotDetailDialog.h
    src/ui/dialogs/StudentEditDialog.h
    src/ui/dialogs/UserEditDialog.h
    src/ui/theme/ThemeManager.h
)

qt_add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
)

set(QT6_INC "$ENV{QT_DIR}/include")

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    "$ENV{MYSQL_DIR}/include"
    "${QT6_INC}/QtSql/6.10.3"
    "${QT6_INC}/QtCore/6.10.3"
    "${QT6_INC}/QtCore/6.10.3/QtCore"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Sql
    Qt6::PrintSupport
    Qt6::Svg
    "$ENV{MYSQL_DIR}/lib/libmysql.lib"
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    QT_PLUGIN
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
    RC_ICONS "resources/icons/app.ico"
)

if (WIN32 AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(DEBUG_SUFFIX)
    if (MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif ()
    set(QT_INSTALL_PATH "${CMAKE_PREFIX_PATH}")
    if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
        set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
            set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        endif ()
    endif ()
    if (EXISTS "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
    endif ()
    foreach (QT_LIB Core Gui Widgets Sql PrintSupport Svg)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            "${QT_INSTALL_PATH}/bin/Qt6${QT_LIB}${DEBUG_SUFFIX}.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
    endforeach (QT_LIB)
    # SVG 图标渲染插件
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/imageformats/")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "${QT_INSTALL_PATH}/plugins/imageformats/qsvg${DEBUG_SUFFIX}.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/imageformats/")
endif ()

# ── 安装规则 ──────────────────────────────
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
install(DIRECTORY resources/templates/ DESTINATION share/DutyScheduler/templates)
install(DIRECTORY sql/ DESTINATION share/DutyScheduler/sql)

# ── 测试 ──
enable_testing()
add_subdirectory(tests)

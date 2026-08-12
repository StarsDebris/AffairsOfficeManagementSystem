# =============================================================
# 测试程序：连接池 / DAO / 乐观锁
# 依赖本地 MySQL（先执行 init_db.bat 初始化数据库）
# =============================================================

qt_add_executable(DutySchedulerTests
    test_main.cpp
    test_connection_pool.cpp
    test_dao.cpp
    test_optimistic_lock.cpp
    ${CORE_SOURCES}
    ${CORE_HEADERS}
)

target_include_directories(DutySchedulerTests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    "$ENV{MYSQL_DIR}/include"
    "${QT6_INC}/QtSql/6.10.3"
    "${QT6_INC}/QtCore/6.10.3"
    "${QT6_INC}/QtCore/6.10.3/QtCore"
)

target_link_libraries(DutySchedulerTests PRIVATE
    Qt6::Test
    Qt6::Core
    Qt6::Sql
    "$ENV{MYSQL_DIR}/lib/libmysql.lib"
)

# 编译 qsql_mysql_driver.cpp 需要 QT_PLUGIN（与主程序一致）
target_compile_definitions(DutySchedulerTests PRIVATE QT_PLUGIN)

# 输出到主 build 目录：与主程序共享 post-build 复制的 Qt DLL
set_target_properties(DutySchedulerTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# 复制 Qt6Test.dll（主程序的 post-build 不会复制它）
if (WIN32)
    add_custom_command(TARGET DutySchedulerTests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_PREFIX_PATH}/bin/Qt6Test.dll"
        "$<TARGET_FILE_DIR:DutySchedulerTests>")
endif()

add_test(NAME DutySchedulerTests COMMAND DutySchedulerTests)

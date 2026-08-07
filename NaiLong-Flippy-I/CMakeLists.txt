cmake_minimum_required(VERSION 3.19)
project(NaiLong-Flippy LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets  Multimedia)

qt_standard_project_setup()

# 使用 qt_add_resources 显式添加资源文件
qt_add_resources(APP_RESOURCES resources.qrc)

qt_add_executable(NaiLong-Flippy
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    ${APP_RESOURCES}   # 引用资源
    ${CMAKE_CURRENT_SOURCE_DIR}/app.rc
)

target_link_libraries(NaiLong-Flippy
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Multimedia
)

# 以下不变
install(TARGETS NaiLong-Flippy
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET NaiLong-Flippy
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
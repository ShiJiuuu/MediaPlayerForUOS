# 设置 CMake 最低版本要求
cmake_minimum_required(VERSION 3.16)

# 定义项目信息（修改项目名为MediaPlayer）
project(MediaPlayer VERSION 0.1 LANGUAGES CXX)

# 开启 Qt 的自动 UI、MOC 和 RCC 功能
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 Qt Widgets 和 Multimedia 模块
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)

# 定义项目源文件
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    T_Home.h T_Home.cpp
    T_TableViewModel.h T_TableViewModel.cpp
    T_BottomWidget.h T_BottomWidget.cpp
    ExitConfirmDialog.h ExitConfirmDialog.cpp
    ColorCircleWidget.h ColorCircleWidget.cpp
)

# 定义资源文件
set(PROJECT_RESOURCES
    include/ElaWidgetTools.qrc
    include/Res.qrc
)

# 根据 Qt 版本添加可执行文件（修改目标名为MediaPlayer）
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(MediaPlayer
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        ${PROJECT_RESOURCES}
    )
    # 若开发 Android 应用，可取消注释以下代码
    # set_property(TARGET MediaPlayer APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
    #              ${CMAKE_CURRENT_SOURCE_DIR}/android)
else()
    if(ANDROID)
        add_library(MediaPlayer SHARED
            ${PROJECT_SOURCES}
            ${PROJECT_RESOURCES}
        )
        # 若开发 Android 应用，可取消注释以下代码
        # set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(MediaPlayer
            ${PROJECT_SOURCES}
            ${PROJECT_RESOURCES}
        )
    endif()
endif()

# 添加头文件搜索路径
include_directories(
    include
)

# 定义自定义库路径
set(CUSTOM_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib)

# 链接 Qt 模块和自定义库（修改目标名为MediaPlayer）
target_link_libraries(MediaPlayer PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Multimedia
    ${CUSTOM_LIB_DIR}/libElaWidgetTools.a
)

# 设置 MACOSX_BUNDLE 相关属性（修改目标名为MediaPlayer）
if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.MediaPlayer)
endif()
set_target_properties(MediaPlayer PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# 安装目标（修改目标名为MediaPlayer）
include(GNUInstallDirs)
install(TARGETS MediaPlayer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# 若使用 Qt 6，完成可执行文件的最终设置（修改目标名为MediaPlayer）
if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(MediaPlayer)
endif()

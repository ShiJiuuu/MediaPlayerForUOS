cmake_minimum_required(VERSION 3.16)

project(DeepinMediaPlayer_V_test VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS MultimediaWidgets)
find_package(Qt6 REQUIRED COMPONENTS WebSockets)

INCLUDE_DIRECTORIES(
	${PROJECT_SOURCE_DIR}
)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(DeepinMediaPlayer_V_test
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        playbar.h playbar.cpp playbar.ui
        mytimeformater.h mytimeformater.cpp
        setting.h setting.cpp setting.ui
        playlist.h playlist.cpp playlist.ui
		grableprogressbar.h grableprogressbar.cpp
		shortcutkeyedititem.h shortcutkeyedititem.cpp shortcutkeyedititem.ui
		qss.qrc
        modelchat.h modelchat.cpp modelchat.ui
		icon.rc










    )

# Define target properties for Android with Qt 6 as:
#    set_property(TARGET DeepinMediaPlayer_V_test APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(DeepinMediaPlayer_V_test SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(DeepinMediaPlayer_V_test
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(DeepinMediaPlayer_V_test PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(DeepinMediaPlayer_V_test PUBLIC Qt::MultimediaWidgets)
target_link_libraries(DeepinMediaPlayer_V_test PRIVATE Qt6::WebSockets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.DeepinMediaPlayer_V_test)
endif()
set_target_properties(DeepinMediaPlayer_V_test PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS DeepinMediaPlayer_V_test
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(DeepinMediaPlayer_V_test)
endif()

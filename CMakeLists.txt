cmake_minimum_required(VERSION 3.19)
project(VRProject LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets OpenGLWidgets)
find_package(OpenGL REQUIRED)

qt_standard_project_setup()

qt_add_executable(VRProject
    WIN32 MACOSX_BUNDLE

    main.cpp

    vrwidget.cpp
    vrwidget.h

    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(VRProject
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::OpenGLWidgets
        OpenGL::GL
)

target_include_directories(VRProject PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

include(GNUInstallDirs)

install(TARGETS VRProject
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET VRProject
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})

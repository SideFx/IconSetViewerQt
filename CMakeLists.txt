cmake_minimum_required(VERSION 3.25)

set(PROJECT_NAME "IconSetViewerQt")
project(${PROJECT_NAME} LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network Svg SvgWidgets)
add_subdirectory("${CMAKE_SOURCE_DIR}/libiconset/cpp-client")

qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    iconsetapplication.h iconsetapplication.cpp
    dialogs.h dialogs.cpp
    constants.h
    conversions.h
    Info.plist.in
    app.icns
    app.ico
    appicon.rc
    appicon.rc
    models/treeviewmodel.h models/treeviewmodel.cpp
    layout.h
    jbpreferences.cpp jbpreferences.h
    models/tableviewmodel.h models/tableviewmodel.cpp
    sheets.h
    aboutdialog.cpp aboutdialog.h aboutdialog.ui
    thememanager.hpp
)

set_target_properties(IconSetViewerQt PROPERTIES AUTORCC ON)

target_sources(IconSetViewerQt
    PRIVATE
        assets.qrc
)

# Show below files in the QtCreator project tree
target_sources(${PROJECT_NAME} PRIVATE
    libiconset/cpp-client/jbgolib.hpp
    libiconset/cpp-client/jbparser.hpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt6::Network
        Qt6::Svg
        Qt6::SvgWidgets
)

if(APPLE)
    set(MACOSX_BUNDLE_ICON_FILE app.icns)
    set(APP_ICON "${CMAKE_SOURCE_DIR}/app.icns")
    set_source_files_properties(${APP_ICON} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        INSTALL_RPATH "@executable_path/../Frameworks"
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    )
endif()

add_dependencies(${PROJECT_NAME} LibIconSet)

install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

if(WIN32 OR LINUX)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${LIBICONSET_LIB}
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()

if(APPLE AND NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/debug_entitlements.plist
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://apple.com\">\n"
        "<plist version=\"1.0\">\n"
        "<dict>\n"
        "    <key>com.apple.security.get-task-allow</key>\n"
        "    <true/>\n"
        "</dict>\n"
        "</plist>\n"
    )
    get_filename_component(QT_BIN_DIR "${Qt6_DIR}/../../../bin" ABSOLUTE)
    find_program(MACDEPLOYQT macdeployqt6 HINTS "${QT_BIN_DIR}")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${LIBICONSET_LIB}"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/../Frameworks/"
    )
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${MACDEPLOYQT} "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>" -verbose=2
    )
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND codesign --force --deep --sign - --timestamp=none "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"
        COMMAND codesign --force --sign - --timestamp=none --entitlements
        ${CMAKE_CURRENT_BINARY_DIR}/debug_entitlements.plist "$<TARGET_FILE:${PROJECT_NAME}>"
    )
endif()

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()

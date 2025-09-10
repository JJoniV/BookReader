cmake_minimum_required(VERSION 3.16)
project(Soot VERSION 0.1 LANGUAGES CXX)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 REQUIRED COMPONENTS
    Widgets
    Pdf
    PdfWidgets
    Svg
)

find_package(Qt6 6.8 REQUIRED COMPONENTS
    Widgets
    Pdf
    PdfWidgets
    Svg
)

find_package(KF6 REQUIRED COMPONENTS IconThemes)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    buttontopenfile.h
    buttontopenfile.cpp
    draggablelabel.h
    draggablelabel.cpp
    #resources.qrc
)

qt_add_executable(Soot
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    mainarea.h mainarea.cpp
    bookchapteritem.h bookchapteritem.cpp
)

target_link_libraries(Soot PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Pdf
    Qt${QT_VERSION_MAJOR}::PdfWidgets
    Qt${QT_VERSION_MAJOR}::Svg
)

if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Soot)
endif()

set_target_properties(Soot PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Soot
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(Soot)

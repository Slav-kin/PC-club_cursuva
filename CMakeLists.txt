cmake_minimum_required(VERSION 3.19)
project(ArmPCClub LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql)

qt_standard_project_setup()

qt_add_executable(ArmPCClub
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    databasemanager.h
    databasemanager.cpp
    clientdialog.h
    clientdialog.cpp
    sessiondialog.h
    sessiondialog.cpp
    bookingdialog.cpp
    bookingdialog.h
    placedialog.cpp
    placedialog.h
    tarifdialog.h
    tarifdialog.cpp
    logger.h
    logger.cpp
)

target_link_libraries(ArmPCClub
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Sql
)

install(TARGETS ArmPCClub
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ArmPCClub
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

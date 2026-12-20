cmake_minimum_required(VERSION 3.16)
project(ChronoProjet LANGUAGES CXX)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_library(ChronoMVC STATIC
    controllers/Application.h
    controllers/HistoryController.cpp controllers/HistoryController.h
    controllers/TimerController.cpp controllers/TimerController.h
    controllers/ProjectController.cpp controllers/ProjectController.h
    models/HistoryModel.cpp models/HistoryModel.h
    models/Session.h models/Project.h models/Stopwatch.h
    services/StorageManager.cpp services/StorageManager.h
    services/AutoSaveService.h services/AtomicFile.h
    services/CsvExporter.cpp services/CsvExporter.h
    views/MainWindow.cpp views/MainWindow.h views/PageLayout.h
    views/HomeView.cpp views/HomeView.h
    views/ProjectsView.cpp views/ProjectsView.h
    views/HistoryView.cpp views/HistoryView.h)
target_include_directories(ChronoMVC PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(ChronoMVC PUBLIC cxx_std_17)
target_link_libraries(ChronoMVC PUBLIC Qt6::Widgets)
if(MSVC)
    target_compile_options(ChronoMVC PUBLIC /utf-8)
endif()
qt_add_executable(ChronoProjet WIN32 main.cpp)
target_link_libraries(ChronoProjet PRIVATE ChronoMVC)
qt_add_resources(ChronoProjet "icons"
    PREFIX "/"
    OPTIONS -no-compress
    FILES image/Letter-T-icon_34797.ico resources/styles.qss)
if(WIN32)
    enable_language(RC)
    target_sources(ChronoProjet PRIVATE ChronoProjet.rc)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(HistoryTest tests/HistoryTest.cpp)
    target_link_libraries(HistoryTest PRIVATE ChronoMVC)
    add_test(NAME HistoryTest COMMAND HistoryTest)
endif()

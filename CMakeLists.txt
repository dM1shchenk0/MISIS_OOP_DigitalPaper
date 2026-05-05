cmake_minimum_required(VERSION 3.28)
project(DigitalPaper)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "cmake")


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_CURRENT_SOURCE_DIR}/bin.dbg)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_CURRENT_SOURCE_DIR}/bin.rel)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_CURRENT_SOURCE_DIR}/bin.relwithdbg)

find_package(OpenCV REQUIRED)
find_package(Eigen3 CONFIG REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

include_directories(digitalpaper)

add_subdirectory(digitalpaper)

install(TARGETS digpaper
        RUNTIME DESTINATION bin
        BUNDLE DESTINATION bin
)

install(TARGETS task
        RUNTIME DESTINATION bin
        BUNDLE DESTINATION bin
)

install(FILES digitalpaper/digpaper/digpaper.h
        DESTINATION include
)

install(FILES digitalpaper/digpaper/Mesh/Mesh.h
        DESTINATION include/Mesh
)

install(FILES digitalpaper/digpaper/FeatureExtractor/FeatureExtractor.h
        DESTINATION include/FeatureExtractor
)

install(FILES digitalpaper/digpaper/Metrics/Metrics.h
        DESTINATION include/Metrics
)

install(FILES digitalpaper/digpaper/Optimizer/Optimizer.h
        DESTINATION include/Optimizer
)

install(FILES digitalpaper/digpaper/Dewarper/Dewarper.h
        DESTINATION include/Dewarper
)

install(FILES digitalpaper/digpaper/Utils/Utils.h
        DESTINATION include/Utils
)

install(DIRECTORY digitalpaper/data/input/
        DESTINATION share/input
        FILES_MATCHING PATTERN "*.jpg" PATTERN "*.json"
)


install(DIRECTORY digitalpaper/data/results/
        DESTINATION share/results
        FILES_MATCHING PATTERN "*.jpg" PATTERN "*.json"
)

install(DIRECTORY digitalpaper/data/test_results/
        DESTINATION share/test_results
        FILES_MATCHING PATTERN "*.jpg" PATTERN "*.json"
)


find_package(Doxygen)

if(DOXYGEN_FOUND)
    add_custom_target(doc
            COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
            WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
            COMMENT "Генерация Doxygen документации..."
            VERBATIM
    )
else()
    message(WARNING "Doxygen не найден! Цель 'doc' не создана.")
endif()


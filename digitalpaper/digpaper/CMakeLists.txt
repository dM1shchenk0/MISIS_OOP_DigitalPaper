add_subdirectory(Mesh)
add_subdirectory(FeatureExtractor)
add_subdirectory(Metrics)
add_subdirectory(Dewarper)
add_subdirectory(Optimizer)
add_subdirectory(Utils)

add_library(digpaper INTERFACE)

target_link_libraries(digpaper INTERFACE
        Mesh
        FeatureExtractor
        Metrics
        Optimizer
        Dewarper
        Utils
)
add_library(FeatureExtractor FeatureExtractor.h FeatureExtractor.cpp)
target_link_libraries(FeatureExtractor ${OpenCV_LIBS} )
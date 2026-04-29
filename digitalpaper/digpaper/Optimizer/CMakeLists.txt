add_library(Optimizer Optimizer.h Optimizer.cpp)
target_link_libraries(Optimizer ${OpenCV_LIBS} )
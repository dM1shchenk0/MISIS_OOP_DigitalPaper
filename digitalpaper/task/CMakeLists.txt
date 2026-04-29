add_executable(task main.cpp)
add_executable(test1 test1.cpp)
add_executable(test2 test2.cpp)
add_executable(test3 test3.cpp)

target_link_libraries(task ${OpenCV_LIBS} digpaper)
target_link_libraries(test1 ${OpenCV_LIBS} digpaper)
target_link_libraries(test2 ${OpenCV_LIBS} digpaper)
target_link_libraries(test3 ${OpenCV_LIBS} digpaper)
add_executable(image_server main.cpp)
target_link_libraries(image_server PRIVATE sockpp-static)
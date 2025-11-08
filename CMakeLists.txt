cmake_minimum_required(VERSION 3.10)
project(TodoApp)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find wxWidgets
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

# Add executable
add_executable(TodoApp TodoApp.cpp)

# Link wxWidgets
target_link_libraries(TodoApp ${wxWidgets_LIBRARIES})

# Set output directory
set_target_properties(TodoApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
cmake_minimum_required(VERSION 3.16)
project(triton_ov_extension)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenVINO REQUIRED COMPONENTS Runtime)

include_directories(include)

# Build Triton extension
add_library(triton_ov_extension SHARED
    src/triton_add_op.cpp
    src/triton_add_eval.cpp
    src/triton_extension.cpp
)

target_link_libraries(triton_ov_extension
    openvino::runtime
)

install(TARGETS triton_ov_extension
        LIBRARY DESTINATION lib
)

# Build IR generator
add_executable(build_ir src/build_ir.cpp)
target_link_libraries(build_ir
    triton_ov_extension
    openvino::runtime
)



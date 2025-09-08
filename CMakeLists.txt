cmake_minimum_required(VERSION 3.16)
project(PGramsMetrics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------
# Find Protobuf
# ---------------------------
find_package(Protobuf REQUIRED)
message(STATUS "Found Protobuf version: ${Protobuf_VERSION}")
message(STATUS "Protoc executable: ${Protobuf_PROTOC_EXECUTABLE}")

# ---------------------------
# Paths
# ---------------------------
set(PROTO_DIR ${CMAKE_SOURCE_DIR}/proto)
set(GENERATED_CPP_DIR ${CMAKE_SOURCE_DIR}/generated/cpp)
set(GENERATED_PY_DIR ${CMAKE_SOURCE_DIR}/generated/python)

file(MAKE_DIRECTORY ${GENERATED_CPP_DIR})
file(MAKE_DIRECTORY ${GENERATED_PY_DIR})

# ---------------------------
# Collect proto files
# ---------------------------
file(GLOB PROTO_FILES "${PROTO_DIR}/*.proto")

# ---------------------------
# Generate C++ Lite protobufs
# ---------------------------
add_custom_target(generate_cpp_proto ALL
        COMMAND ${Protobuf_PROTOC_EXECUTABLE}
        --proto_path=${PROTO_DIR}
        --cpp_out=lite:${GENERATED_CPP_DIR}
        ${PROTO_FILES}
        COMMENT "Generating C++ Lite protobufs"
)

# ---------------------------
# Generate Python protobufs
# ---------------------------
add_custom_target(generate_python_proto ALL
        COMMAND ${Protobuf_PROTOC_EXECUTABLE}
        --proto_path=${PROTO_DIR}
        --python_out=${GENERATED_PY_DIR}
        ${PROTO_FILES}
        COMMENT "Generating Python protobufs"
)

# ---------------------------
# Add C++ library
# ---------------------------
add_subdirectory(cpp)

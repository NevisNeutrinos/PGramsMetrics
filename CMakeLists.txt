#cmake_minimum_required(VERSION 3.16)
#project(pgrams_metrics_all LANGUAGES CXX)
#
#set(CMAKE_CXX_STANDARD 17)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)
#
## Protobuf dependency
#find_package(Protobuf 6.32.0 REQUIRED)
#message(STATUS "Found Protobuf version: ${Protobuf_VERSION}")
#
## Where to generate protobuf files
#set(GENERATED_CPP_DIR ${CMAKE_BINARY_DIR}/generated/cpp)
#set(GENERATED_PY_DIR ${CMAKE_BINARY_DIR}/generated/python)
#
#file(GLOB PROTO_FILES "${CMAKE_SOURCE_DIR}/proto/*.proto")
#
## ---------------------------
## 1. Generate C++ protobufs
## ---------------------------
#protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILES})
#
## Copy generated headers/cc to build dir (optional)
#file(MAKE_DIRECTORY ${GENERATED_CPP_DIR})
#foreach(f ${PROTO_HDRS} ${PROTO_SRCS})
#    configure_file(${f} ${GENERATED_CPP_DIR} COPYONLY)
#endforeach()
#
## ---------------------------
## 2. Add C++ subdirectory
## ---------------------------
#add_subdirectory(cpp)
#
## ---------------------------
## 3. Generate Python protobufs
## ---------------------------
#find_program(PROTOC_EXECUTABLE protoc REQUIRED)
#if(PROTOC_EXECUTABLE)
#    file(MAKE_DIRECTORY ${GENERATED_PY_DIR})
#    foreach(f ${PROTO_FILES})
#        get_filename_component(fname ${f} NAME)
#        set(out_file "${GENERATED_PY_DIR}/${fname}_pb2.py")
#        list(APPEND GENERATED_PY_FILES ${out_file})
#        add_custom_command(
#                OUTPUT ${out_file}
#                COMMAND ${PROTOC_EXECUTABLE}
#                --proto_path=${CMAKE_SOURCE_DIR}/proto
#                --python_out=${GENERATED_PY_DIR}
#                ${f}
#                DEPENDS ${f}
#                COMMENT "Generating Python protobuf: ${fname}"
#        )
#    endforeach()
#
#    add_custom_target(generate_python_proto ALL DEPENDS ${GENERATED_PY_FILES})
#endif()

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

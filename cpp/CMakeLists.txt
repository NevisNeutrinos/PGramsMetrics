## Collect generated protobuf sources
#file(GLOB PROTO_SRCS "${CMAKE_SOURCE_DIR}/generated/cpp/*.pb.cc")
#
#add_library(pgrams_metrics STATIC
#        ${PROTO_SRCS}                     # generated protobufs
#        ${CMAKE_CURRENT_SOURCE_DIR}/src/histogram_helper.cpp
#)
#
#target_include_directories(pgrams_metrics PUBLIC
#        ${CMAKE_CURRENT_SOURCE_DIR}/include       # helper headers
#        ${CMAKE_SOURCE_DIR}/generated/cpp        # protobuf headers
#)
#
#target_link_libraries(pgrams_metrics PUBLIC protobuf::libprotobuf-lite)
#
## Ensure protobufs are generated first
#add_dependencies(pgrams_metrics generate_cpp_proto)

# ---------------------------
# List generated protobuf sources explicitly
# ---------------------------
set(GENERATED_SRC
        ${GENERATED_CPP_DIR}/histogram.pb.cc
        ${GENERATED_CPP_DIR}/tpc_low_bandwidth.pb.cc
)

# Mark these sources as GENERATED so CMake doesn’t expect them at configure time
set_source_files_properties(${GENERATED_SRC} PROPERTIES GENERATED TRUE)

# ---------------------------
# Add library
# ---------------------------
add_library(pgrams_metrics STATIC
        ${GENERATED_SRC}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/histogram_helper.cpp
)

# Include directories
target_include_directories(pgrams_metrics PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include       # helper headers
        ${GENERATED_CPP_DIR}                       # protobuf headers
)

# Link against protobuf Lite
target_link_libraries(pgrams_metrics PUBLIC protobuf::libprotobuf-lite)

# Ensure protobufs are generated before building the library
add_dependencies(pgrams_metrics generate_cpp_proto)

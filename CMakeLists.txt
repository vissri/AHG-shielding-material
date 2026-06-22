cmake_minimum_required(VERSION 3.16)
project(ProtonScatterStack)

find_package(Geant4 REQUIRED ui_all vis_all)

include(${Geant4_USE_FILE})

file(GLOB sources
    ${PROJECT_SOURCE_DIR}/src/*.cc
)

file(GLOB headers
    ${PROJECT_SOURCE_DIR}/include/*.hh
)

add_executable(ProtonScatter main.cc ${sources} ${headers})
target_include_directories(ProtonScatter PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(ProtonScatter ${Geant4_LIBRARIES})

# Copy macro files to build directory
file(GLOB MACRO_FILES "${PROJECT_SOURCE_DIR}/macros/*.mac")
file(COPY ${MACRO_FILES} DESTINATION ${PROJECT_BINARY_DIR})

# Optional
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

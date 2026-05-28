cmake_minimum_required(VERSION 3.20)

project(ImageViewer)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Enable all compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
elseif(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
endif()

find_package(Qt6 COMPONENTS Core Widgets REQUIRED)

include_directories(src)

set(RESOURCES
    src/resources.qrc
)

qt6_add_resources(RESOURCE_FILES ${RESOURCES})

add_executable(${PROJECT_NAME} src/main.cpp src/MainWindow.cpp src/ImageViewer.cpp ${RESOURCE_FILES})

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core Qt6::Widgets )

set_target_properties(${PROJECT_NAME} PROPERTIES
    AUTOMOC ON
)

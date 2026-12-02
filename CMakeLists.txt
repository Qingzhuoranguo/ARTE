# ~/ARTE/CMakeLists.txt
cmake_minimum_required(VERSION 3.16)

add_compile_definitions(
    ARTE
    ARTE_VERSION=1
    ARTE_DEBUG
)

project(ARTE LANGUAGES CXX)

add_subdirectory(Common)
add_subdirectory(MessageSystem)

# add_subdirectory(Component)
# add_subdirectory(Core)
# add_subdirectory(Registry)
# add_subdirectory(Tests)
# add_subdirectory(Thirdparty)
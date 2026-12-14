# ~/ARTE/CMakeLists.txt
cmake_minimum_required(VERSION 3.16)

project(ARTE 
    VERSION 0.1.0
    LANGUAGES CXX
)


add_compile_definitions(
    ARTE_VERSION="${PROJECT_VERSION}"
    $<$<CONFIG:Debug>:DEBUG>
    $<$<CONFIG:Release>:ARTE_RELEASE>
)

add_subdirectory(Auth)
add_subdirectory(Common)
add_subdirectory(MessageSystem)

# add_subdirectory(Component)
# add_subdirectory(Core)
# add_subdirectory(Registry)
add_subdirectory(Tests)
# add_subdirectory(Thirdparty)
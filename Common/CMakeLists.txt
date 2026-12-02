# ~/ARTE/Common/CMakeLists.txt

add_library( arte_common INTERFACE )

target_include_directories(arte_common INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
# ~/ARTE/Common/CMakeLists.txt
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)


add_library( arte_common SHARED
    ${SOURCES}
)

target_include_directories(arte_common
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
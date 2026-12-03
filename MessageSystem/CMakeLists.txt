# ~/ARTE/MessageSystem/CMakeLists.txt

file(GLOB SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(arte_msgSys SHARED
    ${SOURCES}
)

target_include_directories(arte_msgSys
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)


target_link_libraries(arte_msgSys
    PUBLIC
        arte_common
)
# ~/ARTE/Thirdparty/aAuth/CMakeLists.txt
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)


add_library( aauth SHARED
    ${SOURCES}
)

target_include_directories(aauth
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(aauth
    PRIVATE
        DEVICE_ID_PATH=\"/etc/machine-id\"
)
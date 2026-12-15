# ~/ARTE/Auth/CMakeLists.txt
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)


add_library( Auth SHARED
    ${SOURCES}
)

target_include_directories(Auth
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(Auth
    PRIVATE
    ARTE_AUTH_PATH=\"/var/lib/\"
    DEVICE_ID_PATH=\"/etc/machine-id\"
)
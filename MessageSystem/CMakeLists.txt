# ~/ARTE/MessageSystem/CMakeLists.txt
add_library(arte_message_system SHARED
    src/messageSys.cpp
)

target_include_directories(arte_message_system
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(arte_message_system
    PUBLIC
        arte_common
)
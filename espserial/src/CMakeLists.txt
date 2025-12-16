cmake_minimum_required( VERSION 3.8.0 )
project(esp_ubus)

set(PROJ_NAME "esp_ubus")
set(INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/include")
set(SRC_DIR "${CMAKE_CURRENT_LIST_DIR}/src")

add_compile_options(-ggdb3)

file(GLOB SRC
    "${SRC_DIR}/*.c"
)

add_executable(
    ${PROJ_NAME}
        ${SRC}
)

target_link_libraries(
    ${PROJ_NAME}
    PUBLIC
        serialport
        cjson
        ubus
        ubox
        blobmsg_json
)

target_include_directories(
    ${PROJ_NAME}
    PUBLIC
        ${INCLUDE_DIR}
)

include(GNUInstallDirs)

install(TARGETS ${DEAMON_NAME} DESTINATION ${CMAKE_INSTALL_FULL_BINDIR})

project(firmware_graphs)

set(SOURCES
    src/graphs.c
    graphs_ra8875/src/graphs_ra8875.c
)

add_library(${PROJECT_NAME} STATIC ${SOURCES})

target_include_directories(${PROJECT_NAME}
    PUBLIC
        inc
        graphs_ra8875/inc
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        firmware_ra8875
)
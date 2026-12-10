project("lab06-var11-task1-tabulation")

include_directories(include)

file(GLOB SRC "src/*.c")

add_executable(${PROJECT_NAME} ${SRC})
target_link_libraries(${PROJECT_NAME} ${COMMON_DEPS})
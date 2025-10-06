cmake_minimum_required(VERSION 3.15)
project(book_catalog C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Источники библиотеки (ядро)
add_library(core_objs
    src/utils.c
    src/book.c
    src/catalog.c
    src/search.c
    src/ui.c
)

target_include_directories(core_objs PUBLIC include)

# Приложение
add_executable(book_catalog src/main.c)
target_link_libraries(book_catalog PRIVATE core_objs)

# Предупреждения
if (MSVC)
    target_compile_options(core_objs PRIVATE /W4)
    target_compile_options(book_catalog PRIVATE /W4)
else()
    target_compile_options(core_objs PRIVATE -Wall -Wextra -Wpedantic -O2)
    target_compile_options(book_catalog PRIVATE -Wall -Wextra -Wpedantic -O2)
endif()

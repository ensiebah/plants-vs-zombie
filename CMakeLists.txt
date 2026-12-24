cmake_minimum_required(VERSION 3.20)

project(ep1 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# مسیر raylib آماده
set(RAYLIB_PATH "${CMAKE_SOURCE_DIR}/raylib/raylib-5.5_win64_mingw-w64")

# فایل اجرایی
add_executable(ep1
    src/ep1.c
    src/background.c
    src/sun.c
    src/plants.c
    src/zombie_cutter.c
    src/shop.c
)

# include ها
target_include_directories(ep1 PRIVATE
    ${RAYLIB_PATH}/include
)

# lib ها
target_link_directories(ep1 PRIVATE
    ${RAYLIB_PATH}/lib
)

# لینک کتابخانه‌ها
target_link_libraries(ep1
    raylibdll
    winmm
    gdi32
    opengl32
)

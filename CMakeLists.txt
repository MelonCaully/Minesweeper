cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_TOOLCHAIN_FILE "D:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")

project(Minesweeper VERSION 1.0.0)
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)

add_executable(Minesweeper
  "main.cpp"
  "Globals.hpp"
  "Engine/Button.hpp"
  "Engine/Rectangle.hpp"
  "Engine/Image.hpp"
  "Engine/Text.hpp"
  "Engine/Window.hpp"
  "Engine/Random.hpp"
  "Minesweeper/UI.hpp"
  "Minesweeper/Grid.hpp"
  "Minesweeper/Cell.hpp"
  "Minesweeper/Cell.cpp"

  # Files that will be added later:
  # "Minesweeper/NewGameButton.hpp"
)

target_link_libraries(Minesweeper PRIVATE
  SDL2::SDL2
  SDL2_image::SDL2_image
  SDL2_ttf::SDL2_ttf
)

# Copy Assets to output directory
add_custom_command(
  TARGET Minesweeper POST_BUILD COMMAND
  ${CMAKE_COMMAND} -E copy_directory
      ${CMAKE_SOURCE_DIR}/Assets
      $<TARGET_FILE_DIR:Minesweeper>/Assets
)
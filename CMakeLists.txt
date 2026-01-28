cmake_minimum_required(VERSION 3.16)

project(REpaso3)

find_package(fmt CONFIG REQUIRED)
find_package(Stb REQUIRED)

#config MPI
set(MPI_ROOT "c:/oneAPI/mpi/latest")
set(MPI_INCLUDE "${MPI_ROOT}/include")
set(MPI_LIB "${MPI_ROOT}/lib")

include_directories(${MPI_INCLUDE})
include_directories(${Stb_INCLUDE_DIR}) # tenemos ddentro de esa carpeta extandar , estandar de C++/C


add_executable(rep3pp main_punto_punto.cpp filtro_suavidad.cpp)

target_link_libraries(rep3pp PRIVATE
    fmt::fmt
    ${MPI_LIB}/impi.lib) # errores en el .h si no encuentra esa configuracion

add_executable(rep3colec main_colectiva.cpp filtro_suavidad.cpp)

target_link_libraries(rep3colec PRIVATE
    fmt::fmt
    ${MPI_LIB}/impi.lib) # errores en el .h si no encuentra esa configuracion

# add_executable(fractal_colectiva main_fractal_colectiva.cpp fractal_mpi.cpp palette.cpp draw_text.cpp)

# target_link_libraries(fractal_colectiva PRIVATE
#     fmt::fmt
#     ${MPI_LIB}/impi.lib
#     Freetype::Freetype
#     SFML::Network SFML::Graphics SFML::Window SFML::Audio SFML::System) # errores en el .h si no encuentra esa configuracion

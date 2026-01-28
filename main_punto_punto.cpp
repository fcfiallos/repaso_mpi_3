#include <iostream>
#include <mpi.h>
#include <memory>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "filtro_suavidad.h"
#include <fmt/core.h>
#include <cstring>


int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, nproc;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nproc);

    int width, height, channels, delta, padding;
    uint8_t* img = nullptr;
    uint8_t* img_smooth = nullptr;

    if (rank == 0) {
        img = stbi_load("pareja.jpg", &width, &height, &channels, STBI_rgb);
        if (!img) {
            fmt::print("Error loading image\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        channels = 3; 
        delta = height / nproc;
        padding = height - delta * nproc;
        img_smooth = new uint8_t[width * height * channels];
        std::memcpy(img_smooth, img, width * height * channels);
    }
    MPI_Bcast(&width, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&height, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&channels, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&delta, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&padding, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int start_row = rank * delta;
    int fin_fila = start_row + delta;
    if (rank == nproc - 1) {
        fin_fila += padding;
    }
    int rows_to_process = fin_fila - start_row;
    std::unique_ptr<uint8_t[]> local_img(new uint8_t[width * rows_to_process * channels]);
    if (rank ==0)
    {
        for (int i = 1; i < nproc; ++i) {
            start_row = i * delta;
            int filas_a_enviar = delta;
            if (i == nproc - 1) {
                filas_a_enviar += padding;
            }
            MPI_Send(img + start_row * width * channels, filas_a_enviar * width * channels, MPI_UINT8_T, i, 0, MPI_COMM_WORLD);
        }
    }
    else
    {
        MPI_Recv(local_img.get(), width * rows_to_process * channels, MPI_UINT8_T, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    aplicar_filtro_suavidad(local_img.get(), width, rows_to_process, channels);

    if (rank == 0) {
        std::memcpy(img_smooth, local_img.get(), width * rows_to_process * channels);
        for (int i = 1; i < nproc; ++i) {
            start_row = i * delta;
            int filas_a_recibir = delta;
            if (i == nproc - 1) {
                filas_a_recibir += padding;
            }
            MPI_Recv(img_smooth + start_row * width * channels, filas_a_recibir * width * channels, MPI_UINT8_T, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        stbi_write_jpg("pareja_suavizada_pp.jpg", width, height, channels, img_smooth, 90);
        stbi_image_free(img);
        delete[] img_smooth;
    } else
    {
        MPI_Send(local_img.get(), width * rows_to_process * channels, MPI_UINT8_T, 0, 0, MPI_COMM_WORLD);
    }
    

    std::cout.flush();
    MPI_Finalize();
    return 0;
}
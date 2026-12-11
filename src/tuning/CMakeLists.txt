find_package(OpenMP REQUIRED)

add_executable(
    tuner
    tuner.c
)
target_link_libraries(tuner ${LIB_NAME} m OpenMP::OpenMP_C)

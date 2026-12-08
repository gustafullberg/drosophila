add_executable(
    tuner
    tuner.c
)
target_link_libraries(tuner ${LIB_NAME} m)

add_executable(
    tuner2
    tuner2.c
)
target_link_libraries(tuner2 ${LIB_NAME} m)

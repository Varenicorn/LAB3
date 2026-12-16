add_executable(test_all
    test_list.c
    test_vlist.c
    test_sort.c
    test_io.c
)
target_link_libraries(test_all PRIVATE core)
add_test(NAME all COMMAND test_all)
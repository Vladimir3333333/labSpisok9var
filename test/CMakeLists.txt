set(target ${MP2_TESTS})

file(GLOB hdrs "*.h*")
file(GLOB srcs "*.c*")

add_executable(${target} ${srcs} ${hdrs})
target_include_directories(${target} PUBLIC "${MP2_GTEST_INCLUDES}" "${MP2_INCLUDES}")
target_link_libraries(${target} gtest ${MP2_LIBRARY})
if(MSVC)
  # Исходники в UTF-8: в заголовке и тестах есть русские комментарии и сообщения.
  target_compile_options(${target} PRIVATE /utf-8)
endif()
add_test(${target} ${target})

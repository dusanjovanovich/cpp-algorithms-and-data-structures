cmake_minimum_required(VERSION 3.21)
project(cpp_algorithms_and_data_structures
	DESCRIPTION "Classic data structures and algorithms in C++, header-only"
	LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Added to another project with add_subdirectory, only the library targets are made.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set(top_level ON)
else()
	set(top_level OFF)
endif()
option(CPPADS_BUILD_PROGRAMS "Build the examples, labs, tests and starters" ${top_level})
option(CPPADS_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer (not MSVC)" OFF)

# --- warnings and sanitizers, for every program ---
add_library(cppads_options INTERFACE)
if(MSVC)
	target_compile_options(cppads_options INTERFACE /W3 /permissive- /EHsc /utf-8)
	target_compile_definitions(cppads_options INTERFACE _CRT_SECURE_NO_WARNINGS)
else()
	target_compile_options(cppads_options INTERFACE -Wall -Wextra)
	if(CPPADS_SANITIZE)
		set(sanitizers -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
		target_compile_options(cppads_options INTERFACE ${sanitizers} -g)
		target_link_options(cppads_options INTERFACE ${sanitizers})
	endif()
endif()

# --- the library: one INTERFACE target per topic, all on one include root ---
# code includes "trees/avlTree.h", "graphs/linkedGraph.h", ...
set(CPPADS_TOPICS
	arrays linked-lists stacks-queues hash-tables trees graphs
	disjoint-sets spanning-trees sorting compression tries segment-trees)

foreach(topic IN LISTS CPPADS_TOPICS)
	add_library(cppads_${topic} INTERFACE)
	add_library(cppads::${topic} ALIAS cppads_${topic})
	target_include_directories(cppads_${topic} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
endforeach()
# headers that include another topic's
target_link_libraries(cppads_trees INTERFACE cppads_stacks-queues)
target_link_libraries(cppads_graphs INTERFACE cppads_stacks-queues)
target_link_libraries(cppads_sorting INTERFACE cppads_arrays)

add_library(cppads_all INTERFACE)
foreach(topic IN LISTS CPPADS_TOPICS)
	target_link_libraries(cppads_all INTERFACE cppads_${topic})
endforeach()

if(NOT CPPADS_BUILD_PROGRAMS)
	return()
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
enable_testing()

# One executable per folder that holds a main.cpp: examples/<topic>/ and labs/<topic>/<lab>/.
# The folder's own headers come first, since a quoted #include looks next to the file.
function(cppads_add_program target source topic)
	add_executable(${target} ${source})
	target_link_libraries(${target} PRIVATE cppads_${topic} cppads_options)
endfunction()

file(GLOB example_sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/examples/*/main.cpp)
foreach(source IN LISTS example_sources)
	get_filename_component(dir ${source} DIRECTORY)
	get_filename_component(topic ${dir} NAME)
	cppads_add_program(example-${topic} ${source} ${topic})
endforeach()

file(GLOB lab_sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/labs/*/*/main.cpp)
foreach(source IN LISTS lab_sources)
	get_filename_component(dir ${source} DIRECTORY)
	get_filename_component(lab ${dir} NAME)
	get_filename_component(topicDir ${dir} DIRECTORY)
	get_filename_component(topic ${topicDir} NAME)
	cppads_add_program(lab-${topic}-${lab} ${source} ${topic})
endforeach()

# the compression example reads its sample texts from the working directory or from
# the program's own folder: copy them there
file(GLOB compression_samples CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/examples/compression/*.txt)
add_custom_command(TARGET example-compression POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${compression_samples} $<TARGET_FILE_DIR:example-compression>
	VERBATIM)

# --- tests: one assert program per test_*.cpp, registered with CTest ---
# The checks are asserts, so they stay on in every configuration: NDEBUG is undefined.
add_library(cppads_asserts INTERFACE)
target_compile_options(cppads_asserts INTERFACE $<IF:$<CXX_COMPILER_ID:MSVC>,/UNDEBUG,-UNDEBUG>)

file(GLOB test_sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_*.cpp)
foreach(source IN LISTS test_sources)
	get_filename_component(name ${source} NAME_WE)
	add_executable(${name} ${source})
	target_link_libraries(${name} PRIVATE cppads_all cppads_options cppads_asserts)
	add_test(NAME ${name} COMMAND ${name})
endforeach()

# --- starters: library headers with parts left to write (starters/<topic>/) ---
# The starters target compiles every starter. check-starter-<topic> builds the topic's
# library tests with starters/ ahead of include/, so the tests run against the starter;
# they fail until it is completed, so ctest runs them only on request: ctest -L starters.
file(GLOB starter_headers CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/starters/*/*.h)
set(starter_sources)
foreach(header IN LISTS starter_headers)
	file(RELATIVE_PATH relative ${CMAKE_CURRENT_SOURCE_DIR}/starters ${header})
	string(MAKE_C_IDENTIFIER ${relative} id)
	set(source ${CMAKE_CURRENT_BINARY_DIR}/starters/${id}.cpp)
	file(CONFIGURE OUTPUT ${source} CONTENT "#include \"${relative}\"\n")
	list(APPEND starter_sources ${source})
endforeach()
add_library(starters OBJECT ${starter_sources})
target_include_directories(starters BEFORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/starters)
target_link_libraries(starters PRIVATE cppads_all cppads_options)

set(CPPADS_STARTER_TESTS_graphs test_linkedGraph test_graphAlgorithms)
set(CPPADS_STARTER_TESTS_trees test_binaryTree test_treeAlgorithms test_avlTree test_redBlackTree
	test_heapTree test_heapAlgorithms test_bTree)
set(CPPADS_STARTER_TESTS_tries test_trie)
set(CPPADS_STARTER_TESTS_compression test_huffman)
set(CPPADS_STARTER_TESTS_disjoint-sets test_disjointTree)
set(CPPADS_STARTER_TESTS_segment-trees test_segmentTree)

foreach(topic graphs trees tries compression disjoint-sets segment-trees)
	set(programs)
	foreach(test IN LISTS CPPADS_STARTER_TESTS_${topic})
		set(target check-starter-${topic}-${test})
		add_executable(${target} ${CMAKE_CURRENT_SOURCE_DIR}/tests/${test}.cpp)
		target_include_directories(${target} BEFORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/starters)
		target_link_libraries(${target} PRIVATE cppads_all cppads_options cppads_asserts)
		list(APPEND programs $<TARGET_FILE:${target}>)
		list(APPEND targets_${topic} ${target})
	endforeach()
	add_custom_target(check-starter-${topic} DEPENDS ${targets_${topic}})
	# one test per topic: runs each of the topic's test programs, fails if one fails
	add_test(NAME check-starter-${topic}
		COMMAND ${CMAKE_COMMAND} "-DPROGRAMS=${programs}" -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunAll.cmake)
	set_tests_properties(check-starter-${topic} PROPERTIES LABELS starters)
endforeach()

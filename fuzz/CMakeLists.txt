add_executable(iniparser_fuzzer iniparser_fuzzer.c)
target_compile_options(
  iniparser_fuzzer
  PRIVATE $<$<C_COMPILER_ID:Clang>:-g
          -O1
          $ENV{LIB_FUZZING_ENGINE}>)
target_link_libraries(
  iniparser_fuzzer
  PRIVATE $<$<C_COMPILER_ID:Clang>:$ENV{LIB_FUZZING_ENGINE}>
          $<$<C_COMPILER_ID:Clang>:-fprofile-instr-generate
          -fcoverage-mapping>
          iniparser-static)
target_include_directories(iniparser_fuzzer
                           PRIVATE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>)
set_target_properties(iniparser_fuzzer PROPERTIES LINKER_LANGUAGE CXX)

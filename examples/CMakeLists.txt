add_executable(iniexample ${CMAKE_CURRENT_SOURCE_DIR}/iniexample.c)
add_executable(iniwrite ${CMAKE_CURRENT_SOURCE_DIR}/iniwrite.c)
add_executable(parse ${CMAKE_CURRENT_SOURCE_DIR}/parse.c)

foreach(TARGET_TYPE ${TARGET_TYPES})
  # if BUILD_STATIC_LIBS=ON shared takes precedence
  target_link_libraries(iniexample ${PROJECT_NAME}-${TARGET_TYPE})
  target_link_libraries(iniwrite ${PROJECT_NAME}-${TARGET_TYPE})
  target_link_libraries(parse ${PROJECT_NAME}-${TARGET_TYPE})
endforeach()
install(
  TARGETS iniexample
          iniwrite
          parse
  DESTINATION ${CMAKE_INSTALL_DOCDIR}/examples/)
install(FILES ${PROJECT_SOURCE_DIR}/samples/good_twisted.ini
        DESTINATION ${CMAKE_INSTALL_DOCDIR}/examples/)
# make the ./examples/parse example work in build/
file(
  COPY_FILE
  ${PROJECT_SOURCE_DIR}/samples/good_twisted.ini
  ${PROJECT_BINARY_DIR}/twisted.ini)

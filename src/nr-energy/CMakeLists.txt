set(source_files
    helper/nr-energy-helper.cc
    helper/nr-radio-energy-model-enb-helper.cc
    model/nr-energy.cc
    model/nr-radio-energy-model-enb.cc
)

set(header_files
    helper/nr-energy-helper.h
    helper/nr-radio-energy-model-enb-helper.h
    model/nr-energy.h
    model/nr-radio-energy-model-enb.h
)


set(test_sources
)

build_lib(
  LIBNAME nr
  SOURCE_FILES ${source_files}
  HEADER_FILES ${header_files}
  LIBRARIES_TO_LINK
    ${liblte}
    ${libinternet-apps}
  TEST_SOURCES ${test_sources}
)

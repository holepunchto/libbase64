include(CheckLanguage)

add_test_executables(
  decode.c
  decode-invalid.c
  decode-length.c
  encode.c
  encode-length.c
  LINK
    base64::headers
)

check_language(CXX)

if(CMAKE_CXX_COMPILER)
  enable_language(CXX)

  add_test_executables(
    cxx.cc
    LINK
      base64::headers
  )

  set_target_properties(
    cxx
    PROPERTIES
    LINKER_LANGUAGE C
  )
endif()

add_subdirectory(fuzz)

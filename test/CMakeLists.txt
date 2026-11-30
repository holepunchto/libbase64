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
endif()

add_subdirectory(fuzz)

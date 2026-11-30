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

  target_link_options(
    cxx
    PRIVATE
      $<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>:-nostdlib++>
  )
endif()

add_subdirectory(fuzz)

cmake_minimum_required(VERSION 3.10...4.4)
#Because of LZMA targets
if (HEPMC3_TEST_LZMA)
  if(${CMAKE_VERSION} VERSION_LESS "3.14")
    message(FATAL_ERROR "HepMC3: CMake >= 3.14 is required to use HEPMC3_TEST_LZMA=ON. Found ${CMAKE_VERSION}")
  endif()
endif()
if (HEPMC3_TEST_BZIP2)
  if(${CMAKE_VERSION} VERSION_LESS "3.12")
    message(FATAL_ERROR "HepMC3: CMake >= 3.12 is required to use HEPMC3_TEST_BZIP2=ON. Found ${CMAKE_VERSION}")
  endif()
endif()

macro(hepmc_set_test_environment testname path_prefix)
  if(WIN32)
    set(_hepmc_path_sep "\\;")
  else()
    set(_hepmc_path_sep ":")
  endif()

  set(_hepmc_env_path "PATH=${path_prefix}${_hepmc_path_sep}$ENV{PATH}")

  if(WIN32)
    set_tests_properties(${testname} PROPERTIES ENVIRONMENT "${_hepmc_env_path}")
  elseif(APPLE)
    set(_hepmc_env_dyld "DYLD_LIBRARY_PATH=${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/${_hepmc_path_sep}$ENV{DYLD_LIBRARY_PATH}")
    set_tests_properties(${testname} PROPERTIES ENVIRONMENT "${_hepmc_env_path};${_hepmc_env_dyld}")
  else()
    set(_hepmc_env_ld "LD_LIBRARY_PATH=${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/${_hepmc_path_sep}$ENV{LD_LIBRARY_PATH}")
    set_tests_properties(${testname} PROPERTIES ENVIRONMENT "${_hepmc_env_path};${_hepmc_env_ld}")
  endif()
endmacro()

macro( hepmc_test testname )
  message( STATUS "HepMC3 test: building ${testname} for ${testname}" )
  find_file( ${testname}_source ${testname}.cc ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR} )
  add_executable(${testname} ${${testname}_source}   ${ARGN} )
  target_include_directories(${testname} BEFORE
  PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src )
  target_link_libraries(${testname} PRIVATE HepMC3::HepMC3 )
  set(srcdir ${CMAKE_CURRENT_SOURCE_DIR} )
  set(builddir ${CMAKE_CURRENT_BINARY_DIR} )
  add_test( ${testname} ${CMAKE_CURRENT_BINARY_DIR}/${testname} )
  hepmc_set_test_environment(${testname} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/")
  file(GLOB INPUT${testname}  "${CMAKE_CURRENT_SOURCE_DIR}/input${testname}*" )
  file(COPY ${INPUT${testname}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  string(REPLACE "test" "" name "${testname}")
  file(GLOB INPUT${name}  "${CMAKE_CURRENT_SOURCE_DIR}/input${name}*" )
  file(COPY ${INPUT${name}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endmacro()

macro( hepmc_unix_test testname )
  message( STATUS "HepMC3 test: building UNIX test ${testname} " )
  find_file( ${testname}_source ${testname}.cc ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR} )
  add_executable(${testname} ${${testname}_source}  ${ARGN} )
  target_include_directories(${testname} BEFORE
  PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src )
  target_link_libraries(${testname} PRIVATE HepMC3::HepMC3 )
  set(srcdir ${CMAKE_CURRENT_SOURCE_DIR} )
  set(builddir ${CMAKE_CURRENT_BINARY_DIR} )

  string(REPLACE "test" "" name "${testname}")
  file(GLOB INPUT${testname}  "${CMAKE_CURRENT_SOURCE_DIR}/input${testname}*" )
  file(COPY ${INPUT${testname}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  file(GLOB INPUT${name}  "${CMAKE_CURRENT_SOURCE_DIR}/input${name}*" )
  file(COPY ${INPUT${name}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  file(GLOB RUN${testname}  "${CMAKE_CURRENT_SOURCE_DIR}/run${testname}*" )
  file(COPY ${RUN${testname}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  add_test( NAME ${testname} COMMAND sh ${CMAKE_CURRENT_BINARY_DIR}/run${testname}.sh WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  hepmc_set_test_environment(${testname} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_BINDIR}/")
endmacro()


macro( hepmc_root_test testname )
  message( STATUS "HepMC3 test: building ROOT test ${testname} " )
  find_file( ${testname}_source ${testname}.cc ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR} )
  add_executable(${testname} ${${testname}_source}  ${ARGN} )
  target_include_directories(${testname} BEFORE
  PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src )
  target_link_libraries(${testname} PRIVATE HepMC3::HepMC3 HepMC3::rootIO)

  set(srcdir ${CMAKE_CURRENT_SOURCE_DIR} )
  set(builddir ${CMAKE_CURRENT_BINARY_DIR} )
  add_test( ${testname} ${testname} )
  hepmc_set_test_environment(${testname} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/")
  file(GLOB INPUT${testname}  "${CMAKE_CURRENT_SOURCE_DIR}/input${testname}*" )
  file(COPY ${INPUT${testname}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  string(REPLACE "test" "" name "${testname}")
  file(GLOB INPUT${name}  "${CMAKE_CURRENT_SOURCE_DIR}/input${name}*" )
  file(COPY ${INPUT${name}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endmacro()


macro( hepmc_protobuf_test testname )
  message( STATUS "HepMC3 test: building protobuf test ${testname} " )
  find_file( ${testname}_source ${testname}.cc ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR} )
  add_executable(${testname} ${${testname}_source}  ${ARGN} )
  target_include_directories(${testname} BEFORE
  PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src  )
  target_link_libraries(${testname} PRIVATE HepMC3::HepMC3 HepMC3::protobufIO)

  set(srcdir ${CMAKE_CURRENT_SOURCE_DIR} )
  set(builddir ${CMAKE_CURRENT_BINARY_DIR} )
  add_test( ${testname} ${testname} )
  hepmc_set_test_environment(${testname} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/")
  file(GLOB INPUT${testname}  "${CMAKE_CURRENT_SOURCE_DIR}/input${testname}*" )
  file(COPY ${INPUT${testname}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  string(REPLACE "test" "" name "${testname}")
  file(GLOB INPUT${name}  "${CMAKE_CURRENT_SOURCE_DIR}/input${name}*" )
  file(COPY ${INPUT${name}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endmacro()


set( CMAKE_INCLUDE_DIRECTORIES_BEFORE ON )
cmake_policy(SET CMP0057 NEW)

add_test(
  NAME package-config-downstream-old-policy
  COMMAND ${CMAKE_COMMAND}
    -DHEPMC3_BINARY_DIR=${PROJECT_BINARY_DIR}
    -DHEPMC3_INSTALL_DATADIR=${CMAKE_INSTALL_DATADIR}
    -DHEPMC3_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
    -DHEPMC3_TEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/package-config-downstream
    -DHEPMC3_TEST_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}/package-config-downstream
    -P ${CMAKE_CURRENT_SOURCE_DIR}/test_package_config_downstream.cmake)

option(HEPMC3_TEST_THREADS   "Use Threads in tests if available" ON)
option(HEPMC3_TEST_HEPMC2    "Use HepMC2 in tests if available" ON)
option(HEPMC3_TEST_VALGRIND  "Use valgrind in tests if available" OFF)
option(HEPMC3_TEST_ZLIB      "Use zlib in tests if available" ON)
option(HEPMC3_TEST_LZMA      "Use lzma in tests if available" ON)
option(HEPMC3_TEST_BZIP2     "Use bzip2 in tests if available" ON)
option(HEPMC3_TEST_ZSTD      "Use zstd in tests if available" ON)
option(HEPMC3_TEST_PYTHIA6   "Use Pythia6 in tests if available" ON)

set(HEPMC3_TEST_PACKAGES_LIST "")
if (HEPMC3_TEST_THREADS)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "Threads")
endif()
if (HEPMC3_TEST_HEPMC2)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "HepMC2")
endif()
if (HEPMC3_TEST_VALGRIND AND NOT HEPMC3_ENABLE_SANITIZERS)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "valgrind")
endif()
if (HEPMC3_TEST_ZLIB)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "zlib")
endif()
if (HEPMC3_TEST_LZMA)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "lzma")
endif()
if (HEPMC3_TEST_BZIP2)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "bzip2")
endif()
if (HEPMC3_TEST_ZSTD)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "zstd")
endif()
if (HEPMC3_TEST_PYTHIA6)
 list(APPEND HEPMC3_TEST_PACKAGES_LIST "Pythia6")
endif()

message(STATUS "HepMC3 test: The following packages are enabled for tests HEPMC3_TEST_PACKAGES_LIST=${HEPMC3_TEST_PACKAGES_LIST}" )

file(GLOB INPUTFILES  "${CMAKE_CURRENT_SOURCE_DIR}/*.input" )
file(COPY ${INPUTFILES} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

set( HepMC_tests
        testBoost
        testFourVector
        testGenHeavyIon
        testMass
        testPrint
        testPrintBug
        testPolarization
        testUnits
        testMultipleCopies
        testWeights
        testLoops
        testDelete
        testSkip1
        testIO1
        testIO3
        testIO6
        testIO7
        testIO8
        testIO11
        testIO12
        testIO13
        testIO30
        testIO31
        testReaderFactory1
        testSingleVertexHepMC2
        testAttributes
        testAttributes2
        testHEPEVTWrapper1
        testOrder
        testVertexAttributes
        testSherpa140Crash
        testRandomStates
        testLHEPDF
         )

set( HepMC_unix_tests
        testReaderFactory5
)
set( HepMC_root_tests
        testIO2
        testIO4
        testReaderFactory2
        testRoot300
        testRootTree300
        )

set( HepMC_search_tests
        testSearch1
        testSearch2
        testSearch3
        )
if (WIN32)
  set( HepMC_protobuf_tests )
else()
  set( HepMC_protobuf_tests
        testIO20
        testIO21
        testIO22
        testIO23
        testIO24
        testIO25
        testIO26
        testIO27
        testIO28
        testIO29
        )
endif()

set(srcdir ${CMAKE_CURRENT_SOURCE_DIR} )
if ("Threads" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
  set(THREADS_PREFER_PTHREAD_FLAG ON)
  find_package(Threads)
endif()
if("Threads" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND Threads_FOUND AND NOT (${CMAKE_CXX_COMPILER_ID} MATCHES "PGI") AND NOT (${CMAKE_CXX_COMPILER_ID} MATCHES "NVHPC"))
  message(STATUS "HepMC3 test: Threads library found.  Thread safety tests enabled")
  list( APPEND HepMC_tests "testThreads1" )
  list( APPEND HepMC_tests "testIO10" )
  list( APPEND HepMC_tests "testReaderFactory3" )
  if (HEPMC3_ENABLE_SEARCH)
    list( APPEND HepMC_search_tests "testThreadssearch" )
  endif()
else()
  message(STATUS "HepMC3 test: No threads library found or disabled for compiller with ID ${CMAKE_CXX_COMPILER_ID}. Thread safety tests are disabled")
endif()

set(compress_tests testIO9 testReaderFactory7)
if(HEPMC3_ENABLE_PROTOBUFIO AND NOT WIN32)
  list(APPEND compress_tests testReaderFactory4)
endif()

if ("zlib" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
  find_package(ZLIB)
  if(ZLIB_FOUND)
    message(STATUS "HepMC3 test: ZLIB library found. zlib tests enabled")
    list( APPEND HepMC_tests ${compress_tests} )
  endif()
endif()
if ("lzma" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
  find_package(LibLZMA)
  if(LIBLZMA_FOUND)
    message(STATUS "HepMC3 test: LZMA library found.  lzma tests enabled")
    list( APPEND HepMC_tests ${compress_tests} )
  endif()
endif()
if ("bzip2" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
  find_package(BZip2)
  if(BZIP2_FOUND)
    message(STATUS "HepMC3 test: BZip2 library found.  BZip2 tests enabled")
    list( APPEND HepMC_tests ${compress_tests} )
  endif()
endif()
if ("zstd" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
  find_package(zstd 1.4.0)
  if(zstd_FOUND)
    message(STATUS "HepMC3 test: Zstd library version ${zstd_VERSION} found.  Zstd tests enabled")
    list( APPEND HepMC_tests ${compress_tests} )
  endif()
endif()


if ("Pythia6" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
include(CheckLanguage)
check_language(Fortran)
if (CMAKE_Fortran_COMPILER)
  enable_language(Fortran)
  include(CheckFortranCompilerFlag)
  get_filename_component (Fortran_COMPILER_NAME ${CMAKE_Fortran_COMPILER} NAME)
  message(STATUS "HepMC3 test: Fortran compiler found, Pythia6 example enabled. Fortran_COMPILER_NAME=${Fortran_COMPILER_NAME}  CMAKE_Fortran_COMPILER_ID=${CMAKE_Fortran_COMPILER_ID}")
  set(${CMAKE_Fortran_COMPILER_ID}_Fortran_FLAGS_TO_CHECK "")
  set( GNU_Fortran_FLAGS_TO_CHECK "-Wno-unused-label;-Wno-conversion;-Wno-unused-parameter;-Wno-maybe-uninitialized;-Wno-unused-dummy-argument;-Wno-integer-division;-Wno-compare-reals;-Wno-function-elimination;-Wno-tabs;-Wno-unused-variable;-Wno-do-subscript;-fno-automatic;-fno-backslash;-ffixed-line-length-132;-std=legacy")
  set( IntelLLVM_Fortran_FLAGS_TO_CHECK  "-noauto;-extend-source 132;-diag-disable 8291;-diag-disable 7784")
  set( Intel_Fortran_FLAGS_TO_CHECK "/noauto;/extend-source:132;-noauto;-extend-source 132;-diag-disable 8291;-diag-disable 7784")
  set( PGI_Fortran_FLAGS_TO_CHECK "-Mpreprocess;-Mextend;-Mnosave;-Mnofree;-noswitcherror")
  set( NVHPC_Fortran_FLAGS_TO_CHECK "-Mpreprocess;-Mextend;-Mnosave;-Mnofree;-noswitcherror")
  set( XL_Fortran_FLAGS_TO_CHECK "-qfixed=132;-qnosave;-qextname;-qsuppress=1500-030")
  message(STATUS "${CMAKE_Fortran_COMPILER_ID}_Fortran_FLAGS_TO_CHECK=${${CMAKE_Fortran_COMPILER_ID}_Fortran_FLAGS_TO_CHECK}")
  foreach(fl ${${CMAKE_Fortran_COMPILER_ID}_Fortran_FLAGS_TO_CHECK})
    string(MAKE_C_IDENTIFIER "Fortran_COMPILER_SUPPORTS_${fl}" flag_var)
    CHECK_Fortran_COMPILER_FLAG(${fl} ${flag_var})
    if(${flag_var})
      set(CMAKE_Fortran_FLAGS "${CMAKE_Fortran_FLAGS} ${fl}")
    endif()
  endforeach()
  if(CMAKE_SYSTEM_NAME MATCHES Darwin)
    set(CMAKE_SHARED_LIBRARY_CREATE_Fortran_FLAGS "${CMAKE_SHARED_LIBRARY_CREATE_Fortran_FLAGS} -flat_namespace -single_module -undefined dynamic_lookup")
  else()
  endif()
  message(STATUS "HepMC3 examples: CMAKE_Fortran_FLAGS ${CMAKE_Fortran_FLAGS}")
  if (CMAKE_GENERATOR MATCHES "Visual Studio")
    message(STATUS "HepMC3: Visual Studio does not support targets with mixed code, please use e.g. NMake Files.")
  else()
    add_executable(testPythia6main63 testPythia6main63.f ${PROJECT_SOURCE_DIR}/examples/Pythia6Example/pythia-6.4.28.f )
    target_link_libraries(testPythia6main63 PRIVATE HepMC3::HepMC3 HepMC3::Pythia6ToHepMC3)
    target_compile_definitions(testPythia6main63 PRIVATE PYTHIA6HEPEVTSIZE=4000)
    set_target_properties(testPythia6main63 PROPERTIES LINKER_LANGUAGE Fortran)
    add_test(NAME testPythia6main63 COMMAND testPythia6main63)
  endif()
else()
  message(STATUS "HepMC3 test: Fortran compiler not found, Pythia6 tests disabled")
endif()
endif()



## Here we add the tests
list(REMOVE_DUPLICATES HepMC_tests)
foreach ( test ${HepMC_tests} )
  hepmc_test( ${test} )
  set_tests_properties(${test} PROPERTIES TIMEOUT 2000)  #Relevant for testLoops
endforeach()

add_executable(testIO32 testIO32.cc)
target_link_libraries(testIO32 PRIVATE HepMC3::HepMC3)
file(GLOB inputIO32 "${CMAKE_CURRENT_SOURCE_DIR}/inputIO32*")
file(COPY ${inputIO32} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
set(testIO32_cases positions reset truncated invalid missing_count roundtrip)
foreach(case ${testIO32_cases})
  add_test(NAME testIO32_${case} COMMAND testIO32 ${case})
  hepmc_set_test_environment(testIO32_${case} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/")
endforeach()

if(HEPMC3_ENABLE_SEARCH )
  foreach ( test ${HepMC_search_tests} )
    hepmc_test( ${test} )
    target_link_libraries(${test} PRIVATE HepMC3::search)
  endforeach()
endif()

if(HEPMC3_ENABLE_PROTOBUFIO )
  foreach ( test ${HepMC_protobuf_tests} )
    hepmc_protobuf_test( ${test} )
  target_link_libraries(${test} PRIVATE HepMC3::protobufIO)
  endforeach()
endif()


## Treatment of special needs in the HepMC tests
if(Threads_FOUND AND NOT (${CMAKE_CXX_COMPILER_ID} MATCHES "PGI") AND NOT (${CMAKE_CXX_COMPILER_ID} MATCHES "NVHPC"))
    target_link_libraries(testThreads1 PUBLIC Threads::Threads)
    target_link_libraries(testIO10 PUBLIC Threads::Threads)
    target_link_libraries(testReaderFactory3 PUBLIC Threads::Threads)
    if (HEPMC3_ENABLE_SEARCH)
     target_link_libraries(testThreadssearch PUBLIC Threads::Threads)
    endif()
endif()
if (WIN32)
  if ("zlib" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND ZLIB_FOUND)
     get_filename_component(z ${ZLIB_LIBRARIES} DIRECTORY)
     find_file(zlibdll NAME zlib.dll PATHS ${z} ${z}/../bin/)
     if (zlibdll)
       file(COPY ${zlibdll} DESTINATION ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/)
     endif()
   endif()
   if ("lzma" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND LIBLZMA_FOUND)
     get_filename_component(l ${LIBLZMA_LIBRARIES} DIRECTORY)
     find_file(lzmadll NAME lzma.dll PATHS ${l} ${l}/../bin/)
     if (lzmadll)
       file(COPY ${lzmadll} DESTINATION ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/)
     endif()
   endif()
   if ("bzip2" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND BZIP2_FOUND)
     get_filename_component(b ${BZIP2_LIBRARIES} DIRECTORY)
     find_file(libbz2dll NAME libbz2.dll PATHS ${b} ${b}/../bin/)
     if (libbz2dll)
       file(COPY ${libbz2dll} DESTINATION ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/)
     endif()
   endif()
   if ("zstd" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND zstd_FOUND)
     get_filename_component(b ${zstd_LIBRARY} DIRECTORY)
     find_file(zstddll NAME libzstd.dll PATHS ${b} ${b}/../bin/)
     if (zstddll)
       file(COPY ${zstddll} DESTINATION ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/)
     endif()
   endif()
endif()

foreach ( ctest ${compress_tests} )
  if ("zlib" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND ZLIB_FOUND)
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_USE_COMPRESSION")
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_Z_SUPPORT=1")
    target_link_libraries(${ctest} PRIVATE ZLIB::ZLIB )
  endif()
  if ("lzma" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND LIBLZMA_FOUND)
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_USE_COMPRESSION")
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_LZMA_SUPPORT=1")
    target_link_libraries(${ctest} PRIVATE LibLZMA::LibLZMA )
  endif()
  if ("bzip2" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND BZIP2_FOUND)
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_USE_COMPRESSION")
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_BZ2_SUPPORT=1")
    target_link_libraries(${ctest} PRIVATE BZip2::BZip2 )
  endif()
  if ("zstd" IN_LIST HEPMC3_TEST_PACKAGES_LIST AND zstd_FOUND)
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_USE_COMPRESSION")
    target_compile_options(${ctest} PUBLIC "-DHEPMC3_ZSTD_SUPPORT=1")
    target_link_libraries(${ctest} PRIVATE zstd::libzstd_shared )
  endif()
endforeach()

if(HEPMC3_ENABLE_PROTOBUFIO AND "testReaderFactory4" IN_LIST compress_tests)
    target_link_libraries(testReaderFactory4 PRIVATE HepMC3::protobufIO)
endif()

#So far the test with ROOT have issues on WIN32
if(HEPMC3_ENABLE_ROOTIO AND (NOT WIN32) )
  foreach ( test ${HepMC_root_tests} )
    hepmc_root_test( ${test} )
  endforeach()
  target_link_libraries(testIO4 PRIVATE ROOT::Hist)
endif()

if(NOT WIN32)
  foreach ( test ${HepMC_unix_tests} )
    hepmc_unix_test( ${test} )
  endforeach()
endif()

set( convert_tests )


if ("HepMC2" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
  find_package(HepMC2 QUIET)
endif()

if(NOT HepMC2_FOUND)
  message(STATUS "HepMC3 test: HEPMC2 package not found or disabled. Please check if HEPMC2_ROOT_DIR is set properly.")
else()
  list( APPEND convert_tests "testConvert1" )
  list( APPEND convert_tests "testConvert2" )
endif()


macro( hepmc_convert_test testname )
  message( STATUS "HepMC3 test: building Convert test ${testname} with HEPMC2" )
  find_file( ${testname}_source ${testname}.cc ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR} )
  message( STATUS "HepMC3 test: building Convert test ${testname} ${${testname}_source} with HEPMC2" )
  add_executable(convert_${testname} ${${testname}_source}  ${ARGN} )
  target_link_libraries(convert_${testname} PRIVATE HepMC2::HepMC2  HepMC3::HepMC3 HepMC3::HepMCCompatibility )
  set(srcdir ${CMAKE_CURRENT_SOURCE_DIR} )
  set(builddir ${CMAKE_CURRENT_BINARY_DIR} )
  add_test( convert_${testname} convert_${testname} )
  hepmc_set_test_environment(convert_${testname} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/")
  file(GLOB INPUTconvert_${testname}  "${CMAKE_CURRENT_SOURCE_DIR}/input${testname}*" )
  file(COPY ${INPUTconvert_${testname}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  string(REPLACE "test" "" name "${testname}")
  file(GLOB INPUTconvert_${name}  "${CMAKE_CURRENT_SOURCE_DIR}/input${name}*" )
  file(COPY ${INPUTconvert_${name}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endmacro()

foreach ( test ${convert_tests} )
  hepmc_convert_test( ${test} )
endforeach()


#One should use something else for Windows/BSD/MAC


if ("valgrind" IN_LIST HEPMC3_TEST_PACKAGES_LIST)
  find_program( MEMORYCHECK_COMMAND valgrind )
endif()
if(MEMORYCHECK_COMMAND)
  message(STATUS "HepMC3 test: valgrind package found in ${MEMORYCHECK_COMMAND}.  memory check tests enabled.")
  set( MEMORYCHECK_COMMAND_OPTIONS "--trace-children=yes --track-origins=yes --leak-check=full --error-exitcode=1 --default-suppressions=yes --gen-suppressions=all" )
  if (${CMAKE_CXX_COMPILER_ID} MATCHES "Intel")
     file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/IntelHepMC3.supp" "{\n<HepMC3_at_Linux_with_Intel_1>\nMemcheck:Addr32\nfun:__intel_*\n}\n{\n<HepMC3_at_Linux_with_Intel_2>\nMemcheck:Cond\nfun:*strchr\n}\n"  )
     set( MEMORYCHECK_COMMAND_OPTIONS  "${MEMORYCHECK_COMMAND_OPTIONS} --suppressions=${CMAKE_CURRENT_BINARY_DIR}/IntelHepMC3.supp")
  endif()
  if (HEPMC3_ENABLE_PROTOBUFIO)
#protobuf/abseil register their descriptor tables in library-load-time static initializers;
#the "possibly lost" blocks they allocate live for the process lifetime and are not real leaks.
     file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/protobufHepMC3.supp"
"{\n<HepMC3_protobuf_possibly_lost_1>\nMemcheck:Leak\nmatch-leak-kinds: possible\nfun:_Znwm\nobj:*libabsl_raw_hash_set*\nobj:*libabsl_raw_hash_set*\nfun:*MessageFactory*InternalRegisterGeneratedFile*\nobj:*libprotobuf*\nfun:call_init\nfun:call_init\nfun:_dl_init\nobj:*ld-linux*\n}\n\
{\n<HepMC3_protobuf_possibly_lost_2>\nMemcheck:Leak\nmatch-leak-kinds: possible\nfun:_Znwm\nobj:*libprotobuf*\nfun:*DescriptorPool*Tables*C1Ev\nfun:*DescriptorPool*C1E*\nfun:*DescriptorPool*internal_generated_pool*\nfun:*DescriptorPool*InternalAddGeneratedFile*\nfun:*AddDescriptors*\nobj:*libprotobuf*\nfun:call_init\nfun:call_init\nfun:_dl_init\nobj:*ld-linux*\n}\n\
{\n<HepMC3_protobuf_possibly_lost_3>\nMemcheck:Leak\nmatch-leak-kinds: possible\nfun:_Znwm\nobj:*libabsl_raw_hash_set*\nobj:*libabsl_raw_hash_set*\nfun:*DescriptorPool*Tables*C1Ev\nfun:*DescriptorPool*C1E*\nfun:*DescriptorPool*internal_generated_pool*\nfun:*DescriptorPool*InternalAddGeneratedFile*\nfun:*AddDescriptors*\nobj:*libprotobuf*\nfun:call_init\nfun:call_init\nfun:_dl_init\nobj:*ld-linux*\n}\n"
     )
     set( MEMORYCHECK_COMMAND_OPTIONS  "${MEMORYCHECK_COMMAND_OPTIONS} --suppressions=${CMAKE_CURRENT_BINARY_DIR}/protobufHepMC3.supp")
  endif()
else()
  message(STATUS "HepMC3 test: valgrind package not found or disabled.  memory check tests disabled.")
endif()


macro(add_memcheck_test binaryname )
  set(memcheck_command "${MEMORYCHECK_COMMAND} ${MEMORYCHECK_COMMAND_OPTIONS}")
  separate_arguments(memcheck_command)
  add_test(NAME memcheck_${binaryname} COMMAND ${memcheck_command} $<TARGET_FILE:${binaryname}> ${ARGN})
  hepmc_set_test_environment(memcheck_${binaryname} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/")
  file(GLOB INPUTmemcheck_${binaryname}  "${CMAKE_CURRENT_SOURCE_DIR}/input${binaryname}*" )
  file(COPY ${INPUTmemcheck_${binaryname}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  string(REPLACE "test" "" name "${binaryname}")
  file(GLOB INPUTmemcheck_${name}  "${CMAKE_CURRENT_SOURCE_DIR}/input${name}*" )
  file(COPY ${INPUTmemcheck_${name}} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endmacro()


if(MEMORYCHECK_COMMAND)
  set( HepMC_memcheck_tests ${HepMC_tests} )
  if(HEPMC3_ENABLE_SEARCH )
    set( HepMC_memcheck_tests ${HepMC_memcheck_tests} ${HepMC_search_tests} )
  endif()
  if(TARGET testPythia6main63 )
    set( HepMC_memcheck_tests ${HepMC_memcheck_tests} testPythia6main63 )
  endif()
  if(HEPMC3_ENABLE_PROTOBUFIO )
    set( HepMC_memcheck_tests ${HepMC_memcheck_tests} ${HepMC_protobuf_tests} )
  endif()
  list(REMOVE_ITEM HepMC_memcheck_tests testFourVector )
  # The story behind this is complicated. It seems that on some platforms valgrind dislikes the comparison of infinities.
  foreach ( test ${HepMC_memcheck_tests} )
    add_memcheck_test( ${test} )
    set_tests_properties(memcheck_${test} PROPERTIES DEPENDS ${test})
  endforeach()
  set(io32_memcheck_command "${MEMORYCHECK_COMMAND} ${MEMORYCHECK_COMMAND_OPTIONS}")
  separate_arguments(io32_memcheck_command)
  foreach(case ${testIO32_cases})
    add_test(NAME memcheck_testIO32_${case} COMMAND ${io32_memcheck_command} $<TARGET_FILE:testIO32> ${case})
    hepmc_set_test_environment(memcheck_testIO32_${case} "${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/")
    set_tests_properties(memcheck_testIO32_${case} PROPERTIES DEPENDS testIO32_${case})
  endforeach()
endif()


# HepMC3-config tests
if(NOT WIN32)
  add_test(NAME testHepMC3config COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/testHepMC3config ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_BINDIR})
endif()

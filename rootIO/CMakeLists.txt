
if(MSVC)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR})
else()
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR})
endif()
# ROOT_GENERATE_DICTIONARY only supports the MODULE keyword from around ROOT 6.20 onward.
if(ROOT_VERSION VERSION_LESS "6.20")
  set(EXTRA_SOURCES G__HepMC3rootIO.cxx)
else()
  set(EXTRA_SOURCES)
endif()

add_library(HepMC3rootIO SHARED ${EXTRA_SOURCES} ${CMAKE_CURRENT_SOURCE_DIR}/src/WriterRoot.cc ${CMAKE_CURRENT_SOURCE_DIR}/src/ReaderRoot.cc ${CMAKE_CURRENT_SOURCE_DIR}/src/WriterRootTree.cc ${CMAKE_CURRENT_SOURCE_DIR}/src/ReaderRootTree.cc ${CMAKE_CURRENT_SOURCE_DIR}/src/Streamers.cc)
target_compile_definitions(HepMC3rootIO PUBLIC HEPMC3_ROOTIO)
set_property(TARGET HepMC3rootIO PROPERTY POSITION_INDEPENDENT_CODE 1)
target_link_libraries(HepMC3rootIO PUBLIC HepMC3::HepMC3 ROOT::Tree ROOT::RIO ROOT::Core)
set_target_properties(HepMC3rootIO PROPERTIES CXX_STANDARD ${ROOT_CXX_STANDARD} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
target_compile_features(HepMC3rootIO PUBLIC cxx_std_${ROOT_CXX_STANDARD})

target_include_directories(HepMC3rootIO PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include> $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/> $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}> PRIVATE #For dictionary
                                                                                                                                                                                                                                                                ${ROOT_INCLUDE_DIRS})
if(ROOT_VERSION VERSION_LESS "6.20")
  ROOT_GENERATE_DICTIONARY(G__HepMC3rootIO include/rootIO_Classes.hh LINKDEF include/LinkDef.hh NOINSTALL OPTIONS -inlineInputHeader -I${PROJECT_SOURCE_DIR}/include)
else()
  ROOT_GENERATE_DICTIONARY(G__HepMC3rootIO include/rootIO_Classes.hh MODULE HepMC3rootIO LINKDEF include/LinkDef.hh NOINSTALL OPTIONS -inlineInputHeader)
endif()

set_source_files_properties(G__HepMC3rootIO.cxx PROPERTIES SKIP_LINTING ON)

set_target_properties(HepMC3rootIO PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/$<0:> EXPORT_NAME rootIO)
if(MSVC)
  set_target_properties(HepMC3rootIO PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/$<0:>)
endif()
set_target_properties(HepMC3rootIO PROPERTIES SOVERSION 3)
# installs
install(TARGETS HepMC3rootIO EXPORT HepMC3rootIOTargets LIBRARY DESTINATION ${HEPMC3_ROOTIO_INSTALL_LIBDIR} COMPONENT rootIOlibs ARCHIVE DESTINATION ${HEPMC3_ROOTIO_INSTALL_LIBDIR} COMPONENT rootIOlibs RUNTIME DESTINATION ${HEPMC3_ROOTIO_INSTALL_BINDIR} COMPONENT rootIOlibs INCLUDES
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
if(MSVC)
  install(DIRECTORY ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/ DESTINATION ${HEPMC3_ROOTIO_INSTALL_BINDIR} COMPONENT rootIOlibs FILES_MATCHING PATTERN "*.pcm" PATTERN "*.rootmap" PATTERN "CMakeFiles" EXCLUDE PATTERN "src" EXCLUDE PATTERN "include" EXCLUDE)
else()
  install(DIRECTORY ${PROJECT_BINARY_DIR}/outputs/${CMAKE_INSTALL_LIBDIR}/ DESTINATION ${HEPMC3_ROOTIO_INSTALL_LIBDIR} COMPONENT rootIOlibs FILES_MATCHING PATTERN "*.pcm" PATTERN "*.rootmap" PATTERN "CMakeFiles" EXCLUDE PATTERN "src" EXCLUDE PATTERN "include" EXCLUDE)
endif()
install(DIRECTORY include/HepMC3 DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} COMPONENT rootIOdevel)

# Alias for packages that include this as a sub-project but
# want to use the namespaced target names
add_library(HepMC3::rootIO ALIAS HepMC3rootIO)

set(CONFIG_INSTALL_DIR ${CMAKE_INSTALL_DATADIR}/HepMC3/cmake)
install(EXPORT HepMC3rootIOTargets NAMESPACE HepMC3:: DESTINATION ${CONFIG_INSTALL_DIR} COMPONENT rootIOdevel)

cmake_minimum_required(VERSION 3.16)
project(tree_reader)

# Find ROOT
find_package(ROOT REQUIRED COMPONENTS Core Tree TreePlayer)

# Include ROOT macros (for ROOT_GENERATE_DICTIONARY)
include(${ROOT_USE_FILE})

# Generate ROOT dictionary for the TSelector class
ROOT_GENERATE_DICTIONARY(G__treeSelector treeSelector.h LINKDEF LinkDef.h)

# Create shared library from selector
add_library(treeSelector SHARED treeSelector.C G__treeSelector.cxx)
target_link_libraries(treeSelector PUBLIC ROOT::Core ROOT::Tree ROOT::TreePlayer)

# Set include directories
target_include_directories(treeSelector PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Create executable
add_executable(run main.cxx)
target_link_libraries(run PRIVATE treeSelector ROOT::Core ROOT::Tree ROOT::TreePlayer)

# Install the library and dictionary files
# install(TARGETS treeSelector run LIBRARY DESTINATION lib RUNTIME DESTINATION bin)
# install(FILES ${CMAKE_CURRENT_BINARY_DIR}/libTree_rdict.pcm DESTINATION lib OPTIONAL)

#----------------------------------------------------------------------------
# Setup the project
cmake_minimum_required(VERSION 3.16...3.27)
project(serc19_cmsmodel)

#----------------------------------------------------------------------------
# Find Geant4 package, activating all available UI and Vis drivers by default
# You can set WITH_GEANT4_UIVIS to OFF via the command line or ccmake/cmake-gui
# to build a batch mode only executable
option(WITH_GEANT4_UIVIS "Build example with Geant4 UI and Vis drivers" ON)
if(WITH_GEANT4_UIVIS)
  find_package(Geant4 REQUIRED ui_all vis_all)
else()
  find_package(Geant4 REQUIRED)
endif()

#----------------------------------------------------------------------------
# Find ROOT (used for histograms, trees and matrix algebra)
find_package(ROOT REQUIRED COMPONENTS Core RIO Hist Tree Matrix MathCore Graf Gpad)

#----------------------------------------------------------------------------
# Setup Geant4 include directories and compile definitions
include(${Geant4_USE_FILE})

#----------------------------------------------------------------------------
# Locate sources and headers for this project
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Add the executable, and link it to the Geant4 and ROOT libraries
add_executable(serc19_cmsmodel serc19_cmsmodel.cc ${sources} ${headers})
target_include_directories(serc19_cmsmodel PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(serc19_cmsmodel PRIVATE
  ${Geant4_LIBRARIES}
  ROOT::Core ROOT::RIO ROOT::Hist ROOT::Tree ROOT::Matrix
  ROOT::MathCore ROOT::Graf ROOT::Gpad
)

#----------------------------------------------------------------------------
# Copy the macro files to the build directory so the executable can be run
# from there
set(SERC19_SCRIPTS
  gui.mac
  icons.mac
  init_vis.mac
  run.mac
  vis.mac
)

foreach(_script ${SERC19_SCRIPTS})
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    ${PROJECT_BINARY_DIR}/${_script}
    COPYONLY
  )
endforeach()

#----------------------------------------------------------------------------
# Install the executable to 'bin' directory under CMAKE_INSTALL_PREFIX
install(TARGETS serc19_cmsmodel DESTINATION bin)

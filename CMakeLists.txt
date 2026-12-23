# MicVault 2.0.0 - standalone source build (VST3 + Standalone).
# Licensed under the GNU Affero General Public License v3 (see LICENSE).
#
# Dependency (not included, see BUILD.md):
#   _tools/JUCE   JUCE 9.0.1   https://github.com/juce-framework/JUCE
cmake_minimum_required(VERSION 3.22)
project(MicVault VERSION 2.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(MICVAULT_JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/_tools/JUCE" CACHE PATH "JUCE source folder")
if(NOT EXISTS "${MICVAULT_JUCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "JUCE not found at ${MICVAULT_JUCE_DIR}. See BUILD.md.")
endif()
add_subdirectory("${MICVAULT_JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE")

add_subdirectory(plugins/MicVault)

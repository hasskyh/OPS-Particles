# Install script for directory: C:/Users/44793/VScode/OPS/apps/c/TeaLeaf

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "C:/Program Files (x86)/OPS")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "C:/MSYS2/mingw64/bin/objdump.exe")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "C:/MSYS2/home/44793/OPS-APPS/tea_leaf/user_types.h")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "C:/MSYS2/home/44793/OPS-APPS/tea_leaf" TYPE FILE FILES "C:/Users/44793/VScode/OPS/build_gcc/apps/c/TeaLeaf/tmp/user_types.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea.in;C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_bm_4.in")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "C:/MSYS2/home/44793/OPS-APPS/tea_leaf" TYPE FILE FILES
    "C:/Users/44793/VScode/OPS/apps/c/TeaLeaf/tea.in"
    "C:/Users/44793/VScode/OPS/apps/c/TeaLeaf/tea_bm_4.in"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_dev_seq.exe")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "C:/MSYS2/home/44793/OPS-APPS/tea_leaf" TYPE EXECUTABLE FILES "C:/Users/44793/VScode/OPS/build_gcc/apps/c/TeaLeaf/tea_leaf_dev_seq.exe")
  if(EXISTS "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_dev_seq.exe" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_dev_seq.exe")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "C:/MSYS2/mingw64/bin/strip.exe" "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_dev_seq.exe")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_seq.exe")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "C:/MSYS2/home/44793/OPS-APPS/tea_leaf" TYPE EXECUTABLE FILES "C:/Users/44793/VScode/OPS/build_gcc/apps/c/TeaLeaf/tea_leaf_seq.exe")
  if(EXISTS "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_seq.exe" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_seq.exe")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "C:/MSYS2/mingw64/bin/strip.exe" "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_seq.exe")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_openmp.exe")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "C:/MSYS2/home/44793/OPS-APPS/tea_leaf" TYPE EXECUTABLE FILES "C:/Users/44793/VScode/OPS/build_gcc/apps/c/TeaLeaf/tea_leaf_openmp.exe")
  if(EXISTS "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_openmp.exe" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_openmp.exe")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "C:/MSYS2/mingw64/bin/strip.exe" "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_openmp.exe")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_tiled.exe")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "C:/MSYS2/home/44793/OPS-APPS/tea_leaf" TYPE EXECUTABLE FILES "C:/Users/44793/VScode/OPS/build_gcc/apps/c/TeaLeaf/tea_leaf_tiled.exe")
  if(EXISTS "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_tiled.exe" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_tiled.exe")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "C:/MSYS2/mingw64/bin/strip.exe" "$ENV{DESTDIR}/C:/MSYS2/home/44793/OPS-APPS/tea_leaf/tea_leaf_tiled.exe")
    endif()
  endif()
endif()


# @author Oliver Thomson Brown

if (ENABLE_MUSA)
  # For MUSA, we compile gpu source files with mcc as custom commands
  # since CMake doesn't natively support MUSA language

  set(MUSA_GPU_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/gpu_config.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/gpu_subroutines.cpp
  )

  # Collect include directories from the QuEST target
  get_target_property(_quest_inc QuEST INCLUDE_DIRECTORIES)

  set(MUSA_COMPILE_FLAGS
    -mtgpu
    --cuda-gpu-arch=mp_${MUSA_ARCH}
    -std=c++17
    -O2
    -fPIC
    -x cuda
  )

  # Build include flag list
  set(MUSA_INCLUDE_FLAGS "")
  foreach(_inc ${_quest_inc})
    # Skip generator expressions for now
    string(FIND "${_inc}" "$<" _pos)
    if(_pos EQUAL -1)
      list(APPEND MUSA_INCLUDE_FLAGS "-I${_inc}")
    endif()
  endforeach()
  list(APPEND MUSA_INCLUDE_FLAGS "-I${CMAKE_SOURCE_DIR}")
  list(APPEND MUSA_INCLUDE_FLAGS "-I${CMAKE_BINARY_DIR}")
  list(APPEND MUSA_INCLUDE_FLAGS "-I${MUSA_INCLUDE_DIRS}")

  set(MUSA_OBJ_FILES "")
  foreach(_src ${MUSA_GPU_SOURCES})
    get_filename_component(_name ${_src} NAME_WE)
    set(_obj "${CMAKE_CURRENT_BINARY_DIR}/${_name}.o")

    add_custom_command(
      OUTPUT ${_obj}
      COMMAND ${MUSA_MCC_EXECUTABLE}
        ${MUSA_COMPILE_FLAGS}
        ${MUSA_INCLUDE_FLAGS}
        -c ${_src} -o ${_obj}
      DEPENDS ${_src}
      COMMENT "Compiling MUSA: ${_name}.cpp"
      VERBATIM
    )
    list(APPEND MUSA_OBJ_FILES ${_obj})
  endforeach()

  add_custom_target(musa_gpu_objects DEPENDS ${MUSA_OBJ_FILES})

  # Create an imported static library from the object files
  add_library(musa_gpu_objs OBJECT IMPORTED GLOBAL)
  set_target_properties(musa_gpu_objs PROPERTIES
    IMPORTED_OBJECTS "${MUSA_OBJ_FILES}"
  )
  add_dependencies(musa_gpu_objs musa_gpu_objects)

  target_sources(QuEST PRIVATE $<TARGET_OBJECTS:musa_gpu_objs>)

else()
  # Original CUDA/HIP/CPU path
  target_sources(QuEST
    PRIVATE
    gpu_config.cpp
    gpu_subroutines.cpp
  )

  if (ENABLE_CUDA)
    set_source_files_properties(
      gpu_config.cpp
      gpu_subroutines.cpp
      TARGET_DIRECTORY QuEST
      PROPERTIES
      LANGUAGE CUDA
    )
  endif()

  if (ENABLE_HIP)
    set_source_files_properties(
      gpu_config.cpp
      gpu_subroutines.cpp
      TARGET_DIRECTORY QuEST
      PROPERTIES
      LANGUAGE HIP
    )
  endif()
endif()

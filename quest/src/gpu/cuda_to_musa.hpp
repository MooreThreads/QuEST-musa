#ifndef CUDA_TO_MUSA_HPP
#define CUDA_TO_MUSA_HPP

#include <musa.h>
#include <musa_runtime.h>
#include <musa_fp16.h>

// Set of macros pointing CUDA functions to their analogous MUSA function.
// Modelled after cuda_to_hip.hpp for AMD HIP support already in QuEST.

// ---- Error types ----
#define cudaError musaError_t
#define cudaError_t musaError_t
#define cudaSuccess musaSuccess
#define cudaErrorMemoryAllocation musaErrorMemoryAllocation
#define cudaErrorInsufficientDriver musaErrorInsufficientDriver
#define cudaErrorNoDevice musaErrorNoDevice

// ---- Device properties ----
#define cudaDeviceProp musaDeviceProp
#define cudaUUID_t musaUUID_t

// ---- Event types ----
#define cudaEvent_t musaEvent_t

// ---- Device management ----
#define cudaGetDevice musaGetDevice
#define cudaSetDevice musaSetDevice
#define cudaGetDeviceCount musaGetDeviceCount
#define cudaGetDeviceProperties musaGetDeviceProperties
#define cudaDeviceGetAttribute musaDeviceGetAttribute
#define cudaDeviceSynchronize musaDeviceSynchronize
#define cudaGetLastError musaGetLastError
#define cudaGetErrorString musaGetErrorString
#define cudaThreadSynchronize musaDeviceSynchronize

// ---- Device attributes ----
#define cudaDevAttrMemoryPoolsSupported musaDevAttrMemoryPoolsSupported
#define cudaDevAttrMaxThreadsPerBlock musaDevAttrMaxThreadsPerBlock
#define cudaDevAttrMultiProcessorCount musaDevAttrMultiProcessorCount

// ---- Memory management ----
#define cudaMalloc musaMalloc
#define cudaFree musaFree
#define cudaMemcpy musaMemcpy
#define cudaMemcpyAsync musaMemcpyAsync
#define cudaMemset musaMemset
#define cudaMemGetInfo musaMemGetInfo
#define cudaFreeHost musaFreeHost
#define cudaHostAlloc musaHostAlloc
#define cudaHostAllocDefault musaHostAllocDefault

// ---- Memory copy directions ----
#define cudaMemcpyDeviceToHost musaMemcpyDeviceToHost
#define cudaMemcpyHostToDevice musaMemcpyHostToDevice
#define cudaMemcpyDeviceToDevice musaMemcpyDeviceToDevice

// ---- Event management ----
#define cudaEventCreate musaEventCreate
#define cudaEventRecord musaEventRecord
#define cudaEventSynchronize musaEventSynchronize
#define cudaEventElapsedTime musaEventElapsedTime

// ---- Complex types ----
#include <muComplex.h>
#define cuFloatComplex muFloatComplex
#define cuDoubleComplex muDoubleComplex
#define make_cuFloatComplex make_muFloatComplex
#define make_cuDoubleComplex make_muDoubleComplex

// ---- Texture ----
#define cudaReadModeElementType musaReadModeElementType

// ---- Misc ----
static void __attribute__((unused)) check(const musaError_t err, const char *const file, const int line)
{
  if (err == musaSuccess) return;
  fprintf(stderr,"MUSA ERROR AT LINE %d OF FILE '%s': %s\n",line,file,musaGetErrorString(err));
  fflush(stderr);
  exit(err);
}

#endif //CUDA_TO_MUSA_HPP

// Header files
// Standard headers
#include<stdio.h>
#include<stdlib.h> // for exit() and EXIT_FAILURE

// OpenCL headers
#include<CL/opencl.h>

// Global variables
const int iNumberOfArrayElements = 5;

// Opencl specific variables
cl_platform_id psh_oclPlatformID; //
cl_device_id psh_oclDeviceID;

cl_context psh_oclContext = NULL;
cl_command_queue psh_oclCommandQueue = NULL;

cl_program psh_oclProgram = NULL;
cl_kernel psh_oclKernel = NULL;

// Host arrays (CPU)
float* psh_hostInput1 = NULL;
float* psh_hostInput2 = NULL;
float* psh_hostOutput = NULL;

// Device arrays
cl_mem psh_deviceInput1 = NULL;
cl_mem psh_deviceInput2 = NULL;
cl_mem psh_deviceOutput = NULL;

// OpenCL kernel
const char *psh_oclSourceCode = 
"__kernel void vecAddGPU(__global float* in1, __global float* in2, __global float* out, int len)"\
"{"\
"int i = get_global_id(0);"\
"if (i < len)"\
"{"\
"out[i]=in1[i]+in2[i];"\
"}"\
"}";

// Entry point function
int main(void)
{
    // Function declaration
    void cleanup(void);

    // variable declaration
    int size = iNumberOfArrayElements * sizeof(float);
    cl_int result;

    // code 
    // host memory allocation
    psh_hostInput1 = (float*)malloc(size);
    if (psh_hostInput1 == NULL)
    {
        printf("Host memory allocation is failed for psh_hostInput1 array. \n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_hostInput2 = (float*)malloc(size);
    if (psh_hostInput2 == NULL)
    {
        printf("Host memory allocation is failed for psh_hostInput2 array. \n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_hostOutput = (float*)malloc(size);
    if (psh_hostOutput == NULL)
    {
        printf("Host memory allocation is failed for psh_hostOutput array. \n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // filling values into host arrays
    psh_hostInput1[0] = 101.0;
    psh_hostInput1[1] = 102.0; 
    psh_hostInput1[2] = 103.0; 
    psh_hostInput1[3] = 104.0; 
    psh_hostInput1[4] = 105.0;
    
    psh_hostInput2[0] = 201.0;
    psh_hostInput2[1] = 202.0; 
    psh_hostInput2[2] = 203.0; 
    psh_hostInput2[3] = 204.0; 
    psh_hostInput2[4] = 205.0;

    // get OpenCL supporting platform's ID
    result = clGetPlatformIDs(1, &psh_oclPlatformID, NULL);

    if (result != CL_SUCCESS)
    {
        printf("clGetPlatformIDs() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // get OpenCL supporting CPU device's ID
    result = clGetDeviceIDs(psh_oclPlatformID, CL_DEVICE_TYPE_GPU, 1, &psh_oclDeviceID, NULL);

    if (result != CL_SUCCESS)
    {
        printf("clGetDeviceIDs() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Create OpenCL compute context
    psh_oclContext = clCreateContext(NULL, 1, &psh_oclDeviceID, NULL, NULL, &result);
    if (result != CL_SUCCESS)
    {
        printf("clCreateContext() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Create command queue
    psh_oclCommandQueue = clCreateCommandQueue(psh_oclContext, psh_oclDeviceID, 0, &result);
    if (result != CL_SUCCESS)
    {
        printf("clCreateCommandQueue() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Create OpenCL program from .cl
    psh_oclProgram = clCreateProgramWithSource(psh_oclContext, 1, (const char **)&psh_oclSourceCode, NULL, &result);
    if (result != CL_SUCCESS)
    {
        printf("clCreateProgramWithSource() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // build OpenCL Program
    result = clBuildProgram(psh_oclProgram, 0, NULL, NULL, NULL, NULL);
    if (result != CL_SUCCESS)
    {
        size_t len;
        char buffer[2048];
        clGetProgramBuildInfo(psh_oclProgram, psh_oclDeviceID, CL_PROGRAM_BUILD_LOG, sizeof(buffer), buffer, &len);
        printf("Program Build Log: %s\n", buffer);
        printf("clBuildProgram() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Create OpenCL kernel by passing kernel function name that we used in .cl file
    psh_oclKernel = clCreateKernel(psh_oclProgram, "vecAddGPU", &result);
    if (result != CL_SUCCESS)
    {
        printf("clCreateKernel() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // device memory allocation
    psh_deviceInput1 = clCreateBuffer(psh_oclContext, CL_MEM_READ_ONLY, size, NULL, &result);
    if (result != CL_SUCCESS)
    {
        printf("clCreateBuffer() Failed for 1st Input Array: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_deviceInput2 = clCreateBuffer(psh_oclContext, CL_MEM_READ_ONLY, size, NULL, &result);
    if (result != CL_SUCCESS)
    {
        printf("clCreateBuffer() Failed for 2nd Input Array: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_deviceOutput = clCreateBuffer(psh_oclContext, CL_MEM_WRITE_ONLY, size, NULL, &result);
    if (result != CL_SUCCESS)
    {
        printf("clCreateBuffer() Failed for Output Array: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Set 0 based 0th argument i.e. psh_deviceInput1
    result = clSetKernelArg(psh_oclKernel, 0, sizeof(cl_mem), (void*)&psh_deviceInput1);
    if (result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed for 1st Argument: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Set 0 based 1st argument i.e. psh_deviceInput2
    result = clSetKernelArg(psh_oclKernel, 1, sizeof(cl_mem), (void*)&psh_deviceInput2);
    if (result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed for 2nd Argument: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Set 0 based 2nd argument i.e. psh_deviceOutput
    result = clSetKernelArg(psh_oclKernel, 2, sizeof(cl_mem), (void*)&psh_deviceOutput);
    if (result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed for 3rd Argument: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Set 0 based 3rd argument i.e. len
    result = clSetKernelArg(psh_oclKernel, 3, sizeof(cl_mem), (void*)&iNumberOfArrayElements);
    if (result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed for 4th Argument: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Write above 'input' device buffer to device memory
    result = clEnqueueWriteBuffer(psh_oclCommandQueue, psh_deviceInput1, CL_FALSE, 0, size, psh_hostInput1, 0, NULL, NULL);
    if (result != CL_SUCCESS)
    {
        printf("clEnqueueWriteBuffer() Failed for 1st Input Device Buffer: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    result = clEnqueueWriteBuffer(psh_oclCommandQueue, psh_deviceInput2, CL_FALSE, 0, size, psh_hostInput2, 0, NULL, NULL);
    if (result != CL_SUCCESS)
    {
        printf("clEnqueueWriteBuffer() Failed for 1st Input Device Buffer: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Kernel Configuration
    size_t global_size = 5; // 1-D 5 element array operation
    result = clEnqueueNDRangeKernel(psh_oclCommandQueue, psh_oclKernel, 1, NULL, &global_size, NULL, 0, NULL, NULL);
    if (result != CL_SUCCESS)
    {
        printf("clEnqueueNDRangeKernel() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // finish OpenCL command queue
    clFinish(psh_oclCommandQueue);

    // read back result from the device (i.e from psh_deviceOutput) into CPU variable (i.e psh_hostOutput)
    result = clEnqueueReadBuffer(psh_oclCommandQueue, psh_deviceOutput, CL_TRUE, 0, size, psh_hostOutput, 0, NULL, NULL);
    if (result != CL_SUCCESS)
    {
        printf("clEnqueueReadBuffer() Failed: %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Display Result
    int i;
    for (i = 0; i < iNumberOfArrayElements; i++)
    {
        printf("%f + %f = %f\n", psh_hostInput1[i], psh_hostInput2[i], psh_hostOutput[i]);
    }

    // clenup
    cleanup();
    return(0);
}

void cleanup(void)
{
    // Code
    if (psh_deviceOutput)
    {
        clReleaseMemObject(psh_deviceOutput);
        psh_deviceOutput = NULL;
    }

    if (psh_deviceInput2)
    {
        clReleaseMemObject(psh_deviceInput2);
        psh_deviceInput2 = NULL;
    }

    if (psh_deviceInput1)
    {
        clReleaseMemObject(psh_deviceInput1);
        psh_deviceInput1 = NULL;
    }

    if (psh_oclKernel)
    {
        clReleaseKernel(psh_oclKernel);
        psh_oclKernel = NULL;
    }

    if (psh_oclProgram)
    {
        clReleaseProgram(psh_oclProgram);
        psh_oclProgram = NULL;
    }

    if (psh_oclCommandQueue)
    {
        clReleaseCommandQueue(psh_oclCommandQueue);
        psh_oclCommandQueue = NULL;
    }

    if (psh_oclContext)
    {
        clReleaseContext(psh_oclContext);
        psh_oclContext = NULL;
    }

    if (psh_hostOutput)
    {
        free(psh_hostOutput);
        psh_hostOutput = NULL;
    }

    if (psh_hostInput2)
    {
        free(psh_hostInput2);
        psh_hostInput2 = NULL;
    }

    if (psh_hostInput1)
    {
        free(psh_hostInput1);
        psh_hostInput1 = NULL;
    }
}


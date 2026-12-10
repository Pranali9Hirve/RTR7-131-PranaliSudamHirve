// header files
// standard headers
#include <stdio.h>
#include <math.h> // fabs()

// OpenCL headers
#include <CL/opencl.h>
#include "helper_timer.h"

// macros
#define BLOCK_WIDTH 64

// global variables
cl_platform_id psh_oclPlatformID;
cl_device_id psh_oclDeviceID;

cl_context psh_oclContext = NULL;
cl_command_queue psh_oclCommandQueue = NULL;

cl_program psh_oclProgram = NULL;
cl_kernel psh_oclKernel = NULL;

int *psh_hostA = NULL;
int *psh_hostB = NULL;
int *psh_hostC = NULL;
int *gold = NULL;

cl_mem psh_deviceA = NULL;
cl_mem psh_deviceB = NULL;
cl_mem psh_deviceC = NULL;

float psh_timeOnCPU = 0.0f;
float psh_timeOnGPU = 0.0f;

// OpenCL kernel
const char *psh_oclSourceCode = "__kernel void matMulGPU(__global int *A, __global int *B, __global int *C, int psh_numARows, int psh_numAColumns, int psh_numBColumns, int psh_numcColumns)"
                                "{"
                                "int row=get_global_id(0);"
                                "int column=get_global_id(1); "
                                "if ((row < psh_numARows) && (column < psh_numBColumns))"
                                "{"
                                "int value=0;"
                                "for (int k=0; k < psh_numAColumns; k++)"
                                "{"
                                "int a=A[row * psh_numAColumns + k];"
                                "int b=B[k * psh_numBColumns + column];"
                                "value += a*b;"
                                "}"
                                "C[row * psh_numcColumns + column]=value;"
                                "}"
                                "}";

int main(int argc, char *argv[])
{
    // function declarations
    void InitA(int *data, int, int);
    void InitB(int *data, int, int);
    void matMulCPU(int *, int *, int *, int, int, int, int);
    void cleanup(void);

    // variable declarations
    int psh_numARows = BLOCK_WIDTH;
    int psh_numAColumns = BLOCK_WIDTH;
    int psh_numBRows = BLOCK_WIDTH;
    int psh_numBColumns = BLOCK_WIDTH;

    int psh_numCRows = psh_numARows;
    int psh_numCColumns = psh_numBColumns;

    int psh_numGoldRows = psh_numARows;
    int psh_numGoldColumns = psh_numBColumns;

    int sizeA = psh_numARows * psh_numAColumns * sizeof(int);
    int sizeB = psh_numBRows * psh_numBColumns * sizeof(int);
    int sizeC = psh_numCRows * psh_numCColumns * sizeof(int);
    int sizeGold = psh_numGoldRows * psh_numGoldColumns * sizeof(int);

    cl_int psh_result;

    // code
    // host memory allocation
    psh_hostA = (int *)malloc(sizeA);
    if (psh_hostA == NULL)
    {
        printf("Host Memory allocation is failed for psh_hostA matrix. \n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_hostB = (int *)malloc(sizeB);
    if (psh_hostB == NULL)
    {
        printf("Host Memory allocation is failed for psh_hostB matrix. \n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_hostC = (int *)malloc(sizeC);
    if (psh_hostC == NULL)
    {
        printf("Host Memory allocation is  failed for psh_hostC matrix.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    gold = (int *)malloc(sizeGold);
    if (gold == NULL)
    {
        printf("Host Memory allocation is failed for gold matrix. \n");
        cleanup();
        ;
        exit(EXIT_FAILURE);
    }

    // printing matrix dimensions & sizes
    printf("The Dimensions Of Matrix 'psh_hostA' Are : %d x %d \n", psh_numBRows, psh_numAColumns);
    printf("The Dimensions Of Matrix 'psh_hostB' Are : %d x %d \n", psh_numBRows, psh_numBColumns);
    printf("The Dimensions Of Matrix 'psh_hostC' Are : %d x %d \n", psh_numCRows, psh_numCColumns);

    printf("The Dimensions Of Matrix 'gold' Are : %d x %d \n", psh_numGoldRows, psh_numGoldColumns);

    printf("Size Of Matrix psh_hostA = %d\n", sizeA);
    printf("Size Of Matrix psh_hostB = %d\n", sizeB);
    printf("Size Of Matrix psh_hostC = %d\n", sizeC);

    printf("Size Of Matrix gold = %d\n", sizeGold);
    // fill source matrices
    InitA(psh_hostA, psh_numARows, psh_numAColumns);
    InitB(psh_hostB, psh_numBRows, psh_numBColumns);

    // get OpenCL supporting platform's ID
    psh_result = clGetPlatformIDs(1, &psh_oclPlatformID, NULL);
    if (psh_result != CL_SUCCESS)
    {
        printf("clGetPlatformIDs() Failed : %d \n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // get OpenCL supporting CPU device's ID
    psh_result = clGetDeviceIDs(psh_oclPlatformID, CL_DEVICE_TYPE_GPU, 1, &psh_oclDeviceID, NULL);
    if (psh_result != CL_SUCCESS)
    {
        printf("clGetDeviceIDs() Failed : %d\n", psh_result);
        cleanup();
        ;
        exit(EXIT_FAILURE);
    }

    // create OpenCL compute context
    psh_oclContext = clCreateContext(NULL, 1, &psh_oclDeviceID, NULL, NULL, &psh_result);
    if (psh_result != CL_SUCCESS)
    {
        printf("clCreateContext() Failed : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // create command queue
    psh_oclCommandQueue = clCreateCommandQueue(psh_oclContext, psh_oclDeviceID, 0, &psh_result);
    if (psh_result != CL_SUCCESS)
    {
        printf("clCreateCommandQueue() Failed : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Create OPenCL Program from .cl
    psh_oclProgram = clCreateProgramWithSource(psh_oclContext, 1, (const char **)&psh_oclSourceCode, NULL, &psh_result);
    if (psh_result != CL_SUCCESS)
    {
        printf("clCreateProgramWithSource() Failed : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // build OpenCL program
    psh_result = clBuildProgram(psh_oclProgram, 0, NULL, NULL, NULL, NULL);
    if (psh_result != CL_SUCCESS)
    {
        size_t len;
        char buffer[2048];
        clGetProgramBuildInfo(psh_oclProgram, psh_oclDeviceID, CL_PROGRAM_BUILD_LOG, sizeof(buffer), buffer, &len);
        printf("Program Build Log : %s\n", buffer);
        printf("clBuildProgram() Failed : %d \n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // create OpenCL kernel by passing kernel function name that we user in .cl file
    psh_oclKernel = clCreateKernel(psh_oclProgram, "matMulGPU", &psh_result);
    if (psh_result != CL_SUCCESS)
    {
        printf("clCreateKernel() Failed : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // device memory allocation
    psh_deviceA = clCreateBuffer(psh_oclContext, CL_MEM_READ_ONLY, sizeA, NULL, &psh_result);
    if (psh_result != CL_SUCCESS)
    {
        printf("clCreateBuffer() Failed for 1st Input Matrix: %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_deviceB = clCreateBuffer(psh_oclContext, CL_MEM_READ_ONLY, sizeB, NULL, &psh_result);
    if (psh_result != CL_SUCCESS)
    {
        printf("clCreateBuffer() Failed for 2nd Input Matrix: %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_deviceC = clCreateBuffer(psh_oclContext, CL_MEM_WRITE_ONLY, sizeC, NULL, &psh_result);
    if (psh_result != CL_SUCCESS)
    {
        printf("clCreateBuffer() Failed for Output Matrix: %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 0th argument i.e. psh_deviceA
    psh_result = clSetKernelArg(psh_oclKernel, 0, sizeof(cl_mem), (void *)&psh_deviceA);
    if (psh_result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed For 1st Argument : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 1st argument i.e. psh_deviceB
    psh_result = clSetKernelArg(psh_oclKernel, 1, sizeof(cl_mem), (void *)&psh_deviceB);
    if (psh_result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed For 2nd Argument : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 2nd argument i.e. psh_deviceC
    psh_result = clSetKernelArg(psh_oclKernel, 2, sizeof(cl_mem), (void *)&psh_deviceC);
    if (psh_result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed For 3rd Argument : %d \n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 3rd argument i.e. psh_numARows
    psh_result = clSetKernelArg(psh_oclKernel, 3, sizeof(cl_int), (void *)&psh_numARows);
    if (psh_result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed For 4th Argument : %d \n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 4th argument i.e. psh_numAColumns
    psh_result = clSetKernelArg(psh_oclKernel, 4, sizeof(cl_int), (void *)&psh_numAColumns);
    if (psh_result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed For 5th Argument : %d \n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 5th argument i.e. psh_numBColumns
    psh_result = clSetKernelArg(psh_oclKernel, 5, sizeof(cl_int), (void *)&psh_numBColumns);
    if (psh_result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed For 6th Argument : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set ø based 6th argument i.e. psh_numCColumns
    psh_result = clSetKernelArg(psh_oclKernel, 6, sizeof(cl_int), (void *)&psh_numCColumns);
    if (psh_result != CL_SUCCESS)
    {
        printf("clSetKernelArg() Failed For 7th Argument : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // write above 'input' device buffer to device memory
    psh_result = clEnqueueWriteBuffer(psh_oclCommandQueue, psh_deviceA, CL_FALSE, 0, sizeA, psh_hostA, 0, NULL, NULL);
    if (psh_result != CL_SUCCESS)
    {
        printf("clEnqueuWriteBuffer() Failed For 1st Input Device Buffer : %d \n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    psh_result = clEnqueueWriteBuffer(psh_oclCommandQueue, psh_deviceB, CL_FALSE, 0, sizeB, psh_hostB, 0, NULL, NULL);
    if (psh_result != CL_SUCCESS)
    {
        printf("clEnqueueWriteBuffer() Failed For 2nd Input Device Buffer : %d \n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // kernel configuration
    size_t globalWorkSize[2];
    globalWorkSize[0] = BLOCK_WIDTH;
    globalWorkSize[1] = BLOCK_WIDTH;

    // start timer
    StopWatchInterface *timer = NULL;
    sdkCreateTimer(&timer);
    sdkStartTimer(&timer);

    psh_result = clEnqueueNDRangeKernel(psh_oclCommandQueue, psh_oclKernel, 2, NULL, globalWorkSize, NULL, 0, NULL, NULL);
    if (psh_result != CL_SUCCESS)
    {
        printf("clEnqueueNDRangeKernel() Failed : %d\n", psh_result);
        cleanup();
        ;
        exit(EXIT_FAILURE);
    }

    // finish OpenCLcommand queue
    clFinish(psh_oclCommandQueue);

    // stop timer
    sdkStopTimer(&timer);
    psh_timeOnGPU = sdkGetTimerValue(&timer);
    sdkDeleteTimer(&timer);

    // read back psh_result from the device (i.e from deviceOutput) into cpu variable (i.e hostOutput)
    psh_result = clEnqueueReadBuffer(psh_oclCommandQueue, psh_deviceC, CL_TRUE, 0, sizeC, psh_hostC, 0, NULL, NULL);
    if (psh_result != CL_SUCCESS)
    {
        printf("clEnqueueReadBuffer() Failed : %d\n", psh_result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // matrix multiplication on host
    matMulCPU(psh_hostA, psh_hostB, gold, psh_numARows, psh_numAColumns, psh_numBColumns, psh_numCColumns);

    // comparison
    int breakValue = -1;
    bool bAccuracy = true;
    for (int i = 0; i < psh_numCRows * psh_numCColumns; i++)
    {
        int val1 = gold[i];
        int val2 = psh_hostC[i];
        if (val1 != val2)
        {
            bAccuracy = false;
            breakValue = i;
            break;
        }
    }

    char str[128];
    if (bAccuracy == false)
        sprintf(str, "Comparison of CPU and GPU Matrix Multiplication is not accurate at array index %d", breakValue);
    else
        sprintf(str, "Comparison of CPU and GPU Matrix Multiplication is accurate");
    printf("Time taken for Matrix Multiplication on CPU = %.6f\n", psh_timeOnCPU);
    printf("Time taken for Matrix Multiplication on GPU = %.6f\n", psh_timeOnGPU);
    printf("%s\n", str);

    // cleanup
    cleanup();
    return (0);
}

void InitA(int *data, int row, int col)
{
    int num = 1;
    // code
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            *(data + i * col + j) = num;
            num++;
        }
    }
}

void InitB(int *data, int row, int col)
{
    int num = BLOCK_WIDTH;
    // code
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            *(data + i * col + j) = num;
            num--;
        }
    }
}

void matMulCPU(int *A, int *B, int *C, int psh_numARows, int psh_numAColumns, int psh_numBColumns, int psh_numCColumns)
{
    // code
    StopWatchInterface *timer = NULL;
    sdkCreateTimer(&timer);
    sdkStartTimer(&timer);

    for (int i = 0; i < psh_numARows; ++i)
    {
        for (int j = 0; j < psh_numBColumns; ++j)
        {
            int value = 0.0f;
            for (int k = 0; k < psh_numAColumns; ++k)
            {
                int a = A[i * psh_numAColumns + k];
                int b = B[k * psh_numBColumns + j];
                value += a * b;
            }
            C[i * psh_numCColumns + j] = value;
        }
    }

    sdkStopTimer(&timer);
    psh_timeOnCPU = sdkGetTimerValue(&timer);
    sdkDeleteTimer(&timer);

    timer = NULL;
}

void cleanup(void)
{
    // code
    if (psh_deviceC)
    {
        clReleaseMemObject(psh_deviceC);
        psh_deviceC = NULL;
    }

    if (psh_deviceB)
    {
        clReleaseMemObject(psh_deviceB);
        psh_deviceB = NULL;
    }

    if (psh_deviceA)
    {
        clReleaseMemObject(psh_deviceA);
        psh_deviceA = NULL;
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

    if (gold)
    {
        free(gold);
        gold = NULL;
    }

    if (psh_hostC)
    {
        free(psh_hostC);
        psh_hostC = NULL;
    }

    if (psh_hostB)
    {
        free(psh_hostB);
        psh_hostB = NULL;
    }

    if (psh_hostA)
    {
        free(psh_hostA);
        psh_hostA = NULL;
    }
}

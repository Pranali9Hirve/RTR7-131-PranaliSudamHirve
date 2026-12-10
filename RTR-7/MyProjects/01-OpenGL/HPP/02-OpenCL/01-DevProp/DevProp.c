#include<stdio.h>

// OpenCL headers
#include<CL/opencl.h>
#include <stdlib.h>

int main(void)
{
    // Function Declarations
    void PrintOpenCLDeviceProperties(void);

    // Code
    PrintOpenCLDeviceProperties();
}

void PrintOpenCLDeviceProperties(void)
{
    // Code
    printf("OpenCL Information: \n");
    printf("============================================================\n");

    cl_int psh_result;
    cl_platform_id psh_ocl_platform_id;
    cl_uint psh_dev_count;
    cl_device_id *psh_ocl_device_ids;
    char oclPlatformInfo[512];

    // get first platform id
    psh_result = clGetPlatformIDs(1, &psh_ocl_platform_id, NULL);

    if (psh_result != CL_SUCCESS)
    {
        printf("clGetPlatformIDs() failed \n");
        exit(EXIT_FAILURE);
    }

    // get GPU device count
    psh_result = clGetDeviceIDs(psh_ocl_platform_id, CL_DEVICE_TYPE_GPU, 0, NULL, &psh_dev_count);
    if (psh_result != CL_SUCCESS)
    {
        printf("clGetDeviceIDs() failed \n");
        exit(EXIT_FAILURE);
    }
    else if (psh_dev_count == 0)
    {
        printf("There is no OpenCL supported Device on this System.\n");
        exit(EXIT_FAILURE);
    }
    else
    {
        // get platform name
        clGetPlatformInfo(psh_ocl_platform_id, CL_PLATFORM_NAME, 500, &oclPlatformInfo, NULL);
        printf("OpenCL supporting GPU platform name:  = %s\n", oclPlatformInfo);

        // get platform version
        clGetPlatformInfo(psh_ocl_platform_id, CL_PLATFORM_VERSION, 500, &oclPlatformInfo, NULL);
        printf("OpenCL supporting GPU platform version:  = %s\n", oclPlatformInfo);


        // print supporting device number
        printf("Total Number of OpenCL supporting GPU Device/Devices on this System = %d\n", psh_dev_count);

        // allocate memory to hold those device ids
        psh_ocl_device_ids = (cl_device_id*)malloc(sizeof(cl_device_id)*psh_dev_count);

        // get ids into allocated buffer

        clGetDeviceIDs(psh_ocl_platform_id, CL_DEVICE_TYPE_GPU, psh_dev_count, psh_ocl_device_ids, NULL);
        char psh_ocl_dev_prop[1024];
        int psh_i = 0;
        for (psh_i = 0; psh_i < (int)psh_dev_count; psh_i++)
        {
            printf("\n");

            printf("=====================================================\n");
            printf("********** GPU DEVICE GENERAL INFORMATION ***********\n");
            printf("=====================================================\n");

            printf("GPU Device Number: %d\n", psh_i);

            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_NAME, sizeof(psh_ocl_dev_prop), &psh_ocl_dev_prop, NULL);
            printf("GPU Device Name: %s\n", psh_ocl_dev_prop);

           clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_VENDOR, sizeof(psh_ocl_dev_prop), &psh_ocl_dev_prop, NULL);
            printf("GPU Device Vendor: %s.\n", psh_ocl_dev_prop);

            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DRIVER_VERSION, sizeof(psh_ocl_dev_prop), &psh_ocl_dev_prop, NULL);
            printf("GPU Device Driver Version: %s\n", psh_ocl_dev_prop);

            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_VERSION, sizeof(psh_ocl_dev_prop), &psh_ocl_dev_prop, NULL);
            printf("GPU Device OpenCL Version: %s\n", psh_ocl_dev_prop);

            cl_uint psh_clock_frequency;
            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_MAX_CLOCK_FREQUENCY, sizeof(psh_clock_frequency), &psh_clock_frequency, NULL);
            printf("GPU Device clock rate: %u\n", psh_clock_frequency);

           
            printf("\n");

            printf("********** GPU DEVICE MEMORY INFORMATION ************\n");
            printf("=====================================================\n");

            cl_ulong psh_mem_size;
            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_GLOBAL_MEM_SIZE, sizeof(psh_mem_size), &psh_mem_size, NULL);
            printf("GPU Device Global Memory: %llu Bytes\n", (unsigned long long)psh_mem_size);

            cl_device_local_mem_type  psh_local_mem_type;
            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_LOCAL_MEM_SIZE, sizeof(psh_mem_size), &psh_mem_size, NULL);
            printf("GPU Device local Memory: %llu Bytes\n", (unsigned long long)psh_mem_size);

            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_MAX_CONSTANT_BUFFER_SIZE, sizeof(psh_mem_size), &psh_mem_size, NULL);
            printf("GPU Device Constant buffer size: %llu Bytes\n", (unsigned long long)psh_mem_size);

            printf("\n");

            printf("****** GPU DEVICE COMPUTE INFORMATION ******\n");
            printf("=====================================================\n");

            cl_uint psh_compute_units;
            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_MAX_COMPUTE_UNITS, sizeof(psh_compute_units), &psh_compute_units, NULL);
            printf("GPU Device number of Parallel Processors Cores: %u\n", psh_compute_units);

            size_t psh_workitem_dims;
            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_MAX_WORK_ITEM_DIMENSIONS, sizeof(psh_workitem_dims), &psh_workitem_dims, NULL);
            printf("GPU Device Work Item Dimensions: %u\n", (unsigned int)psh_workitem_dims);

            size_t psh_workitem_size[3];
            clGetDeviceInfo(psh_ocl_device_ids[psh_i], CL_DEVICE_MAX_WORK_ITEM_SIZES, sizeof(psh_workitem_size), &psh_workitem_size, NULL);
            printf("GPU Device Work Item Sizes: %u%u%u\n", (unsigned int)psh_workitem_size[0], (unsigned int)psh_workitem_size[1], (unsigned int)psh_workitem_size[2]);
        }
        free(psh_ocl_device_ids);
    }  
}

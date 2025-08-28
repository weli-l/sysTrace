#pragma once
#include "../../include/common/macro.h"
#include <dlfcn.h>
#include <functional>
#include <string>
#include <stdint.h> 

#ifdef __cplusplus
extern "C"
{
#endif
    typedef int aclError;
    typedef void *aclrtStream;
    typedef void *aclrtFuncHandle;
    typedef void *aclrtDrvMemHandle;
    typedef int32_t rtError_t;
    typedef void* rtContext_t;

    typedef aclError (*aclInitFn)(const char *);
    typedef aclError (*aclrtMapMemFn)(void *, size_t, size_t, aclrtDrvMemHandle,
                                      uint64_t);
    typedef aclError (*aclrtLaunchKernelFn)(aclrtFuncHandle, int, void **,
                                            size_t *, aclrtStream, void *,
                                            void *);
    typedef rtError_t (*rtCtxCreateExFn)(rtContext_t *, uint32_t, int32_t);

    extern void *ascend_hal_handle;
    extern aclInitFn orig_aclInit;
    extern aclrtMapMemFn orig_aclrtMapMem;
    extern aclrtLaunchKernelFn orig_aclrtLaunchKernel;
    extern rtCtxCreateExFn orig_rtCtxCreateEx;

    aclError aclInit(const char *configPath);
    aclError aclrtMapMem(void *virPtr, size_t size, size_t offset,
                         aclrtDrvMemHandle handle, uint64_t flags);
    aclError aclrtLaunchKernel(aclrtFuncHandle func, int workDim,
                               void **workGroup, size_t *localWorkSize,
                               aclrtStream stream, void *event, void *config);
    rtError_t rtCtxCreateEx(rtContext_t *context, uint32_t flags, int32_t deviceId);

    static void *g_hal_lib = nullptr;
    aclInitFn orig_aclInit = nullptr;
    aclrtMapMemFn orig_aclrtMapMem = nullptr;
    aclrtLaunchKernelFn orig_aclrtLaunchKernel = nullptr;
    rtCtxCreateExFn orig_rtCtxCreateEx = nullptr;
    static std::once_flag init_flag;
    static void (*original_Initialize)() = nullptr;
    uint32_t (*original_mulGetRankId)(const std::string &) = NULL;
#ifdef __cplusplus
}
#endif
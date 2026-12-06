/* SPDX-License-Identifier: Apache-2.0 */
#include <kuda.h>
#include <kuda_sim.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
void vec_add(const float *, const float *, float *, int);
static void invoke_vec_add(const void *packed) {
    const unsigned char *p = packed;
    uint64_t a, b, c;
    int32_t count;
    memcpy(&a, p, 8); memcpy(&b, p+8, 8); memcpy(&c, p+16, 8);
    memcpy(&count, p+24, 4);
    vec_add((const float *)(uintptr_t)a, (const float *)(uintptr_t)b,
            (float *)(uintptr_t)c, count);
}
static const struct kuda_sim_kernel kernels[] = {
    { "vec_add", 4, { 8, 8, 8, 4 }, invoke_vec_add, 0 }
};
static const struct kuda_sim_module module = { KUDA_SIM_MODULE_MAGIC, 1, kernels };
#define CHECK(expr) do { CUresult rc = (expr); if (rc != KUDA_SUCCESS) { \
    fprintf(stderr, "%s -> %d\n", #expr, (int)rc); return EXIT_FAILURE; } } while (0)
int main(void) {
    enum { COUNT = 1027, BLOCK = 256 };
    int n = COUNT, devices = 0;
    size_t bytes = COUNT * sizeof(float);
    float a[COUNT], b[COUNT], out[COUNT];
    CUdevice dev;
    CUcontext ctx;
    CUmodule mod;
    CUfunction fn;
    CUdeviceptr da, db, dc;
    CUstream stream;
    CUevent done;
    for (int i = 0; i < n; i++) { a[i] = i * 0.25f; b[i] = (n - i) * 0.5f; }
    CHECK(kuInit(0));
    CHECK(kuDeviceGetCount(&devices));
    if (devices < 1) return EXIT_FAILURE;
    CHECK(kuDeviceGet(&dev, 0));
    CHECK(kuCtxCreate(&ctx, 0, dev));
    CHECK(kuModuleLoadData(&mod, &module));
    CHECK(kuModuleGetFunction(&fn, mod, "vec_add"));
    CHECK(kuMemAlloc(&da, bytes));
    CHECK(kuMemAlloc(&db, bytes));
    CHECK(kuMemAlloc(&dc, bytes));
    CHECK(kuMemcpyHtoD(da, a, bytes));
    CHECK(kuMemcpyHtoD(db, b, bytes));
    CHECK(kuStreamCreate(&stream, 0));
    CHECK(kuEventCreate(&done, 0));
    void *args[] = { &da, &db, &dc, &n };
    CHECK(kuLaunchKernel(fn, (COUNT + BLOCK - 1) / BLOCK, 1, 1, BLOCK, 1, 1, 0, stream, args, NULL));
    CHECK(kuEventRecord(done, stream));
    CHECK(kuEventSynchronize(done));
    CHECK(kuMemcpyDtoH(out, dc, bytes));
    for (int i = 0; i < n; i++)
        if (!isfinite(out[i]) || out[i] != a[i] + b[i]) {
            fprintf(stderr, "vec_add mismatch at %d: %g != %g\n", i, out[i], a[i] + b[i]);
            return EXIT_FAILURE;
        }
    CHECK(kuEventDestroy(done));
    CHECK(kuStreamDestroy(stream));
    CHECK(kuMemFree(dc)); CHECK(kuMemFree(db)); CHECK(kuMemFree(da));
    CHECK(kuModuleUnload(mod)); CHECK(kuCtxDestroy(ctx));
    printf("CPU_SIM_VEC_ADD_PASS (%d values)\n", n);
    return EXIT_SUCCESS;
}

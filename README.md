# VeriLoop-KUDA

VeriLoop-KUDA is an attributed source import of the KUDA compute layer from
[MisaZhu/EwokOS](https://github.com/MisaZhu/ewokos), with an added offline host
build and smoke test. Upstream source files are unchanged. Future work will
focus on portability and CUDA ecosystem coverage. This is not an NVIDIA
release, a complete CUDA replacement, or an independent operating system.

本仓库以 EwokOS 的 KUDA 为研发起点。上游代码按锁定版本原样保留；本次新增的只有宿主构建、验收测试、来源校验与说明。后续再做平台适配。没有迁入整个 EwokOS，也没有语音模型。

## 在宿主机验证核心 / Host verification

Linux x86-64 (or WSL), GNU Make, a C11-capable GCC or Clang, and `ar`.
Python 3 is used only for source verification. No network, GPU, CUDA toolkit,
or EwokOS checkout is needed for this test.

```sh
python3 tools/verify_import.py
make -j test
```

The test builds `build/libkuda.a`, compiles the upstream CPU variant of
`vec_add.cu`, and exercises KUDA initialization, contexts, memory copies,
module loading, kernel launch, stream and event handling, and checks all
1,027 outputs. It uses a one-operator test descriptor, not the full upstream
simulator operator registry. The test covers CPU simulation, not GPU hardware.

## 导入范围 / What was imported

| Path | Role |
| --- | --- |
| `projects/kuda/` | Public headers, core runtime, CPU simulation, operator sources, and upstream KUDA sample binaries and build scripts |
| `hardwares/qcom/8gen3/system/libs/kuda/` | Adreno hardware backend, shader sources, image-builder and board tests |
| `hardwares/qcom/8gen3/system/libs/adreno/` | Only the relevant public headers and host compiler integration helpers |
| `hardwares/nvidia/orin.nano/system/libs/ga10b/` and `system/drivers/gpud/` under the same board | Jetson GA10B shared driver and service, which consume KUDA's cubin and QMD code; the shared library also contains its upstream graphics-side code |
| `docs/wiki/28-kuda*.md` and selected upstream notes | Source references; links to unrelated EwokOS paths may point outside this import |

Board builds still require the pinned EwokOS SDK and the external or upstream
board dependencies listed in [the integration notes](notes/GPU-INTEGRATION.md).
The snapshot is an independent source repository, not a self-contained
Adreno/Jetson distribution. See [provenance and licensing](UPSTREAM.md).

## 边界 / Compatibility

KUDA covers a subset of the CUDA Driver API with `ku*` entry points. It is
not a PTX JIT, complete CUDA implementation, toolchain replacement, or
PyTorch backend. No GPU parity or performance claims are made here.

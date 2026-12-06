# GPU integration boundary

The board sources in this snapshot are preserved, not ported or board-tested.
The original platform Makefiles are not valid standalone build commands from
this reduced tree. For work on either physical board, start with an SDK build
of the pinned upstream EwokOS checkout (see UPSTREAM.md). Keep its platform
and SDK tree outside this project; use this import to develop and compare the
KUDA-related components without migrating the entire operating system.

## Qualcomm Snapdragon 8 Gen 3 / Adreno 690

- KUDA backend, image parser, shaders, operator-image generator, and board
  test entry are under `hardwares/qcom/8gen3/system/libs/kuda/`.
- Runtime prerequisites include EwokOS's platform build rules and staged
  sysroot (`libewoksys`, libc/gloss, libopenlibm), `libg2dclient`,
  the `g2dd` compute path, and the board's Adreno driver/HAL.
- The upstream host image build additionally consumes the Mesa-derived
  front end at `projects/opengl/libs/gles/pglcompiler` and board compiler
  at `hardwares/qcom/8gen3/system/libs/adrenocompiler`. These larger
  components remain pinned external dependencies and were not vendored.
- In the upstream SDK the KUDA Makefile builds `libkudabsp.a` and
  `ops.q8b`; its `test` target first needs the staged GUI/system libraries.
  The sequence is documented in the accompanying upstream test-flow note.

## NVIDIA Jetson Orin Nano / GA10B

- This is a shared driver and `gpud` integration path; it is not a generic
  interchangeable desktop NVIDIA backend or a standalone GPU compiler.
- The GA10B Makefile compiles the KUDA cubin parser and QMD builder directly
  from the core source. It also expects the EwokOS AArch64 SDK and sysroot,
  board BSP (including BPMP), the device service and GPU firmware/setup
  supplied by the upstream board build. No vendor firmware was imported.
- The pinned `projects/llm/docs/handover.md` records the upstream consumer
  integration. The full LLM demo is not included. This snapshot does not
  validate the Jetson driver, firmware boot chain or real GPU execution.

## CPU simulator scope

At this baseline, attempting to link every upstream CPU operator with its
full registry in the standalone host build exposed unresolved definitions:
`q5k_row`, `scale_f32`, `rms_add`, `gelu_mul`, `rms_add_scale`,
and `rms_add_scale_norm`. The offline smoke test instead binds the unchanged
upstream `vec_add` operator with a separate test descriptor. No upstream
source was modified, and the smoke test does not claim full operator coverage.

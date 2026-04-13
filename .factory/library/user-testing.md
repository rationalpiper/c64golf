# User Testing

Testing surface, tools, and resource cost classification.

## Validation Surface

**Primary surface:** C64 Ultimate hardware (physical device)
**Display:** HDMI output from C64U
**Input:** No user input required during tests (all tests are self-running demonstrations)

### How to Test

1. Compile .prg file using Oscar64 on Windows
2. Copy .prg to USB stick
3. Insert USB into C64 Ultimate
4. Load .prg from Ultimate menu (DMA Load)
5. Observe screen output
6. Report pass/fail based on visible results

### Testing Tools

- **Compilation verification:** Oscar64 command-line exit code (automated)
- **Hardware verification:** Manual visual inspection on C64U (user-driven)
- No agent-browser, tuistory, or automated UI testing applicable

### Test Programs and Expected Output

| Test | File | Expected Screen Output |
|------|------|----------------------|
| Toolchain | hello_test.prg | Text message visible, border/background colors changed |
| Polygon | polygon_test.prg | Hires bitmap with filled polygons at different positions and depths |
| Turbo | turbo_test.prg | Timing comparison text: 1MHz vs 48MHz cycle counts |
| REU | reu_test.prg | "PASS" / byte count / match confirmation text |

## Validation Concurrency

**Max concurrent validators: 1**

Rationale: Testing is sequential on a single physical C64U device. Only one .prg can run at a time. The user loads and tests one program, reports results, then moves to the next.

No parallelization is possible for hardware validation. Compilation can be parallelized on the Windows host but the bottleneck is hardware testing.

## Flow Validator Guidance: command-line

- Isolation boundary: repository working tree only (`C:\Users\marco\Desktop\c64-projects\c64golf`).
- Allowed operations: read sources, run Oscar64 compile/version commands, inspect generated `.prg` artifacts in `build/`.
- Do not modify gameplay/business logic files; validation should be read/execute-only unless recording report artifacts.
- Do not depend on manual C64U observations when validating command-line assertions.

## Flow Validator Guidance: c64u-manual

- Isolation boundary: physical C64 Ultimate hardware validation path documented in this file.
- Automated validator limitation: cannot directly interact with C64U hardware in this environment.
- Treat hardware-only assertions as blocked unless explicit user-provided C64U evidence exists in mission artifacts.
- Do not fabricate manual results; record concrete blocker details and required operator actions (USB deploy + screen confirmation).

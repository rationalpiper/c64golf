---
name: c64-proof-writer
description: Writes Oscar64 C proof-of-concept programs for C64 Ultimate hardware validation
---

# C64 Proof Writer

NOTE: Startup and cleanup are handled by `worker-base`. This skill defines the WORK PROCEDURE.

## When to Use This Skill

Use for features that require writing Oscar64 C proof-of-concept programs that compile to .prg files for the C64 Ultimate. Each program tests a specific hardware or library capability.

## Required Skills

None. All testing is via Oscar64 compilation (command-line) and manual hardware verification by the user.

## Work Procedure

### Step 1: Understand the Proof

Read the feature description, preconditions, expectedBehavior, and verificationSteps carefully. Understand exactly what hardware/library capability is being proved and what the expected visual output should be.

Read `AGENTS.md` for Oscar64 compiler usage, hardware register details, and coding conventions. Read `.factory/library/architecture.md` for the overall test structure and Oscar64 library API reference.

### Step 2: Research Oscar64 API

Before writing code, read the relevant Oscar64 include headers to understand the actual API:
- For VIC-II: read `C:\Program Files\oscar64\include\c64\vic.h`
- For 3D math: read `C:\Program Files\oscar64\include\gfx\vector3d.h`
- For bitmap: read `C:\Program Files\oscar64\include\gfx\bitmap.h`
- For fixed math: read `C:\Program Files\oscar64\include\fixmath.h`
- For console: read `C:\Program Files\oscar64\include\conio.h`

Do NOT assume API function signatures. Read the actual headers to confirm struct names, function names, parameter types, and available constants. The project's design docs may reference functions that don't exist exactly as described.

Also check Oscar64 sample code for working patterns:
- Look for samples in `%userprofile%\documents\oscar64\samples\` if available
- Or reference the OscarTutorials repository patterns described in `.factory/library/`

### Step 3: Write the Test Program

Create the .c source file in `src/c64/game/`. Follow these conventions:
- Include a comment header with: test name, build command, expected visual output
- Display a title label on screen identifying the test (e.g., "C64 GOLF - REU TEST")
- For self-checking tests, display PASS/FAIL results on screen
- Keep code focused — only test what the feature requires
- Add comments explaining hardware register access and non-obvious logic

### Step 4: Compile and Verify

Compile the program using Oscar64:
```
& "C:\Program Files\oscar64\bin\oscar64.exe" -O2 -o=build\testname.prg src\c64\game\testname.c
```

If compilation fails:
1. Read the error messages carefully
2. Check the Oscar64 header files to verify correct API usage
3. Fix the code and recompile
4. Iterate until compilation succeeds with exit code 0

After successful compilation, verify the .prg file exists and has a reasonable size.

### Step 5: Document Expected Output

In code comments and in the handoff, clearly describe what the user should see when they load the .prg on C64U hardware. Be specific:
- What text appears and where
- What colors are visible
- What shapes are drawn
- What numbers are displayed
- What PASS/FAIL indicators appear

### Step 6: Run Validators

Run any available automated checks:
- Verify .prg file exists: `dir build\testname.prg`
- Verify file size is reasonable (not 0 bytes, not suspiciously large)

There are no unit tests or automated runtime tests for C64 code. The worker's responsibility ends at successful compilation and clear documentation of expected behavior.

## Example Handoff

```json
{
  "salientSummary": "Wrote reu_test.c that performs REU DMA stash/fetch round-trip with 1KB pattern data across bank 0 and bank 1. Compiled successfully to build/reu_test.prg (2847 bytes). Program displays 'REU DETECTED', performs transfers, and shows 'BANK 0: 1024 BYTES OK' and 'BANK 1: 1024 BYTES OK' on screen.",
  "whatWasImplemented": "src/c64/game/reu_test.c — REU presence detection via $DF00 read, DMA stash/fetch to bank 0 and bank 1, 1024-byte pattern data with byte-by-byte verification, on-screen results with pass/fail indicators.",
  "whatWasLeftUndone": "",
  "verification": {
    "commandsRun": [
      {
        "command": "& \"C:\\Program Files\\oscar64\\bin\\oscar64.exe\" -O2 -o=build\\reu_test.prg src\\c64\\game\\reu_test.c",
        "exitCode": 0,
        "observation": "Compiled without errors. Produced build/reu_test.prg (2847 bytes)."
      },
      {
        "command": "dir build\\reu_test.prg",
        "exitCode": 0,
        "observation": "File exists, 2847 bytes, timestamped correctly."
      }
    ],
    "interactiveChecks": [
      {
        "action": "Manual: User loads reu_test.prg on C64U via USB",
        "observed": "PENDING — requires hardware test by user. Expected: title 'C64 GOLF - REU TEST', REU detection message, bank 0 and bank 1 transfer results with byte counts."
      }
    ]
  },
  "tests": {
    "added": []
  },
  "discoveredIssues": []
}
```

## When to Return to Orchestrator

- Oscar64 compilation fails and you cannot resolve the error after 3 attempts (may indicate a compiler bug or missing library feature)
- A required Oscar64 header/function does not exist in the installed version
- The feature requires hardware testing that cannot be validated by compilation alone and you discover a fundamental approach issue
- The feature's preconditions are not met (e.g., depends on code from a prior feature that doesn't exist)

# Environment

Environment variables, external dependencies, and setup notes.

**What belongs here:** Required tools, external dependencies, dependency quirks, platform-specific notes.
**What does NOT belong here:** Service ports/commands (use `.factory/services.yaml`).

---

## Required Tools

| Tool | Version | Location | Purpose |
|------|---------|----------|---------|
| Oscar64 | v1.32.271+ | `C:\Program Files\oscar64\bin\oscar64.exe` | C cross-compiler for C64 |
| Python | 3.14.2 | System PATH | Helper scripts (future use) |
| Git | 2.52.0 | System PATH | Version control |
| Docker | 29.1.3 | System PATH | Build environment (optional, not used in Phase 1) |

## Oscar64 Installation Notes

- Program Files directory requires elevated PowerShell for updates (Start-Process -Verb RunAs)
- Future option: install to user-writable directory to avoid elevation requirement

## Oscar64 Quirks

- Command-line options use `=` syntax: `-o=file.prg` not `-o file.prg`
- No `--version` flag — version is only visible in release notes
- Installed headers are at `C:\Program Files\oscar64\include\`
- The `-e` flag runs a built-in emulator (not VICE), useful for basic logic testing
- The `-tm=reu` target flag mentioned in CLAUDE.md may not exist — REU access is via direct register writes
- Integer `int` is 16-bit on 6502; use `long` for 32-bit
- Float format is non-IEEE (Oscar64's own software float)

## Hardware

- **C64 Ultimate** with 16MB REU, 48MHz turbo support, HDMI output
- **USB stick** for .prg deployment
- No VICE emulator available for advanced feature testing

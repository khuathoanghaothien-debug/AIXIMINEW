# eCoder AI iOS — 0.1.0
Prototype source, not a signed IPA. Requires macOS, Xcode, Homebrew, CMake and XcodeGen.

1. `brew install cmake xcodegen`
2. `bash scripts/setup.sh`
3. Open `eCoder.xcodeproj`, select your signing team, connect an arm64 iPhone/iPad and Run. For IPA use Product > Archive > Distribute App with valid signing/provisioning.
4. Download Qwen2.5-Coder-1.5B-Instruct GGUF Q4_K_M separately, transfer to Files, import in Settings. Chat uses Qwen ChatML format. Other model families are not supported reliably.

Inference is CPU-only, local, with 4096-token context and 768 output tokens. No API calls. Model and chat history are stored in Application Support; source files are imported/exported individually. History is not encrypted beyond OS protection. Model weights are not bundled. No terminal, build, GitHub, multi-file project automation or Metal acceleration in this prototype. Large models may cause iOS memory termination. Use a small model first. Setup downloads dependencies; offline inference after installation.

Build and device inference have not been verified in the Linux authoring environment. The pinned llama.cpp API and linker settings require validation on macOS. No simulator build is configured.

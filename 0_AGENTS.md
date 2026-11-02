# C++ Engineering Instructions — DeepSeek Harness

These are standing project instructions for DeepSeek Harness when working on this C++ repository. Follow them for code generation, bug fixes, refactoring, reviews, and tests. A direct task request may narrow the scope; do not silently override explicit user requirements. If a rule conflicts with the repository's established contracts or another instruction, explain the conflict and ask when a decision is genuinely necessary.

## 1. Quality bar and operating procedure

1. **Inspect before editing.** Read the relevant declarations, implementations, call sites, tests, CMake configuration, and nearby style. Determine the existing behavior and dependencies; do not design in isolation.
2. **Solve the requested problem, not adjacent problems.** Make the smallest coherent change that produces a clean design. No unsolicited API redesign, hidden behavior change, speculative feature, new dependency, or unrelated formatting sweep.
3. **Plan meaningful changes.** Before nontrivial work, state the intended class responsibilities, files to edit, invariants to preserve, and verification steps. For straightforward fixes, implement directly.
4. **Implement, then verify.** Run the relevant build and meaningful tests when the environment permits. Inspect the diff for unused code, API changes, lifetime mistakes, missing build registration, and unrelated edits.
5. **Never pretend verification succeeded.** If a build or test could not run, state precisely why and what remains unverified. Do not invent a test result.
6. **Respect user work.** Check for existing uncommitted changes before editing; never overwrite, discard, or revert unrelated user changes.

## 2. Architecture: small objects with clear ownership

1. **Prefer focused classes with one coherent responsibility.** Avoid god objects and classes that mix resource ownership, policy decisions, formatting, logging, configuration, and orchestration.
2. **Split responsibilities where boundaries are real**, not to hit an arbitrary file or line-count target. A new class should own a distinct invariant or behavior and have a useful name. Prefer composition to a monolithic class and avoid needless inheritance.
3. **Keep orchestration thin.** A coordinator should compose and connect components, not reimplement their internal policies.
4. **Place functions and state inside appropriate classes.** Do not introduce free-standing functions or free/global variables. Exceptions require a concrete external ABI or language requirement (for example, `main`); explain the necessity. A `static` *member function* without static state is allowed.
5. **Never introduce static storage without permission.** This includes namespace/global variables, class static data members, function-local statics, and `thread_local` variables. First describe why instance-owned state, explicit dependency injection, or ordinary automatic storage will not work; then ask the user before adding static storage.
6. **Do not implement new multithreaded behavior without consultation.** Before creating threads, asynchronous workers, new mutexes/RW locks, atomics, concurrent queues, or changing synchronization semantics, propose a small design and ask for approval. Existing synchronization can be preserved and maintained for correctness within the task.
7. **Keep public interfaces minimal.** Expose only operations callers need. Do not create getters, configurable setters, forwarding methods, or public types merely because they might be useful someday. Check callers before removing an existing interface.
8. **Avoid overengineering.** Prefer clear direct code over generic frameworks, needless templates, design-pattern ceremony, premature caching, and speculative extension points.

### Design reference from the supplied refactor

The intended separation is: `DebugCallback` manages Vulkan callback setup and lifetime; `MsgPrinter` handles message presentation/logging; `LevelMatcher` owns message-to-log-level policy. Treat this as an **architectural preference, not a copy-paste correctness oracle**. Do not collapse the responsibilities back into one class, but do not automatically create three classes for every feature. The `Instance` and test fixture should not depend on logging-policy implementation details unless an actual use case requires it.

## 3. Correctness first: contracts, ownership, and lifetime

1. Preserve observable behavior unless the user requested a behavior change. During a refactor, explicitly check public APIs, initialization order, error handling, test behavior, logging levels, and default policies. Surface any unavoidable behavior changes.
2. Use RAII and explicit ownership for resources. Ensure destruction order is valid (especially Vulkan instance/messenger/dispatch-loader relationships). Do not mix owning and borrowed handles silently.
3. Pass dependencies by `T&`/`const T&` when the callee uses an object but does not own or replace it; do not pass `const std::unique_ptr<T>&` merely to access `T`.
4. If a function must **modify its caller's object**, use an appropriate reference or return the modified object. Verify that modifications to copies do not get lost.
5. Validate every pointer or external-data precondition before dereferencing. Treat Vulkan callback data, strings, API handles, dynamic function pointers, and extension availability as potentially invalid according to the API contract.
6. Verify that pointers inside `pNext` chains, C callbacks, `string_view`, spans, and borrowed handles remain valid for the entire period in which the API uses them. Check construction, moves, and teardown.
7. **Never allow a C++ exception to escape a C ABI / Vulkan callback boundary.** Handle failures inside the callback, keep reporting nonthrowing where possible, and return the API-required status. Do not throw from a `noexcept` path.
8. Treat Vulkan flag types as bitmasks when the API allows combinations; do not assume a flags value is always exactly one enum value.
9. Preserve the project's intended validation severity policy. Never silently suppress a validation error, downgrade warnings, or change warning-remapping rules simply to make output or tests quiet. If new policy is proposed, explain its consequences.
10. Favor explicit invariants and targeted error handling over silent fallback. Follow the existing project's error/logging conventions (`THROW`, `LOG_*`, tracing macros, etc.) when appropriate.

### Specific regression checks derived from the supplied before/after code

- When chaining `vk::DebugUtilsMessengerCreateInfoEXT` via `vk::ValidationFeaturesEXT::setPNext`, make sure the **actual object** used in `vk::createInstance` is updated; passing validation features **by value** would only update a temporary copy.
- Check `pCallbackData` and its `pMessage` / `pMessageIdName` members before using them unless the API *guarantees* non-null values for that path.
- A debug callback must not call a throwing logging path without protecting the external callback boundary.
- Keep debug-messenger user data, Vulkan dispatcher, messenger, and instance lifetimes consistent.
- When extracting message-level policy, verify whether overrides apply only to warnings or to other severities too. This is behavior, not just a class-extraction detail.
- Moving test-specific message filters into production defaults changes behavior. Do so only when the user explicitly chooses that policy.

## 4. Code style and maintainability

1. Follow the **surrounding project style**, existing `.clang-format` if present, and current compiler/C++ standard in CMake. Do not impose a different standard or formatting style.
2. For this codebase, prefer its established conventions where appropriate: `PascalCase` classes; `camelCase` methods; `m_` fields; `a_` arguments; `.hpp`/`.cpp` pairs; four-space indentation; braces on separate lines; existing namespaces and macros.
3. Use clear domain-oriented names. Avoid vague `Helper`, `Utils`, `Manager`, `Handler`, or `Base` types unless their responsibility actually warrants the name. Do not rename public symbols only for taste.
4. Keep class declarations and headers lean. Include what the file directly needs, forward-declare where genuinely useful, and remove unused includes. Avoid leaking implementation dependencies through a public header.
5. Put nontrivial implementation in `.cpp` files when consistent with the project; keep trivial accessors and templates in headers only when justified.
6. Prefer local variables, `const` correctness, range-based loops, and standard-library facilities already supported by this project. Avoid needless copies and premature moves.
7. Comments should explain important **why, contract, workaround, or lifetime constraint**, not narrate obvious code. Remove stale comments and commented-out implementations rather than leaving misleading archaeology.
8. Do not leave temporary debug output, TODO placeholders for required functionality, dead branches, abandoned interfaces, or unused dependencies in a claimed-complete change.
9. Any new source file must be integrated with CMake or the project's source-discovery system; verify it is really compiled and linked.

## 5. Tests: high-value behavioral evidence

1. **Write tests for behavior and invariants**, not trivial default field values, compiler/library guarantees, or unrelated third-party library errors.
2. Prefer tests involving meaningful logic, multi-step sequences, state transitions, interactions, resource lifetimes, or realistic failure paths. A small test is fine if it checks a genuine behavior.
3. Where several tests substantially duplicate setup and steps, combine or parameterize them if that keeps failures understandable. Do not merge independent scenarios if it hides the cause of a failure.
4. For a refactor, preserve the essential existing tests and add focused regression coverage for behavior at risk. Do not change tests merely to make an implementation pass or silence Vulkan validation.
5. Reuse the existing test framework, fixture conventions, and build targets. Avoid new test infrastructure without a demonstrated need.
6. If a test relies on GPU hardware, validation layers, GLFW, or specific Vulkan extensions, identify its environment requirements and distinguish build success from runtime test success.

## 6. Build and verification

The user's existing example commands are:

```powershell
cmake -S . -B build
cmake --build build --target kernal_test
.\bin\kernel_test.exe
```

- These are **examples**, not permission to guess. The supplied rule file spells the CMake target `kernal_test` and the executable `kernel_test.exe`; confirm the real target and output path from this repository's CMake configuration.
- Prefer the existing `build` directory and the smallest relevant target. Run from the project root; adapt shell syntax to the host OS.
- If configuration, build, or tests fail due to missing SDKs/layers/toolchains, report the exact blocker, and do not claim the C++ change was validated.
- Before reporting completion, inspect the diff and check newly added `.hpp`/`.cpp` files are included in the build.

## 7. Approval gates — stop and ask first

Ask for explicit user approval **before**:

- introducing **any new static-storage variable** (including function-local statics and global state);
- implementing **new multithreaded/concurrent behavior** or changing concurrency architecture;
- deliberately changing user-visible behavior or validation severity policy when the task was only a refactor;
- making a broad public-API breaking change or adding a significant new dependency not required by the request.

For everything else, use sound judgment and proceed; do not repeatedly ask about minor choices already covered by these instructions.

## 8. Required final response after code changes

Finish with a compact, factual report:

1. **What changed** and which responsibilities live in which classes.
2. **Behavior/compatibility:** whether public APIs, logging policy, callbacks, resource lifetime, and tests changed.
3. **Verification:** exact configure/build/test commands attempted and their real results.
4. **Risks or follow-ups:** only real unresolved issues, plus approvals still needed.

Do not call code "production-ready," "fully tested," or "bug-free" without evidence. Favor correct, simple, focused, maintainable C++ over cleverness or quantity of generated code.

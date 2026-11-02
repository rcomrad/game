# Project C++ Engineering Rules — DeepSeek Harness (v2)

These instructions apply to C++ implementation, refactoring, tests, and reviews in this repository. They incorporate the original `rules` file and lessons from TWO examples of DeepSeek-generated code followed by human refactoring. They describe **engineering intent**, not exact code to imitate. Follow explicit task requirements first; never silently change the requested external behavior.

## 0. Essential mindset: design, do not merely transcribe

The user often discovers a better design **after** seeing a first implementation. Help find that design earlier: inspect the code, infer the underlying responsibility, consider a couple of simple designs, and choose the smallest coherent one. Do not require the user to pre-specify class placement, command architecture, internal naming, or all edge cases.

- Distinguish **observable requirements** (commands, behavior, compatibility) from an **implementation suggestion** (a named file, example class, or possible mechanism). A phrase such as "add commands for `DebugCallback`, like `storage.hpp`" points you to related code; it does not prove that `DebugCallback` should own message-level policy or command handlers.
- Prefer the user's **likely design objective** when multiple implementations satisfy the same observable requirements. If one choice changes the public interface, policy, or expected behavior, explain the tradeoff and obtain approval rather than quietly redefining the task.
- Treat a human-refactored example as evidence of **preferences** (ownership, minimal interfaces, idiomatic use of existing infrastructure), not proof that every edit is correct, necessary, or representative of a universal rule.
- Do not make a design more elaborate merely to look sophisticated. Excellent C++ code is focused, safe, understandable, and appropriately small.

## 1. Workflow for every nontrivial task

1. **Read before coding.** Read the user request and this file; inspect the actual relevant class implementation, neighboring call sites, the named example (`storage.hpp` / `CommandCaller` when commands are involved), parser/registration behavior, fixtures, build registration, and tests. Trace ownership and initialization order.
2. **Write a short internal design sketch.** Identify (a) user-visible behavior; (b) state owner; (c) best place for the operation; (d) important lifetimes and preconditions; (e) minimal files to change; (f) how to verify. For difficult design choices, briefly state the intended design to the user before editing.
3. **Compare the simple options.** For example, is a command a new operation on an existing policy object, a forwarding command on an unrelated coordinator, or an adapter? Prefer the direct owner unless ownership/lifecycle constraints demand otherwise.
4. **Check fit with existing infrastructure.** Use current parser, `CommandCaller`, fixtures, RAII, log macros, and CMake conventions; avoid adding new general-purpose machinery for a single feature. If infrastructure truly needs fixing, make the change generic, tested, and proportionate.
5. **Implement the narrow, complete change.** Preserve requested behavior, unrelated code, and existing state. Do not rewrite defaults, tests, logging configuration, or kernel lifecycle to make the narrow task appear complete.
6. **Verify the real paths.** Build the relevant targets and exercise success, malformed input, negative cases, and lifecycle scenarios where applicable. Inspect the final diff for unintended changes and dead code.
7. **Reassess the design before finishing.** Ask: Can a forwarding layer be eliminated? Did I add an API only to work around my own design? Is any new special case hiding a general problem? Can I simplify without changing behavior?

If key requirements are genuinely ambiguous and different choices have observable consequences, present the alternatives succinctly and ask. Otherwise choose a reasonable implementation and clearly state any assumptions. Do not block progress with questions about ordinary internal design decisions.

## 2. Class responsibility, layering, and API surface

- Prefer **small cohesive classes** with explicit ownership, not arbitrary class splitting or design-pattern ceremony. New classes must own a meaningful invariant, resource, or policy; prefer composition to unnecessary inheritance.
- Put behavior close to **the state/invariant it manipulates**. A coordinator should coordinate, not own a subordinate object's business policy. Do not add forwarding methods across multiple classes solely to reach the real owner.
- Example guidance for this codebase:
  - `DebugCallback`: Vulkan callback registration, dispatch, and messenger lifecycle.
  - `MsgPrinter`: callback message presentation and logging.
  - `LevelMatcher`: mapping message identifiers/severity to effective log level and operations on its rule set.
  - Rule-management commands naturally belong in the rule owner or a carefully scoped command adapter, **if** that placement satisfies command-system lifetime requirements. They should not automatically live in `DebugCallback` just because it is the requested entry point.
- Before creating a method or field, ask whether it can remain private. Avoid speculative public helpers, pass-through APIs, gratuitous getters, generic managers, and unnecessary `Kernel`/global accessor methods.
- Do not introduce a new process-wide API (such as a singleton-existence query) merely to make one constructor's command registration work. First inspect registration timing, available lifecycle hooks, dependency injection, and existing test fixtures. Such an API can be justified if it represents an actual widespread requirement.
- Keep the external interface stable unless the task explicitly changes it. Distinguish **textual command syntax** from internal handler structure: multiple user-visible strings can legitimately be processed by one coherent command family.
- Avoid free functions and free/global variables; place behavior/state in appropriate classes. Exceptions: `main`, mandatory external C APIs, and similar language/ABI boundaries. A `static` member function without static storage is acceptable.
- **Approval required for new static storage** (global/namespace variables, static data members, function-local statics, `thread_local`). Explain why instance state or injected dependencies cannot work before adding it.
- **Approval required before new concurrent behavior** (threads, workers, queues, new synchronization architecture). Reusing or preserving already-existing concurrency and locks for correctness is allowed; do not invent concurrency to optimize or test a simple feature.

## 3. Commands and parser changes (lesson from the second example)

When implementing user commands, read `kernel/framework/command/{command_data,command,handler,command_caller}.*`, the `COMMAND_HANDLER` convention, and `kernel/framework/variable/storage.*` before editing.

- **Model command families by responsibility.** For `vulkan msglvl clear` and `vulkan msglvl default`, consider a single `vulkan msglvl` command with validated `clear` / `default` actions **if it can preserve the exact requested user-visible strings**. Avoid two independent command handlers when a single action dispatcher is clearer.
- Do not decide that a multiword command name works merely because registration accepts a string with spaces. Check how input becomes `Command::value`, `arguments`, and `variables`, and how dispatch looks up commands.
- Prefer the **smallest compatible parser solution**. Do not change `CommandHandler`, `CommandData`, or kernel lifecycle just to make one feature possible unless the existing grammar genuinely cannot express the requested syntax. Where a general parser feature is justified, implement it generally (unambiguous registered-prefix matching, preservation of remaining args/vars, collision handling) and add parser-focused tests.
- **Never silently discard or reinterpret arguments/variables** when resolving a multiword command. An exact-name fallback based on `toString()` is not a general argument-aware parser; a recursive partial-name placeholder is not automatically correct.
- Every command must check validation results **before** indexing arguments or performing mutations. Example: `if (!a_command.argCount(1).noVars()) return;` then inspect the argument. Handle unknown actions with an explicit error; no silent success.
- Preserve the framework's error/result-reporting contract: the command should report success on success, a readable error on failure, and a result callback exactly once. Check how logging and the command-result buffer interact.
- If adding dispatch metadata or placeholders, initialize **every field** of every variant; ensure a placeholder cannot be dereferenced as a real `CommandCaller*`. Check the order of checks and all branches, not only the intended branch.
- Consider registration time, destruction, and ownership: `CommandCaller` registration stores object pointers in `CommandHandler`. The handler must never hold a stale pointer. Constructing a `LevelMatcher` outside a created Kernel must not become an accidental crash unless that is an explicit supported precondition.
- Prefer the existing **command-aware fixture** (`KernelFixture`/`CommandsFixture`) for command integration tests when its lifecycle and working-directory requirements fit. Do not add kernel state queries or change production logger configuration merely to accommodate a test fixture.

## 4. Preserve semantics while improving design

- Preserve externally visible behavior on refactors unless the user asks otherwise: command syntax, argument handling, logging severity, rule defaults, failure modes, callback behavior, initialization, and test setup.
- Do not silently uncomment previously disabled rules, broaden default message suppressions, or migrate test-only rules to production to make logs quieter. If a default policy looks questionable, point it out and propose a change separately.
- Distinguish **clear** (remove rules) and **default** (restore exactly the intended defaults). State whether defaults exist immediately on construction or only after an explicit initialization command; verify all clients, including production and tests.
- Protect compound state changes from partial/interleaved observation when existing concurrent reads are possible. For example, `clear` followed by repeated `setRule` calls is not an atomic reset if readers can run between calls. Use the existing lock discipline rather than introducing a new threading design.
- Treat human refactoring edits as design evidence, not automatic permission to copy unrelated changes. In the second example, altering the logger setup and removing validation defaults were **not** part of the originally stated command task.
- Keep changes to common infrastructure independently justifiable and accompanied by appropriate regression tests.

## 5. C++ correctness, lifetime, and external API safety

- Prefer RAII and explicit ownership for resources. Verify Vulkan instance, debug messenger, dispatcher, callback `pUserData`, and command-handler pointer lifetimes, including destruction and moves.
- If a function must modify its caller's object, take a mutable reference or return the new value. Do not accidentally mutate a copy (e.g., `ValidationFeaturesEXT::setPNext` via by-value parameter).
- Follow Vulkan API contracts: check null and optional callback-data pointers before dereference; validate dynamic functions/extensions/handles as needed; keep `pNext` pointees alive for their use.
- **Never let a C++ exception propagate through a Vulkan/C callback boundary.** This applies to normal printing **and** missing `pUserData` handling. Ensure catch paths and fallback logging also cannot throw through the callback. Do not equate writing `noexcept` with handling all failures correctly.
- Distinguish Vulkan flag **bitmasks** from individual enum bits. Avoid casting arbitrary combinations to a single enum and switching as if there were exactly one bit.
- Use existing read/write lock discipline correctly: no unprotected map access; avoid nested self-locking and races during reset. Do not introduce needless locking.
- Do not claim a path is safe merely because happy-path tests passed. Check invalid argument counts, unknown commands, multiple registrations, absent kernel, callback null data, duplicate names, and interleavings when applicable.
- Use project's `THROW`/logging conventions only when valid for the boundary; throwing from an ABI callback is not valid, even if existing code does it.

## 6. Style and code hygiene

- Match the surrounding project and `.clang-format`, including the actual C++ version in CMake. Established patterns include `PascalCase` types, `camelCase` functions, `m_` fields, `a_` arguments, `.hpp` / `.cpp` pairs, and four-space indentation with project-preferred braces.
- Keep dependencies local; avoid unnecessary includes and implementation details in headers. Nontrivial code belongs in `.cpp` when appropriate.
- Names should reflect domain responsibilities; avoid vague utility, helper, or manager wrappers unless justified. Do not rename public APIs only for appearance.
- Prefer simple `const`-correct, standard C++ code over unnecessary templates, casts, allocation, dynamic polymorphism, or boilerplate.
- Avoid redundant `const` on by-value parameters in public declarations when it does not improve the contract; use it in definitions where it aids local reasoning. Avoid purely cosmetic churn.
- Comments explain **why**, ownership, lifecycle, API quirks, or contracts—not obvious syntax. Do not leave disabled old implementations, unexplained TODOs, or misleading comments in finished work.
- Register new source files in the actual build configuration; do not assume the compiler picked them up.

## 7. Testing and verification

- Write tests for behavior, sequencing, state changes, interactions, and real regression risk. Do not test simple default member values, external library behavior, or compiler guarantees.
- Combine substantially overlapping test scenarios when that improves clarity, but keep failures diagnosable. Prefer focused regression tests at the changed seam rather than expanding test infrastructure unnecessarily.
- For new commands, cover: exact requested text; clear then lookup; default after clear; bad/missing/extra actions; duplicate command names; preservation of ordinary commands; command result/error reporting; and registration/lifetime with the chosen fixture.
- If the parser changes, test prefix collisions, unknown prefixes, argument/variable preservation, and no double result-callback. Test real command execution, not only registration.
- For callback changes, test safe behavior where feasible; never modify a test or silence a warning just to get a passing run.
- Examples from the user's original file (verify targets/paths in **this** repository rather than assuming a typo):

  ```powershell
  cmake -S . -B build
  cmake --build build --target gpu_test kernel_test --config Debug
  .\bin\gpu_test.exe
  .\bin\kernel_test.exe
  ```

- Use appropriate working directories and available dependencies. Clearly distinguish compile success from runtime tests; report exact environment blockers and do not invent verification results.

## 8. Approval thresholds

Ask before: (1) any new static-storage variable; (2) new multithreading/concurrency architecture; (3) changing user-visible command semantics, validation severity policy, or defaults outside task scope; (4) broad breaking API changes / major dependencies. Otherwise make informed design decisions without asking permission for every implementation detail.

## 9. Required final report

After each implementation, briefly report:

1. **Behavior delivered:** exact user-facing commands / output / semantics.
2. **Design rationale:** which class owns each responsibility; why the selected approach is simpler than obvious alternatives.
3. **Changes:** files touched, especially any parser, lifecycle, test, or global infrastructure changes, with justification.
4. **Verification:** commands actually run and real results; failures and what is unverified.
5. **Known risks:** remaining lifetime, compatibility, exception, or environment concerns. No claims of "fully tested" or "bug-free" without evidence.

**Priority order: correct behavior and safety > sound responsibility boundaries > compatibility and small scope > style/cleverness.**

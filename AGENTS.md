# Project C++ engineering rules

Apply these rules to implementation, refactoring, tests and reviews in this repository. Follow the user's explicit task first. Prioritize correct behavior and lifetime safety, then reuse, compatibility and simplicity.

## Working with the user

- **Flag architectural conflicts immediately, before writing a workaround.** If the available API forces a caller to duplicate another class's logic, bypass encapsulation or rely on undocumented side effects, pause that part of the task. Show the concrete operation that is missing, identify its owner, explain the impact on existing callers and propose the smallest clean design. Get agreement before implementing it. Continue independent work. Passing tests do not justify a workaround.
- **Never tailor production code to a test. Stop and ask the user immediately if a proposed fix depends on the specific test data.** Hardcoding field names, values or branches from a fixture or example is a workaround, even when it only extends an existing list. Show which input exposes the limitation, why the proposed change would only cover that case and what general solution is available. Wait for explicit agreement on the approach before changing the implementation or the affected tests.
- Answer a question about code by explaining the current behavior. Trace a concrete input when useful. Treat a proposed alternative as a discussion until the user asks for an edit. Once asked, make the change and verify it.
- **Ask before changing previously agreed logic** unless the user has explicitly requested that change. A correction to an example alone does not establish a new grammar rule. A suggestion about a file or class is a starting point for investigating ownership.
- If a test conflicts with agreed behavior, reproduce it first. Show the smallest input, the observed result and the two possible outcomes. Ask which behavior to keep before changing either side. Fix an unambiguous implementation bug directly.
- Check staged, unstaged and untracked files before editing. The user may edit the same file during a turn. Reread affected lines before patching and preserve their changes and staging. When asked to undo your work, reverse only your own relevant edits and verify the diff.
- Explain consequential design choices briefly before editing. Resolve ordinary internal details independently. Treat past refactors as evidence of preferences and verify each choice against the current task. Keep answers direct and proportional to the change.

### Other changes requiring prior approval

- New variables with static or thread storage duration, including namespace variables, static data members, local statics and `thread_local`. Explain why instance state or injection is insufficient. A static member function alone introduces no static storage.
- New concurrency, including threads, workers, queues or a new synchronization design. Continue using existing locks and fixtures for their intended purpose.
- Changes to public behavior, command syntax, validation severity or defaults beyond the approved task. Also ask before broad breaking API changes or major dependencies.

## Design and implementation

**Never introduce `friend` declarations in this project.** This includes classes, structs, functions, operators and tests. Respect private access even when a caller would be simpler with direct access. Do not expose a helper, widen its visibility or add a public forwarding method just to bypass that boundary. Use the owner's public operations. If they cannot express the requirement, explain the missing capability and agree on the design with the user before changing the interface.

1. Read the current implementation, public and private interfaces, direct callers, analogous features, fixtures and tests. Identify the observable requirement, the state owner, and when the behavior must first take effect.
2. Find the existing operation, command, hook, factory or fixture that already controls the behavior. Prefer reuse, then a narrow extension of the owner, then an adapter at a real boundary. Introduce a new interface only when the existing path cannot meet the requirement.
3. Before changing three or more layers, trace the call chain. Check whether a supported entry point avoids forwarding parameters through every constructor. Preserve initialization order, cleanup on failure and all existing callers.
4. Give each invariant, conversion, validation rule and default one owner. Avoid duplicate state, parallel configuration paths and stored values that can be derived cheaply. Keep helpers and mutable containers private. Avoid process-wide queries, getters and test-only production APIs added for convenience.
5. **Avoid pass-through functions and redundant result conversions.** Trace where a value is produced and where it is needed. If several overloads only unwrap an optional, assign the value and return success, move that common operation to the producer. When the destination already exists, consider overloaded `bool readData(T&)` functions that write to it directly. Keep separate adapters only when they perform a necessary conversion, enforce a contract or manage ownership. Preserve the destination on failure when the contract requires it.
6. Keep refactors behavior-preserving. Leave unrelated logging, initialization, defaults and fixtures alone. Justify changes to shared infrastructure independently and cover them with focused regression tests.

### C++ conventions

- Follow `.clang-format`, the target's actual C++ standard and the surrounding file. Use four spaces, `PascalCase` types, `camelCase` functions, `m_` fields, `a_` parameters and `.hpp` / `.cpp` pairs.
- Write `auto const value`, `T const&` and `char const*`. Omit redundant top-level `const` on by-value parameters in public declarations. Put constants on the left of symmetric `==` and `!=` comparisons, e.g. `std::errc{} != ec`.
- Name related operations consistently. Use the same verb and make the distinction explicit in both names, e.g. `readData` and `readIdentifier` for different inputs, or `consumeExact` and `consumeWithSpace` for different whitespace rules. Use overloads when only the destination type differs.
- Preserve established names. Inline trivial one-use aliases. Keep locals that clarify a result, lifetime or reused expression. Add comments only for non-obvious reasons, ownership or constraints. Avoid cosmetic churn, obsolete code and unexplained TODOs.
- Prefer small cohesive classes and composition. Avoid free functions and global state except at necessary boundaries such as `main` and C entry points. Avoid unnecessary templates, allocation, casts and dynamic dispatch.
- Include direct dependencies where used. Keep template definitions visible where needed and put nontrivial implementation in `.cpp` when practical. Check that CMake actually includes new sources and excludes tests from production.
- Use RAII. Check lifetimes of borrowed views, callbacks and registered pointers across moves, destruction and partial initialization. To change a caller's object, take a mutable reference or return the changed value.
- For performance questions, distinguish the work of scanning input from moving a cursor. Inspect optimized output to explain the generated code. Measure representative inputs before claiming a speedup. Report the compiler, build mode, workload and limits of the result.

## Tests that demonstrate behavior

- Exercise the public API through a real sequence. Verify the result and what the next operation observes. After a failed read, probe the expected next character or retry a valid operation. Use distinguishable input when checking an exact position.
- Use realistic positive examples with the format's punctuation, spacing and terminator. Make malformed cases deliberate. A test of adjacent primitive reads says nothing about whether a document parser accepts missing separators.
- Use descriptive names such as `correct`, `missing` and `corrupted` for independent cases. Give different setups and follow-up checks their own scopes or tests. Loop over inputs when the operations and expectations match, and include the input in failure diagnostics.
- Combine overlapping cases when failures remain easy to diagnose. Keep a case when it covers a distinct risk. Skip tests of trivial defaults, compiler guarantees or library behavior in isolation.
- Use `ASSERT_*` before dereferencing an optional or continuing a dependent sequence. Use `EXPECT_*` for independent observations. Distinguish an engaged `optional<bool>` containing `false` from an absent value.
- Read the assertions and the current code even when a test name suggests a simpler rule. Never weaken a test, suppress a warning or alter production policy just to get a passing run.

## Tokeniser and structured data

Check [Tokeniser](sources/kernel/utility/string/tokeniser.hpp), [its implementation](sources/kernel/utility/string/tokeniser.cpp) and [its tests](sources/kernel/_tests/tokeniser.cpp) together. The following decisions are specific to this format.

- Use ASCII examples and backtick-delimited strings. Preserve whitespace inside strings. A returned `string_view` borrows the input. Use `find` for a single literal terminator, `ASCIIBox` for repeated character classification, and the end pointer from `from_chars` to avoid scanning numbers twice.
- Each delimiter has one owner. In `name: 42`, `readIdentifier()` returns `name` and consumes the adjacent colon. Reject an empty name or whitespace before the colon. Stop at the first boundary, including `}`. A search for a colon across the next field would lose the error.
- The structure parser matches field names and checks separators and nesting. Keep primitive reads independent of collection grammar. Avoid adding field-name restrictions or numeric policy without an agreed requirement.
- Only `Tokeniser` may call its private `advance()`. Both `TKTParser` and tests must use the public API. The parser decides where whitespace is legal. The tokeniser owns whitespace classification and skipping. Never recreate `advance()` in the parser by chaining `consumeExact()` calls for individual whitespace characters.
- `consumeExact(ch)` checks only the current character and advances only on a match. `consumeWithSpace(ch)` and the readers call `advance()` first. They may discard leading whitespace even on failure. For `" :"`, a failed identifier read leaves `:` available to `consumeExact(':')`.
- `isFinished()` returns true only for the remaining bytes `"\n"` or `"\n\r"`. In `FailedReadsPreserveInput`, it returns true after the final value. A subsequent read skips the terminator, leaving an empty view, so `isFinished()` then returns false.

## Kernel commands

Read `command_data`, `command`, `handler`, `command_info`, `command_caller` and `registrate_command.hpp` in [the command framework](sources/kernel/framework/command/), plus [variable storage](sources/kernel/framework/variable/storage.cpp).

- Trace how input becomes `Command::value`, arguments and variables and how dispatch resolves the registered name. Preserve the exact requested text. Group related actions under one command when the grammar supports it, as in `vulkan msglvl clear` and `vulkan msglvl debug`.
- Validate before indexing or mutation. The current `a_command.argCount(1).noVars()` chain returns `Command&` and throws on invalid input. Check return values for validators that report failure that way. Report unknown actions explicitly. Verify readable errors, success output, logging, the result buffer and exactly one result callback.
- Change shared parsing only when the existing grammar cannot express the request. Resolve registered prefixes unambiguously, preserve remaining arguments and variables, and handle collisions. Avoid reconstructing names from `toString()`. Initialize all dispatch metadata and never invoke an incomplete prefix as a handler.
- `REGISTRATE_COMMAND` captures the instance address. Check kernel availability, registration timing, moves, rebinding and unregistration through `CommandCallerManager`. Prevent stale pointers and accidental new kernel preconditions.
- Prefer [KernelFixture and CommandsFixture](sources/kernel/tester/) when their lifecycle and working directory fit. Test real execution, ordinary commands, missing/extra/unknown actions, unexpected variables, duplicate registrations, prefix collisions and lifetime. Keep test-specific commands explicit and consistent with existing conventions.

## Vulkan and message policy

- In [GPU hardware](sources/gpu/hardware/), `DebugCallback` owns registration, dispatch and messenger lifetime. `MsgPrinter` presents and logs messages. `LevelMatcher` owns severity mapping, matching rules and their commands.
- Check when `vulkan msglvl` becomes usable. Messages emitted during `vkCreateInstance` require policy in place before creation. If existing hooks cannot run early enough, justify the smallest pre-creation change and verify invariants, failure handling and every caller.
- Distinguish clearing rules from restoring defaults. Verify construction, lookup after clear and restoration for each rule category. Preserve disabled rules and suppression scope. Keep test policy out of production defaults. Define precedence and specificity for ID and text matches.
- Use existing read/write locks consistently. Avoid unprotected reads and nested self-locking. When readers can run concurrently, keep compound resets atomic so no reader sees a partially rebuilt rule set.
- Check instance, dispatcher, messenger, `pUserData` and `pNext` lifetimes. Validate optional callback data, handles, extensions and dynamic functions before use. Handle combined flag bits as masks.
- Never let exceptions cross a C or Vulkan callback boundary. Cover normal printing, missing user data, catch paths and fallback logging. A `noexcept` declaration alone cannot handle failures. Use project logging and `THROW` only where safe.

## Verification and handoff

1. Reproduce the relevant failure before fixing it when feasible. Run the focused regression, then the affected suites. Cover malformed input, failures, lifetime and existing concurrent access where relevant.
2. Verify targets, configuration, working directory and executable paths locally. Common commands are `cmake -S . -B build` and `cmake --build build --target kernel_test gpu_test --config Debug`. Select the affected targets. Run the freshly built binaries from the required directory. Check for stale files in `bin/` after any build failure.
3. Inspect the final diff for unrelated edits, duplicate logic, dead code and accidental API changes. Preserve the user's work.
4. Briefly report delivered behavior, relevant files, ownership and the existing interface reused. Justify any new public API, forwarding across layers, policy owner or secondary configuration path. Include commands actually run, build and test results, assumptions, remaining risks and exact blockers. Identify fallback runners and skipped checks.

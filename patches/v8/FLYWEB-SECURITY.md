# FlyWeb 3.3.0 (softmac `seguridad/siguiente-4`), V8 fix 4b4dc90e50 (crbug 581678461, CVE-2026-141846, Medium), adapted from the M158 merge

SEGURIDAD-PORTES-33, 05-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0015`). V8 15.8 4b4dc90e50
(cherry-pick of main b6ed6a18ab; bugs 584997644, 581678461 and 429538831). Published in the Stable 158.0.8127.107
bulletin as CVE-2026-141846, Medium. No 15.6 merge. On 15.6 with `brave-core/0001`–`0014` everything applies except
one context line of `src/heap/sweeper.cc` (`ParallelIteratePromotedPage`), which differs after `brave-core/0005`
(`LiveObjectRange<ConcurrencyMode::kConcurrent>`); that hunk only changes a `DCHECK` and goes in with fuzz 1.

- **The bug (sandbox escape):** several GC paths in `src/heap/` read flags from the in-sandbox `MemoryChunk` header
  (`IsEvacuationCandidate()`, `InYoungGeneration()`, `InWritableSharedSpace()`, `IsLargePage()`, `InReadOnlySpace()`)
  although the trusted page metadata was at hand. Concurrent in-sandbox corruption could clear the evacuation
  candidate bit after candidate selection, so an evacuation candidate page was also handed to the sweeper.
- **The fix:** those checks use the trusted `BasePage`/`MutablePage` flags instead (`is_evacuation_candidate()`,
  `owner_identity()`, `is_writable_shared()`, `is_large()`, `IsReadOnlyPage()`), in `mark-compact.cc`,
  `mark-compact-inl.h`, `heap.cc`, `sweeper.cc`, `scavenger.cc`, `marking-barrier.cc`, `memory-allocator.cc`,
  `memory-pool.cc` and `evacuation-verifier.cc`. All of them exist in 15.6 (`src/heap/base-page.h`), as do
  `BasePage::FromHeapObject(const Isolate*, ...)` and `ReportAbortedEvacuationCandidateDueToRunningCode(NormalPage*)`.
  Plus the test `sandbox/regress/regress-581678461.js`; its page flag values (`EVACUATION_CANDIDATE` = 0x100;
  `FROM_PAGE | TO_PAGE | LARGE_PAGE` = 0x98), the 256 KiB page mask (`kPageSizeBits` = 18), the sync point
  `ConcurrentMarkerMajorBgThread`, `%BlockAt`/`%WaitUntilBlocked` and the sandbox field `length` of
  `FIXED_DOUBLE_ARRAY_TYPE` match 15.6.

**Cache epoch:** no change (GC C++ only; covered anyway by the 41 -> 42 bump of `brave-core/0013`).

To check (D8-LINUX): `d8`, mjsunit `sandbox/regress/regress-581678461` (needs `v8_enable_sandbox` and
`--sandbox-testing`), and a build with `DCHECK`s on, since several changed checks in the GC are `DCHECK`s.

# FlyWeb 3.3.0 (softmac `seguridad/siguiente-4`), V8 fix 84ebd31a24 (crbug 582143775, CVE-2026-141812, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 04-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0014`). V8 15.8 84ebd31a24
(cherry-pick of main 9d6d33c4c4; bugs 585407718 and 582143775). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141812, Medium. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`–`0013`, test included.

- **The bug (sandbox bypass):** `WasmTableObject` decided how to store, read and clear entries from its in-sandbox
  `unsafe_type()`. Corrupting it from inside the sandbox could make `WasmDispatchTable::Clear()` clear an entry of a
  non-nullable table, or make `Set`/`Get` treat a function table as a plain one and vice versa.
- **The fix:** `WasmTableObject::Set()` decides from the trusted dispatch table (non-empty means function table) instead
  of `unsafe_type()`; `Get()` checks `IsTuple2` directly; `WasmDispatchTable::Clear()` does
  `SBXCHECK(table_type().is_nullable())` for existing entries; and `Grow()`, `SetFunctionTableEntry()`,
  `Runtime_WasmFunctionTableGet/Set` and `InstanceBuilder::ProcessImportedTable()` turn several `DCHECK`s into
  `SBXCHECK`s or `CheckedCast`. All the APIs exist in 15.6 (`WasmDispatchTable::table_type()`, `kExistingEntry`,
  `empty_wasm_dispatch_table`, the sandbox field `raw_type` of `WASM_TABLE_OBJECT_TYPE`). Plus the test
  `sandbox/regress/regress-582143775.js`.

**Cache epoch:** no change (runtime C++ only; covered anyway by the 41 -> 42 bump of `brave-core/0013`).

To check (D8-LINUX): `d8`, mjsunit `sandbox/regress/regress-582143775` (needs `v8_enable_sandbox` and
`--sandbox-testing`), and `wasm/*` (tables: `wasm/table-*`, `wasm/indirect-*`).

# FlyWeb 3.3.0: cache epoch

SEGURIDAD-PORTES-33, 04-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0013`; asked by COORDINACIÓN-66,
buzón note 20261204-1900). Titín decided (04-12, softmac `docs/DIRECTIVAS.md`, #1314) that there is no 3.2.4 and that
`siguiente-4` ships in the 3.3.0. Its V8 changes include `brave-core/0009` (3b82dd063c, crbug 581085888) and
`brave-core/0010` (4b54bf8e19, crbug 588793692), which change optimized code (also Wasm code kept in the Wasm code
cache), so **`kFlyWebCacheEpoch` 41 -> 42**, once, for the whole release. Any other V8 change added to `siguiente-4`
is covered by this same bump.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix 8f8da5c31b (crbug 580248117, CVE-2026-141703, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 04-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0012`). V8 15.8 8f8da5c31b
(cherry-pick of main 1fe7d7f83d; bugs 584998373, 429538831 and 580248117). Published in the Stable 158.0.8127.107
bulletin as CVE-2026-141703, Medium. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`–`0011`, test included.

- **The bug (sandbox bypass):** `JSArrayBuffer::CreateExtension()` and
  `IsolateForPointerCompression::GetExternalPointerTableSpaceFor()` decided whether an object is young from the
  in-sandbox `MemoryChunk` flags. Corrupting those flags could give an `ArrayBufferExtension` a sweeper generation that
  does not match its `ExternalPointerTable` space, so the young sweeper could free an extension still in use
  (use-after-free outside the sandbox).
- **The fix:** new `TrustedHeapLayout::InYoungGeneration()`, which uses the out-of-sandbox `BasePage` owner space (and,
  with sticky mark bits, the trusted page flags and the marking bitmap), used in those two places. Adds test-only
  synchronization points in `ArrayBufferSweeper` and `JSArrayBuffer::CreateExtension()`, and the test
  `sandbox/regress/regress-580248117.js`, skipped in builds without test-only sync points (`mjsunit.status`). All the
  APIs it uses (`BasePage::owner_identity()`, `MutablePage::trusted_main_thread_flags_`,
  `MemoryChunk::kIsOnlyOldOrMajorGCInProgressMask`, `MarkBitFromAddress(isolate, bitmap, address)`,
  `SYNCHRONIZATION_POINT_TEST_ONLY`, `%BlockAt`, the sandbox field `extension` of `JS_ARRAY_BUFFER_TYPE`) exist in 15.6.
- `mjsunit.status` already carries a FlyWeb patch; its `.patch` is regenerated against 15.6.75.66 (917584bd).

**Cache epoch:** no change (heap and sandbox C++ only, no generated code or builtins).

To check (D8-LINUX): `d8`, mjsunit `sandbox/regress/regress-580248117` (needs `v8_enable_sandbox`, `--sandbox-testing`
and a build with test-only sync points), and `mjsunit/*` with `--stress-scavenge` for the heap paths.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix a12049bc97 (crbug 581436208, CVE-2026-141821, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 04-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0011`). V8 15.8 a12049bc97
(cherry-pick of main ba30a68744; bugs 585407261 and 581436208). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141821, Medium. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`–`0010`, test included.

- **The bug (sandbox bypass):** `LookupIterator::GetAccessors()` reads the accessor object from the in-sandbox
  `DescriptorArray` or property dictionary on every call. Callers checked the type once (`AccessorInfo` or
  `AccessorPair`) and then fetched it again, e.g. inside `Object::GetPropertyWithAccessor()` and
  `Object::SetPropertyWithAccessor()`, so a concurrent in-sandbox write could swap an `AccessorInfo` for an
  `AccessorPair` between check and use (type confusion outside the sandbox). Callers touched:
  `JSReceiver::GetDataProperty()`, `JSReceiver::TryGetDataProperty()`, `JSReceiver::GetOwnPropertyDescriptor()`,
  `JSObject::DefineOwnPropertyIgnoreAttributes()`, `Object::SetPropertyInternal()`, `Object::SetSuperProperty()` and
  `LookupIterator::TransitionToAccessorProperty()`.
- **The fix:** the accessors are fetched once and passed down: new overloads
  `Object::GetPropertyWithAccessor(it, DirectHandle<AccessorInfo>)` and
  `Object::SetPropertyWithAccessor(it, DirectHandle<AccessorInfo>, ...)`; the old setter overload now takes the
  already-fetched structure. Every caller of the removed setter signature in 15.6 (`js-objects.cc` and two in
  `objects.cc`) is updated by the patch itself. Plus the test `sandbox/regress/regress-581436208.js` (its `Map`
  `bit_field3` bit and `NameDictionary` offsets match 15.6).
- `js-objects.cc` and `lookup.cc` already carry FlyWeb patches; the fix applies on top without conflict and both `.patch`
  files are regenerated against 15.6.75.66 (917584bd).

**Cache epoch:** no change (runtime C++ only, no generated code or builtins).

To check (D8-LINUX): `d8`, mjsunit `sandbox/regress/regress-581436208` (needs a build with `v8_enable_sandbox` and
`--sandbox-testing`), and `es6/*`, `regress/*` for accessor behaviour.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix 4b54bf8e19 (crbug 588793692), official 15.6 merge

SEGURIDAD-PORTES-33, 04-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0010`). **Official merge to V8 15.6
`4b54bf8e19`** (15.6.75.101, main 685f4b057f; bugs 593323108 and 588793692; 04-12). Severity not published. Same fix as
the 15.8 merge 66777daecc and the 15.9 merge 5a6df0df0d. Applies as is with `git am` on top of `brave-core/0001`–`0009`.

- **The bug:** when a speculative SignedSmall division or modulus gets `Type::None()` during retyping (an input failing
  its SignedSmall check), pure uses become `DeadValue(node)`. Its truncated `Int32Div`/`Int32Mod` lowering called
  `DeferReplacement` directly, cutting the dependency of `DeadValue` on the deopting check, so the scheduler could sink
  it past `DeadValue` branches (optimized code running on a value that should have deoptimized).
- **The fix:** `ReplaceWithValueNode()` (split out of `ReplaceWithPureNode()`) is used for those two lowerings, and
  `SimplifiedLoweringVerifier` checks the inputs of `DeadValue`. Plus the test `compiler/regress-588793692.js`.
- `simplified-lowering.cc` and `simplified-lowering-verifier.cc` already carry FlyWeb patches (2a154b5db9 and others);
  the merge applies on top without conflict and both `.patch` files are regenerated against 15.6.75.66 (917584bd).

**Cache epoch:** this changes optimized code, so it is covered by the one bump the release that carries `siguiente-4`
needs (**`kFlyWebCacheEpoch` 41 -> 42**, see `brave-core/0009`).

To check (D8-LINUX): `d8`, mjsunit `compiler/regress-588793692` and `compiler/*` (also with `--turbo-verify`-style
debug checks in a debug build: the verifier change is `CHECK`-based but only runs when the verifier is on).

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix 3b82dd063c (crbug 581085888, CVE-2026-141767, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 04-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0009`). V8 15.8 3b82dd063c
(cherry-pick of main 93d66d3b6f; bugs 584998105 and 581085888). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141767, Medium. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`–`0008`, tests included.

- **The bug:** when `Graph::TurnLoopIntoMerge` runs in the last CopyingPhase before instruction selection, single-input
  `PhiOp`s reach `InstructionSelector::VisitPhi`. A 1-input `PhiInstruction` on a single-predecessor block puts the phi
  move at the predecessor's END gap, while `LiveRangeConnector` and `SpillPlacer` put boundary moves at the block's
  START gap, so the phi move can clobber a live-through register before it is moved or spilled (wrong machine code).
- **The fix:** 1-input `PhiOp`s are lowered with `EmitIdentity()` (present in 15.6) instead of a `PhiInstruction`.
  Plus the unittest `TurboshaftInstructionSelectorPhiTest.SingleInput` and the mjsunit test
  `regress/wasm/regress-581085888.js` (its `WasmModuleBuilder` helpers exist in 15.6).

**Cache epoch:** this changes optimized code, and Turboshaft code for Wasm is kept in the Wasm code cache, so
**`kFlyWebCacheEpoch` 41 -> 42**, once, for the release that carries `siguiente-4` (not done here: one bump for the
whole release, as with `siguiente-2` and `siguiente-3`). Any other V8 change added to that release is covered by it.

To check (D8-LINUX): `d8`, mjsunit `regress/wasm/regress-581085888` and `compiler/*`, `wasm/*`; unittests
`*TurboshaftInstructionSelectorPhiTest*`.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix c292af6c15 (crbug 581085117, CVE-2026-141876, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 04-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0008`). V8 15.8 c292af6c15
(cherry-pick of main 63841e8e21; bugs 584998312 and 581085117). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141876, Medium. No 15.6 merge. The code applies as is on 15.6 with `brave-core/0001`–`0007`.

- **The bug:** StandardFrames and TypedFrames share the stack slot at `kContextOrFrameTypeOffset` and tell a Context from
  a frame-type marker by HeapObject vs Smi. A materialized Context corrupted in-sandbox into a Smi-valued HeapNumber
  before lazy deoptimization is unboxed by `TranslatedValue::GetValue()` to a Smi, which can write a frame-type marker
  into an unoptimized frame's context slot (stack walking then misreads the frame).
- **The fix:** `PushTranslatedContext()` SBXCHECKs that the unoptimized frame's context slot is a HeapObject, and
  `Deoptimizer::MaterializeHeapObjects()` SBXCHECKs every materialized value. The other two `"context"` pushes (builtin
  continuation and construct stub frames) are unchanged, as upstream.
- **Test left out:** `mjsunit/sandbox/regress/regress-581085117.js` needs `Sandbox.getInstanceTypeIdFor('HEAP_NUMBER_TYPE')`
  and the HeapNumber `value` field offset, which the 15.6 sandbox testing maps (`src/sandbox/testing.cc`) do not have.

**Cache epoch:** no change (deoptimizer C++ only; no bytecode or snapshot change).

To check (D8-LINUX): build `d8` (sandbox on) and run mjsunit `sandbox/*`, `deopt*` and `compiler/deopt*`.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix a48ee922c8 (crbug 581561962, CVE-2026-141730, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 03-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0007`). V8 15.8 a48ee922c8
(cherry-pick of main d9eaf4ce29; bugs 584998046 and 581561962). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141730, Medium. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`–`0006`.

- **The bug:** `Number.prototype.toString(radix)` kept the radix as a boxed `Number` after `ToInteger_Inline`. An
  out-of-Smi-range radix becomes a HeapNumber; with in-sandbox memory corruption its value can change between the range
  check and its later use (`IntToString`, `DoubleToStringWithRadix`), reaching them with an invalid radix.
- **The fix:** the radix is unboxed once into an `int32` (`Cast<Smi>` or `RangeError`), range-checked and only that value
  is used afterwards; `IntToString` gets a `dcheck` for `[2, 36]`. `SmiToInt32`, `SmiFromInt32` and the
  `DoubleToStringWithRadix(Number, Number)` runtime exist in 15.6. New test `mjsunit/sandbox/regress-581561962.js`
  (uses `Sandbox.getAddressOf`/`getSizeOf`, present in 15.6).

**Cache epoch:** no change (Torque builtin only; no bytecode change).

To check (D8-LINUX): build `d8` (sandbox on) and run mjsunit `sandbox/regress-581561962` and `number-tostring*`.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix df6bb313a8 (crbug 589005172), official 15.6 merge

SEGURIDAD-PORTES-33, 03-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0006`). V8 15.6 df6bb313a8
(15.6.75.99; cherry-pick of main 0276fdb4f3; bugs 592451690 and 589005172). Official 15.6 merge, applied as is with
`git am` on top of `brave-core/0001`–`0005`. Severity not published. Same fix as the 15.8 (5ce7f7f1e0) and 15.9
(526e9e909b) merges.

- **The bug:** on `JumpLoop`, Ignition and Sparkplug load the cached OSR code, check that it is not marked for
  deoptimization, call the bytecode budget interrupt and then enter the code. The interrupt may mark the code for
  deoptimization (for example through a GC), so the code could be entered while already marked.
- **The fix:** the shared `OnStackReplacement` builtin helper rechecks the mark after its last runtime call and returns
  to the caller if it is set; the next `JumpLoop` clears the cached slot. Ported to x64, arm64, arm and ia32 (FlyWeb
  ships x86_64 only, so the x64 builtin is the one that matters). New test `mjsunit/sandbox/regress/regress-589005172.js`.

**Cache epoch:** no change (builtins only; no bytecode change).

To check (D8-LINUX): build `d8` (sandbox on) and run mjsunit `sandbox/regress/regress-589005172` and `compiler/osr*`.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix e3c68409ba (crbug 585624829), official 15.6 merge

SEGURIDAD-PORTES-33, 03-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0005`). V8 15.6 e3c68409ba
(15.6.75.98; cherry-pick of main 19e0ce82c7; bugs 590972228 and 585624829). Official 15.6 merge, applied as is with
`git am` on top of `brave-core/0001`–`0004`. Severity not published. Same code as the 15.8 (3655547eed) and 15.9
(c84452baaa) merges.

- **The bug:** `LiveObjectRange::iterator::AdvanceToNextMarkedObject` read an object's map and then that map's
  `instance_size` without checking that the object still had that map. The concurrent sweeper could read a map, the main
  thread could migrate the object in place to a map outside the initial map's transition tree, and in-object slack
  tracking could then shrink the old map's `instance_size`: the sweeper took the shrunk size as the object's size.
- **The fix:** `CompleteInobjectSlackTracking` publishes the shrunk `instance_size` with a release store; concurrent
  `LiveObjectRange` iterations read JSObject map instance sizes with an acquire load and reload the object's map
  afterwards to confirm it has not changed. `LiveObjectRange` becomes a template on `ConcurrencyMode`; the merge updates
  every caller in 15.6 (`mark-compact.cc`, `minor-mark-sweep.cc`, `sweeper.cc`, `mark-sweep-utilities.cc` and the cctest
  `test/cctest/heap/test-mark-compact.cc`). No new test.

**Cache epoch:** no change (garbage collector and map size publication only; no bytecode change).

To check (D8-LINUX): build `d8` and `cctest`; run cctest `test-mark-compact/*` and mjsunit with `--stress-compaction`
and `--concurrent-sweeping` defaults.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix dde423cbb0 (crbug 581676353, CVE-2026-141828, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 03-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0004`). V8 15.8 dde423cbb0
(cherry-pick of main 0a81625b98; bugs 585803223 and 581676353). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141828, Medium. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`–`0003`.

- **The bug:** in Maglev's `ProcessMergePointPredecessors`, the edge-split loop walks the jump targets and indexes the
  merge state's predecessors with a counter that goes down from `predecessor_count() - 1`. With corrupted (in-sandbox)
  bytecode, orphaned `BasicBlockRef`s can outnumber the predecessors, so the index goes negative and
  `predecessor_at()` reads and writes out of bounds in the Zone.
- **The fix:** an `SBXCHECK_GE(predecessor_index, 0)` at the top of each iteration. `SBXCHECK_GE` exists in 15.6
  (`src/sandbox/check.h`). New test `mjsunit/sandbox/regress-581676353.js` (uses `%GetBytecode`/`%InstallBytecode` and
  `--verify-bytecode-full`, all present in 15.6).

**Cache epoch:** no change (Maglev graph building only; no bytecode change).

To check (D8-LINUX): build `d8` (sandbox on) and run mjsunit `sandbox/regress-581676353` and `maglev/*`.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix 28eb1a3806 (crbug 582140839, CVE-2026-141865, Medium), ported from the M158 merge

SEGURIDAD-PORTES-33, 03-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0003`). V8 15.8 28eb1a3806
(cherry-pick of main 37455befd5; bugs 586067220 and 582140839). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141865, Medium. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`–`0002`.

- **The bug:** `HeapObject::HeapObjectShortPrint` recursively prints nested tagged fields of several object types
  (`JSPrimitiveWrapper`, `Tuple2`, `Cell`, `PropertyCell`, `ContextCell`, ...). With in-sandbox memory corruption, an
  attacker can build arbitrarily deep chains or cycles of such objects and exhaust the native stack during printing.
- **The fix:** with `V8_ENABLE_SANDBOX`, a thread-local recursion depth limits nesting to 4 and prints `<...>` beyond.
  `ScopedModification` (`src/common/scoped-modification.h`) exists in 15.6.

**Cache epoch:** no change (diagnostic printing only; no bytecode change).

To check (D8-LINUX): build `d8` (sandbox on) and run mjsunit `regress/*` with `--print-*`-free defaults; no new test.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix 50a6430b9d (crbug 577558169, CVE-2026-141754, High), ported from the M158 merge

SEGURIDAD-PORTES-33, 02-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0002`). V8 15.8 50a6430b9d
(cherry-pick of main cf5e6ef69e; bugs 585407389 and 577558169). Published in the Stable 158.0.8127.107 bulletin as
CVE-2026-141754, High. No 15.6 merge. Applies as is on 15.6 with `brave-core/0001`.

- **The bug:** in Maglev's truncation pass, a `Float64BinaryNode` marked for Int32 truncation that could not be
  truncated (one or two non-Int32 inputs) kept the static range cached during graph building, although an input
  subtree may already have been truncated modulo 2^32. Later range-based optimizations could rely on a wrong range.
- **The fix:** in that case the node's range is reset to `Range::All()` (case 1 now falls through to case 2).
  `ProcessFloat64BinaryOp` takes the concrete node type so it can call `set_range()`; every caller in 15.6 passes a
  `Float64BinaryNode` subclass (`Float64Add/Subtract/Multiply/...` and `Float64SpeculateSafeAdd`). New test
  `mjsunit/regress/regress-577558169.js`.

**Cache epoch:** no change (Maglev optimization only; no bytecode change).

To check (D8-LINUX): build `d8` and run mjsunit `regress/regress-577558169` and `maglev/*`.

# FlyWeb: release after 3.2.3 (softmac `seguridad/siguiente-4`), V8 fix 00015afca0 (crbug 585624822), ported from the M159 merge

SEGURIDAD-PORTES-33, 02-12-2026 (softmac `FlyWeb/seguridad/siguiente-4/brave-core/0001`). V8 15.9 00015afca0
(15.9.128.53; bugs 590972280 and 585624822; cherry-pick of main ac54686f25). Severity not published.
**Replaced on 03-12-2026 by the official 15.6 merge ddfc97705d** (15.6.75.97, bugs 590971902 and 585624822; rolled into
Chromium 8078 by f4dff354d2): same `scavenger.cc` code as the earlier port, plus its `heap-unittest.cc` test.

- **The bug:** the scavenger shortcut for flat ConsStrings (`EvacuateShortcutCandidate`) evacuated a young `first`
  with `EvacuateObjectDefault`, bypassing the ThinString handling. With slots visited as [child, parent, child], two
  references to the same ThinString could end up pointing to different objects.
- **The fix:** `EvacuateShortcutCandidate` now scavenges `first` through
  `ScavengeObject<…, AllowShortcutCandidate::kNo>` (ThinStrings handled, no recursion). `EvacuateThinString` installs a
  forwarding pointer like every other object.
- **Port:** `src/heap/scavenger.cc` and `test/unittests/heap/heap-unittest.cc` exactly as in the 15.6 merge ddfc97705d
  (new test `HeapTest.ScavengerShortcutFlatConsToThinString`).

**Cache epoch:** no change (garbage collector only; no bytecode change).

To check (D8-LINUX): build `d8` and run mjsunit `string*`, `regress/*string*` and a stress pass with
`--stress-scavenge=100`; unittests `HeapTest.ScavengerShortcutFlatConsToThinString`, `HeapTest.*` and `ScavengerTest.*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), test fix for crbug 587212489 after V8 15.6 merge 32277c89ab

SEGURIDAD-PORTES-33, 01-12-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0023`). The V8 15.6 merge 32277c89ab
(15.6.75.96; bugs 588740435 and 587212489; cherry-pick of main f81569975b) is the M156 twin of the 15.9 merge 381fb31a06
that `brave-core/0015` ported. Compared: the code change is the same (only the nesting and indentation of
`runtime-regexp.cc` differ, following each branch's code). The new test differs in one line: the 15.6 merge computes
the characters offset as `Sandbox.getFieldOffset(kSeqOneByteStringType, 'length') + 4`, because the 15.6 sandbox
testing API has no `'chars'` field for strings (the 15.9 test, which `brave-core/0015` carried, uses `'chars'` and
would throw on our 15.6). This patch takes the 15.6 line. Severity not published.

**Cache epoch:** no change (test only).

To check (D8-LINUX): run mjsunit `sandbox/regress-587212489` in a sandbox testing build.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 15.6 merge c6795b2de3 (crbug 590127500)

SEGURIDAD-PORTES-33, 30-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0022`). V8 15.6 c6795b2de3
(15.6.75.95, 30-11 15:13 UTC; bugs 591422046 and 590127500; manual M156 backport of main 1344a52aea by the V8
team, which also brings the needed parts of crrev.com/c/8726930 and crrev.com/c/8820108). Applies as is on
15.6.75.66 with `brave-core/0001`–`0021`. Severity not published.

- `WasmStreaming::Finish` could complete synchronously and run JavaScript while the embedder forbids it: Blink can
  call it inside `blink::ScriptForbiddenScope`, which does not enter V8's `DisallowJavascriptExecutionScope`.
- Completion is now always deferred to a non-nestable foreground task; synchronous completion is kept only for
  cached-module deserialization in `WasmModuleCompilation::Finish`. `StreamingDecoder` keeps itself alive and updates
  its state before `Deserialize`, and `FinishCompilation` holds the deserialized module in a global handle. New test
  `mjsunit/wasm/regress-590127500.js`; cctest and unittests updated.

**Cache epoch:** no change (WebAssembly streaming compilation only; no JavaScript bytecode change).

To check (D8-LINUX): build and run mjsunit `wasm/regress-590127500` and `wasm/*streaming*`, cctest
`test-streaming-compilation/*`, and unittests `ApiWasmTest.*` and `WasmStreamingDecoderTest.*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 15.9 merge 07e86cdf22 (crbug 590064409)

SEGURIDAD-PORTES-33, 30-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0021`). V8 15.9 07e86cdf22
(15.9.128.50, 30-11 11:29 UTC; bugs 590971868 and 590064409; cherry-pick of main 283b138c7e). No 15.6 merge yet.
Adapted to 15.6.75.66 with `brave-core/0001`–`0020`: the same two call sites and the helper are changed by hand in
`debug.cc` (the 15.6 lacks the `ContinueSteppingIfSkipped()` branch that follows one of them in 15.9), and the new
`inspector.status` entry goes into the 15.6 sandbox section. Severity not published.

- V8 sandbox hardening. After `CheckBreakPoints()`, `Debug::Break` re-read the `BytecodeArray` from the in-sandbox
  `SharedFunctionInfo` and indexed it with `location.code_offset()` without bounds checks, so an attacker who can
  corrupt sandbox memory could make the debugger read out of bounds.
- `Debug::Break` now uses `BreakLocation::IsDebuggerStatement()`, already computed from the validated `DebugInfo`
  bytecode, and the helper `IsBreakOnDebuggerStatement()` and the unused `BreakLocation::code_offset()` are removed
  (nothing else in 15.6 calls them). New test `inspector/regress/regress-590064409` (needs the memory corruption API;
  skipped otherwise).

**Cache epoch:** no change (debugger only, no bytecode change).

To check (D8-LINUX): build `inspector-test` and run `inspector/debugger/*` and, with
`v8_enable_memory_corruption_api`, `inspector/regress/regress-590064409`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 15.6 merge 873b104cd0 (crbug 589436704)

SEGURIDAD-PORTES-33, 30-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0020`). V8 15.6 873b104cd0
(15.6.75.94, 30-11 11:17 UTC; bugs 591216228 and 589436704; cherry-pick of main a4519032bd). Applies as is on
15.6.75.66 with `brave-core/0001`–`0019`. Severity not published.

- During inlining, dead-code elimination can replace the FrameState input of a `JSCreateArguments` node with
  `DeadValue` while the node is still on the GraphReducer stack. Reducing a spread/apply call across a loop backedge
  then wrapped that `DeadValue` in a new FrameState: a DCHECK in debug builds, an out-of-bounds read in release.
- `JSCallReducer` now bails out (`NoChange()`) when that FrameState input is `DeadValue`. New test
  `mjsunit/compiler/regress-589436704.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); optimizing compiler only,
no bytecode change.

To check (D8-LINUX): build and run mjsunit `compiler/regress-589436704` and `compiler/*spread*`, with `--turbofan`
and in the default variants.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 15.9 merge 4e013abf27 (crbug 588253942)

SEGURIDAD-PORTES-33, 29-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0019`). V8 15.9 4e013abf27
(15.9.128.48, 29-11 21:28 UTC; bugs 591215561 and 588253942; cherry-pick of main fbefe4c731). No 15.6 merge yet.
Adapted to 15.6.75.66 with `brave-core/0001`–`0018`: in `machine-lowering-reducer-inl.h` the 15.6 call passes
`NoContextConstant()` instead of the native context, and that argument is kept. Severity not published.

- When termination interrupted an optimized BigInt `*`, `/` or `%` (Turboshaft), `Isolate::Throw` still walked the
  stack to build a message; summarizing a frame with escape-analyzed (not materialized) objects then failed.
- `Isolate::Throw` no longer builds a message for exceptions JavaScript cannot catch (termination). The Turboshaft
  `TerminateExecution` runtime call no longer takes a frame state (`kCanTriggerLazyDeopt = false`). New test
  `mjsunit/regress/regress-588253942.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); optimizing compiler and
runtime only, no bytecode change.

To check (D8-LINUX): build and run mjsunit `regress/regress-588253942`, `bigint/*` and `regress/regress-*terminat*`,
with `--turbofan` and in the default variants; also `cctest/test-thread-termination`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 15.6 merge 5d8ebf07bf (crbug 585624823)

SEGURIDAD-PORTES-33, 29-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0018`). V8 15.6 5d8ebf07bf
(15.6.75.92, 29-11 02:09 UTC; bugs 590699549 and 585624823; cherry-pick of main b2343687a3). Applies as is on
15.6.75.66 with `brave-core/0001`–`0017`. Severity not published.

- TurboFan (`JSCallReducer` for `hasOwnProperty` in for..in, and `JSNativeContextSpecialization` for
  `JSForInNext`/keyed loads) looked through `JSToObject(receiver)` and used the receiver's enum cache. That is only
  valid when the receiver is a JSReceiver: for a primitive, `JSToObject` makes a separate wrapper that can have its
  own enumerable properties.
- `JSToObject` now carries a `ToObjectMode` (`kExplicit` or `kForInOrWith`); the bytecode graph builder marks the
  implicit `ToObject` of for..in/with. The unwrap is kept only if the receiver cannot be primitive, or if it is the
  implicit kind, and then behind a new `CheckReceiver`. New test `mjsunit/compiler/regress-585624823.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); optimizing compiler only,
no bytecode change.

To check (D8-LINUX): build and run mjsunit `compiler/regress-585624823`, `compiler/for-in-*`, `for-in*` and
`compiler/regress-*`, with `--turbofan` and in the default variants.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 15.6 merge b1f20fbcab (crbug 586978794)

SEGURIDAD-PORTES-33, 29-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0017`). V8 15.6 b1f20fbcab
(15.6.75.92, 29-11 02:08 UTC; bugs 591216615 and 586978794; cherry-pick of main 4730342d69). Applies as is on
15.6.75.66. Severity not published.

- `StringWrapperElementsAccessor::AddImpl` ignored the `Maybe<bool>` of `BackingStoreAccessor::AddImpl` and always
  returned `Just(true)`. When the dictionary backing store could not grow (capacity overflow), the exception was left
  pending on a normal return. Now the result is returned as is. New test
  `mjsunit/lower_limits_mode/regress/regress-586978794.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): build and run mjsunit `lower_limits_mode/regress/regress-586978794` (in the
`lower_limits_mode` variant), `es6/string-*` and `elements-*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 15.6 merge f869a0911b (crbug 587035145)

SEGURIDAD-PORTES-33, 27-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0016`). V8 15.6 f869a0911b
(15.6.75.91, 27-11 13:06 UTC), the M156 merge of the fix that `brave-core/0014` ported from M159 (4f37951e9a). Its
`runtime-scopes.cc` change and the new inspector test are exactly those of `0014` (checked with `git apply -R`).

- The M156 merge also changes the inspector test harness, `test/inspector/isolate-data.cc`: a module is now
  registered before it is instantiated and stays registered if its evaluation throws; it is removed only if
  instantiation fails. Before, it was registered only after a successful evaluation. Upstream put it in the 15.6
  merge with the new test `debugger/evaluate-on-call-frame-module-tdz`. Test-only: it is not built into FlyWeb.

To check (D8-LINUX): inspector `debugger/evaluate-on-call-frame-module-tdz` and `debugger/*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 381fb31a06 (crbug 587212489)

SEGURIDAD-PORTES-33, 27-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0015`). V8 15.9 381fb31a06
(M159, 15.9.128.46, 27-11; bugs 588739500 and 587212489; cherry-pick of main f81569975b). No 15.6 merge yet.
Adapted to 15.6.75.66: one hunk of `src/regexp/regexp.cc` did not apply because its context differs (15.6 builds
`bit_field` another way); the added and removed lines are the same as upstream's. Sandbox bug; severity not
published.

- `CompileIrregexpFromSource` and `ExperimentalRegExp::Compile` re-parsed the in-sandbox `original_source` string and
  overwrote `IrRegExpData::capture_name_map_`. An in-sandbox write to that string between recompilations for another
  subject encoding could clear or change the map in the middle of `SearchRegExpMultiple`, or after the result was put
  in `ResultsCache`.
- Now the map is filled once, from the first parse in `RegExp::Compile`, when the `IrRegExpData` is created;
  `SearchRegExpMultiple` reads it once outside the loop, and `ResultsCache` gets `regexp_data->wrapper()`. New test
  `mjsunit/sandbox/regress-587212489.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): build and run mjsunit `sandbox/regress-587212489` (`--sandbox-testing`), `regexp-*`,
`harmony/regexp-named-captures` and `es6/regexp-*`, with and without `--enable-experimental-regexp-engine`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 4f37951e9a (crbug 587035145)

SEGURIDAD-PORTES-33, 27-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0014`). V8 15.9 4f37951e9a
(M159, 15.9.128.45, 27-11; bugs 590972031 and 587035145; cherry-pick of main a5a56b7673). 15.6 merge f869a0911b
(15.6.75.91, 27-11): same source change; its test-harness change is added by `brave-core/0016`.
Adapted to 15.6.75.66: the M159 hunks did not apply because the surrounding code moved (and 15.6 passes `name` to
`kConstAssign`); the added and removed lines are the same as upstream's. Severity not published.

- Debug-evaluate compiles free identifiers as dynamic lookups. When one resolved to a module import or export,
  `LoadLookupSlot` returned the cell value without a TDZ check, so reading an uninitialized binding gave the raw
  `TdzHole` as a value; `StoreLookupSlot` also wrote to bindings that were not initialized yet.
- Now both throw a `ReferenceError` (`kNotDefined`), as the context-slot path already does. New inspector test
  `debugger/evaluate-on-call-frame-module-tdz` (its expected output comes from 15.9 and may need a check on 15.6).

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): build and run inspector `debugger/evaluate-on-call-frame-module-tdz` and `debugger/*`, and
mjsunit `modules-*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix a2c4c5c9dd (crbug 590253989)

SEGURIDAD-PORTES-33, 27-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0013`). V8 15.6 a2c4c5c9dd
(15.6.75.90, 27-11; bugs 590971898 and 590253989; cherry-pick of main 8a6bd48d91; M159 twin b10dd63a16, 15.9.128.44).
Applied as is to 15.6.75.66 (`maglev-graph-builder.cc` and `maglev-ir.h` already had FlyWeb patches; no conflict;
every file's base blob matches upstream's). Severity not published.

- In Maglev and Turbolev, the enum cache load of `for-in` (`VisitForInNext`) did not keep the enumerator map alive. If
  that map was collected, the GC could right-trim the enum cache, and the following accesses read out of bounds.
  TurboFan already had the fix (crrev.com/c/8820107).
- Now a new Maglev node, `Retain`, keeps the enumerator map alive across the enum cache load (Turbolev lowers it to
  Turboshaft's `Retain`; a constant map is retained on the code object). New tests
  `mjsunit/maglev/regress-590253989.js` and `mjsunit/turbolev/regress-590253989.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): build and run mjsunit `maglev/regress-590253989` and `turbolev/regress-590253989` (with their
flags), `maglev/*` and `turbolev/*`, with and without `--maglev`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 1941d806d2 (crbug 585624824)

SEGURIDAD-PORTES-33, 27-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0012`). V8 15.6 1941d806d2
(27-11; bugs 586790592 and 585624824; cherry-pick of main 686ea5103e; M159 twin 4ac3021e1e, 15.9.128.43).
Applied as is to 15.6.75.66 (`js-call-reducer.cc` already had a FlyWeb patch, far from this hunk; the file's base
blob matches upstream's). Severity not published.

- The Array.prototype.sort that TurboFan inlines had no checkpoint between the loop headers and the comparefn call.
  Eager deopts added when lowering the call (e.g. argument conversions for an inlined Wasm comparefn) used the frame
  state from before the sort, so a deopt re-ran the sort after earlier comparefn calls had already run their side
  effects (for instance, truncating the array).
- Now a checkpoint with the sort's snapshot continuation (`SortContinueFromSnapshotEagerFrameState`) goes right before
  the call. New test `mjsunit/regress/wasm/regress-585624824.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): build and run mjsunit `regress/wasm/regress-585624824` (with `--turbofan`), `compiler/*`,
`wasm/*` and `regress/*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 2a154b5db9 (crbug 585624825)

SEGURIDAD-PORTES-33, 26-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0011`). V8 15.6 2a154b5db9
(15.6.75.88, 26-11; bugs 588740156 and 585624825; cherry-pick of main 33cdb11f68; M159 twin 51437718f5, 15.9.128.41).
Applied as is to 15.6.75.66 (`representation-change.cc`, `simplified-lowering-verifier.cc` and
`turboshaft/operations.h` already had FlyWeb patches; no conflict). Severity not published.

- `TruncatingUseInfoFromRepresentation` returned `UseInfo::AnyTagged()` for `MachineRepresentation::kTaggedPointer`.
  When escape analysis scalar-replaced a `PropertyArray` while growing a backing store, a Phi over HeapObject-checked
  numbers could be unboxed to Float64 and re-tagged as a Smi, so TurboFan stored a Smi into a slot that must hold a
  HeapObject: a type confusion in optimized code.
- Now `kTaggedPointer` uses `UseInfo::TaggedPointer()` (keeping the pointer write barrier when boxing
  `kTaggedSigned` inputs), and the new `ChangeTaggedToTaggedPointer` boxes Smis into HeapNumbers without deoptimizing
  (TurboFan and Turboshaft lowering, verifiers and reducers).

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): build and run mjsunit (`compiler/*`, `regress/*`) and `unittests` `*SimplifiedLowering*`,
`*RepresentationChange*`; the upstream change adds no test.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 4faa529e55 (crbug 587455884)

SEGURIDAD-PORTES-33, 25-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0010`). V8 15.6 4faa529e55
(15.6.75.86, 25-11; bugs 590347928 and 587455884; cherry-pick of main 83e9c391a7; M159 twin 548f85215d). Applied as is to
15.6.75.66 (`isolate.cc` already had a FlyWeb patch; no conflict). Severity not published.

- Fast C API calls jump from optimized JS to C++ without an ExitFrame, so the unwound caller JS frame has a null `sp()`.
  With a `BackupIncumbentScope` active, `GetIncumbentContextSlow()` compared `sp()` against the scope address: in
  release builds it read 0 and could pick the wrong incumbent context. The incumbent realm feeds security decisions
  (e.g. the source of `postMessage`), so this is a cross-context confusion. Now it compares `fp()`, valid on those
  frames.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): build and run mjsunit and `cctest/test-api/*` (incumbent, `BackupIncumbentScope`, fast API calls);
`unittests` `*FastApi*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 7ef85e6153 (crbug 587040688)

SEGURIDAD-PORTES-33, 25-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0009`). V8 15.6 7ef85e6153
(15.6.75.85, 25-11; bugs 588740578 and 587040688; cherry-pick of main b9c28af54c). Applied as is to 15.6.75.66.
Severity not published.

- When a loop backedge died in the middle of `PrePhiUntaggingPhase`, later uses and deopt frames unwrapped the
  1-input Phi to its input while earlier uses still pointed at the Phi. `MaglevPhiRepresentationSelector` could then
  untag (truncate or unbox) that Phi inconsistently with its unwrapped uses: a JIT miscompile, the classic path to
  type confusion. Single-input Phis now stay tagged.
- `maglev-phi-representation-selector.cc` is not touched by any other `patches/v8` file. Maglev is on by default
  in 156, so this is reachable from any page.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): mjsunit `turbolev/regress-587040688` (`--turbolev`), `maglev/*` and `turbolev/*`, with and
without `--maglev`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix d76136bcef (crbug 589433702), ported from the M159 merge

SEGURIDAD-PORTES-33, 25-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0008`). **Not merged to 15.6
upstream yet**: ported from the M159 merge d76136bcef (V8 15.9.128.39, bugs 590348412 and 589433702; cherry-pick of
main eb88dd314f). Applied as is to 15.6.75.66 (`runtime-scopes.cc` already had a FlyWeb patch; no conflict). Severity
not published.

- In `DebugEvaluate::Local` (DevTools "evaluate on call frame"), a `var`/`function` declared by the snippet was hoisted
  past the synthetic `DebugEvaluateContext` without the parser's conflict check. `DeclareEvalHelper` could then write a
  module cell index into a `ModuleContext` (or cast a `SourceTextModule` to `JSObject`), overwrite `const`/`let`
  slots or wrap TDZ slots: memory corruption.
- Now any `ModuleContext` is rejected up front with `EvalError` (`kVarNotAllowedInEvalScope`), and lexical, read-only
  or non-simple-parameter `arguments` bindings throw a `SyntaxError` redeclaration error. New `DCHECK`s only.
- Reachable only through the debugger (DevTools open, or an extension with the `debugger` permission); applies to Mac.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): inspector test `debugger/evaluate-on-call-frame-redeclaration` and `inspector/debugger/*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 474a6307ce (crbug 576333024), M156 reland

SEGURIDAD-PORTES-33, 25-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0007`). V8 15.6 474a6307ce
(15.6.75.84, 25-11; bugs 584997097 and 576333024), the reland of af144bc8d4 (15.6.75.59), which a62636bc52 (15.6.75.60)
reverted because it "depends on" crbug 566156384 (failure on the m156 `fuchsia-x64-cast-receiver-rel` bot). The reland is
byte-identical to the original (same `patch-id`). Upstream now ships it in Chrome 156; no commit naming 566156384 shows
up on branch-heads 8078 or 8154. Applied as is to 15.6.75.66. Severity not published.

- `Builtins::InvokeApiFunction` called C++ `FunctionTemplate` callbacks (from `Execution::Invoke` and from accessor
  get/set) without the `DisallowJavascriptExecution` / `ThrowOnJavascriptExecution` / `DumpOnJavascriptExecution`
  checks that `Execution::Invoke` applies to JS. It now applies them, except for side-effect-free API constructor
  calls (`Function::NewInstanceWithSideEffectType(..., kHasNoSideEffect)`; comment only in `include/v8-function.h`).
- `ValueDeserializer::ReadJSMap`/`ReadJSSet` fill the `OrderedHashMap`/`OrderedHashSet` directly in C++ instead of
  calling `Map.prototype.set`/`Set.prototype.add`, so they no longer need an `AllowJavascriptExecution` scope.
- `src/api/api.cc` already had a FlyWeb patch; the rest are new files in `patches/v8`.

**Risk:** behaviour change. Embedder code (Blink or Brave) that calls an API function inside a no-JS scope now throws
or, under `DumpOnJavascriptExecution`, crashes the process. Chrome 156 ships it, so the Chromium side is covered; Brave
code paths need the usual browsing run.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): mjsunit `value-serializer`, `cctest/test-api/*InvokeApi*`, `*NoJS*` and `*DisallowJavascript*`
tests, `unittests --gtest_filter='ValueSerializerTest.*'`, plus full mjsunit (no new failures).

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 2ea1b126e2 (crbug 571126471), missing from the 3.0.1 parser series

SEGURIDAD-PORTES-33, 24-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0006`). Main 2ea1b126e2
(#110518, 09-10-2026, Toon Verwaest; bug 571126471), not merged to 15.6 (15.9 has it from its branch point). Applied
as is to 15.6.75.66. Severity not published.

- **Why now:** the CVE-2026-121082 parser series ported in 3.0.1 (21 commits, see the 3.0.1 section) assumed this
  commit: upstream it landed seven minutes before 618b7515c6, and its `RecordDeclarationError` guard is what
  618b7515c6 and 7f9cb9e341 rely on. Without it a later arrow head error overwrote the first one, so the series' own
  tests `es6/regress-arrow-cover-grammar-scope` and `es6/regress-strict-param-error-order` failed on the message
  text since 3.0.2 (D8-LINUX, every run).
- `ArrowHeadParsingScope::RecordDeclarationError` keeps the first error (`expression-scope.h`, added to its
  existing patch). `BaseConsumedPreparseData::GetDataForSkippableFunction` gets `CHECK_GT(end_position,
  start_position)` and `Scanner::SeekForward` gets `CHECK_GE(pos, current_pos)`, both release CHECKs: corrupted
  in-sandbox PreparseData can no longer rewind the scanner (sandbox hardening). Test
  `sandbox/regress-571126471.js` (needs `--sandbox-testing`).
- `preparse-data.cc` and `scanner.cc` are not touched by any other `patches/v8` file.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`); no bytecode change.

To check (D8-LINUX): mjsunit `es6/regress-arrow-cover-grammar-scope`, `es6/regress-strict-param-error-order` (now
green), `sandbox/regress-571126471` with the sandbox testing flags, `es6/*`, `regress/regress-567222737*` and `parser*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 78d94a8570 (crbug 586878505), ported from the M159 merge

SEGURIDAD-PORTES-33, 24-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0005`). **Not merged to 15.6
upstream yet**: ported from the M159 merge 78d94a8570 (V8 15.9.128.38, bugs 590052667 and 586878505; cherry-pick of
main 602aeed99c). Applied as is to 15.6.75.66 (one-line offset in `lookup.cc`). Severity not published.

- `ObjectLookupAccessor` (`__lookupGetter__`/`__lookupSetter__`) skipped an `AccessorInfo` and kept walking the prototype
  chain, and `LookupIterator::Next()` could carry a stale `state_` into `LookupInSpecialHolder()` on the next holder.
  Together they let a page read accessors from another realm's global without the access check. Now an `AccessorInfo`
  returns undefined (it shadows accessors further up, per spec), `Next()` resets `state_` to `NOT_FOUND` when leaving an
  ordinary holder, `NextInternal()` has a release `CHECK_EQ(NOT_FOUND, state_)`, and `STRING_LOOKUP_START_OBJECT` is
  unreachable there.
- Checked: `Start()`, `Next()` and `NextInternal()` in 15.6.75.66 are the same as in 15.9.128.37; `builtins-object.cc` is
  identical. The only callers of `NextInternal()` are `Start()` (after `LookupInHolder` and `IsFound()`) and `Next()`.
  `lookup.cc` and `builtins-object.cc` are not touched by any other `patches/v8` file. Test `regress/regress-586878505.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`).

To check (D8-LINUX): mjsunit `regress/regress-586878505`, `es6/*`, `harmony/*` and `regress/*` (the new release CHECK).

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 7be38d96f9 (crbug 585624821), the M156 merge of V8 15.6.75.82

SEGURIDAD-PORTES-33, 24-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0004`). M156 merge 7be38d96f9 (bugs
589981130 and 585624821, main 9bbff6a346) on branch-heads/15.6, applied as is to 15.6.75.66. Severity not published.

- `GraphReducer::Reduce` kept the `max_id` taken before the first reducer ran. If one reducer allocated new nodes (for
  example the `ToBoolean` wrapper of an in-place `ReduceJSInstanceOf`) and a later reducer in the same step returned
  `Replace(new_node)`, those new users stayed on the old node while its effect and control edges moved to the
  replacement, leaving a broken graph in optimized code. `max_id` is now recorded before each reducer step, and
  replacements made by an earlier reducer in the same step are reduced recursively.
- `graph-reducer.cc` and `graph-reducer.h` are not touched by any other `patches/v8` file. Tests
  `compiler/regress-585624821.js` and `compiler/regress-585624821-fast-api.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`).

To check (D8-LINUX): mjsunit `compiler/regress-585624821*` and `compiler/*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 7b49ecf357 (crbug 585625640), the M156 merge of V8 15.6.75.81

SEGURIDAD-PORTES-33, 24-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0003`). M156 merge 7b49ecf357 (bugs
587681267 and 585625640) on branch-heads/15.6, applied as is to 15.6.75.66. Severity not published.

- `CommonOperatorReducer::ReducePhi` could turn a `0 < v ? v : 0 - v` Phi into a `Word32Select`. If an input was a
  `TypeGuard`, which has no control output, the scheduler had to hoist it past the Merge, so a type valid on only one side
  of the branch was applied on both. That is a type confusion in optimized code. The reducer now skips the reduction when
  the inputs are `TypeGuard`s (`node-properties.h` gains the helper).
- `common-operator-reducer.cc` and `node-properties.h` are not touched by any other `patches/v8` file. Test
  `regress/wasm/regress-585625640.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`).

To check (D8-LINUX): mjsunit `regress/wasm/regress-585625640` and `compiler/*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix c20e1a6e22 (crbug 581560002), ported from the M159 merge

SEGURIDAD-PORTES-33, 24-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0002`). **Not merged to V8 15.6
upstream yet**: ported from the M159 merge c20e1a6e22 (V8 15.9.128.35; cherry-pick of 30ec9a07 from main; bugs 465487205
and 581560002). Severity not published; it is a V8 sandbox bug.

- TFJ trampoline builtins read the dynamic JS parameter count from the JSDispatchTable entry of the incoming dispatch
  handle late, after `PerformStackCheck` or a call/allocation. A GC there could free the unrooted entry, and the count was
  then read from a freed (and possibly reused) entry. Now `EmitBuiltinProlog` loads and caches the count at the very
  start; `SetSupportsDynamicParameterCount` and `JSTrampolineAssembler::CompileLazy` take the cached value, Torque passes
  it instead of the `DispatchHandle` type, and the load sites `DCHECK(IsAtStart())`.
- Every code hunk applies unchanged to 15.6.75.66 (18 files); no other `patches/v8` file touches them. All 15.6 callers of
  the changed signatures (`SetSupportsDynamicParameterCount` in `base.tq`, `js-to-wasm.tq` x3,
  `wasm-interpreter-wrappers.tq`; `CompileLazy` in `js-trampoline-assembler.*`; `GetDispatchHandleType` and
  `DISPATCH_HANDLE_TYPE_STRING` in Torque) are in the patched files. `mjsunit.status`: the new `[SKIP]` goes into the 15.6
  `not has_webassembly` block, on top of the existing FlyWeb hunk. Plus the test `sandbox/regress/regress-581560002.js`.

**Cache epoch:** covered by the single 40 -> 41 bump of `siguiente-3` (`brave-core/0001`).

To check (D8-LINUX): build `v8` (Torque and the builtins change), `d8` with the sandbox testing flags, mjsunit
`sandbox/regress/regress-581560002`, `wasm/*` and `sandbox/*`.

# FlyWeb: release after 3.2.2 (softmac `seguridad/siguiente-3`), V8 fix 1faf157db2 (crbug 585869521), ported from the M159 merge

SEGURIDAD-PORTES-33, 23-11-2026 (softmac `FlyWeb/seguridad/siguiente-3/brave-core/0001`). **Not merged to V8 15.6
upstream yet**: ported from the M159 merge 1faf157db2 (V8 15.9.128.34, bugs 587680279 and 585869521; cherry-pick of
5796f2ed1d from main). Severity not published; it is a sandbox escape (a write outside the V8 sandbox).

- `JSLocale` `ApplyOptionsToTag` passed the tag to `icu::LocaleBuilder::setLanguageTag()` with a
  `static_cast<int32_t>` of the `Utf8Value` length. With an in-sandbox corrupted string the UTF-8 length can be
  0xFFFFFFFF, which truncates to -1, and ICU then writes a NUL one byte before a static buffer, outside the sandbox. Now
  the tag goes through `String::ToStdString()`, whose length is bounded by `SBXCHECK_LE(length, String::kMaxLength)`.
- That bound is the 15.6 merge of 133ba8e4a90 (crbug 579314138), already in `patches/v8/src-objects-string.cc.patch`, so
  the fix is complete on our base. `js-locale.cc` is byte-identical in 15.6.75.66 and upstream before the fix; no other
  `patches/v8` file touches it. `mjsunit.status`: the same `[PASS, SLOW]` line as upstream, in the 15.6 list (the context
  differs). Plus the test `sandbox/regress/regress-585869521.js`.

**Cache epoch:** this changes the Intl builtins, so **`kFlyWebCacheEpoch` 40 -> 41**, once, for the release that carries
`siguiente-3`. Any other V8 change added to that release is covered by this same bump.

To check (D8-LINUX): `d8` with the sandbox testing flags, mjsunit `sandbox/regress/regress-585869521` and `intl*/*`.

# FlyWeb: release after 3.2.1 (softmac `seguridad/siguiente-2`), V8 fix 4db782064e (crbug 581962456), the M156 merge of V8 15.6.75.80

SEGURIDAD-PORTES-33, 23-11-2026 (softmac `FlyWeb/seguridad/siguiente-2/brave-core/0006`). **Merged to V8 15.6
upstream** as 15.6.75.80 (bugs 587682266 and 581962456; cherry-pick of d560c735c7 from main). Severity not published.

- `ParallelMove::PrepareInsertAfter` and `MoveOptimizer`'s `OperandSet` assumed stack operands only alias when their
  slot indices match. In tail calls with `stack_param_delta > 0`, a multi-slot outgoing argument (Simd128/Simd256)
  can overlap several narrower caller spill slots; a second overwritten spill move could survive, and the move
  optimizer could miss the overlap, giving wrong moves (wrong values or stack corruption). Now multi-slot stack
  aliasing is checked by slot ranges, and the register allocator verifier knows about it.
- Applies to 15.6.75.66 on top of `0004` (5dde7daf0a): upstream's `instruction.h` context already has that change.
  `src-compiler-backend-instruction.h.patch` now holds both changes, from the pristine 15.6.75.66 file. No other
  `patches/v8` file touches the rest. Plus the unittests and the mjsunit test `regress/wasm/regress-simd-581962456.js`.

**Cache epoch:** this changes generated code; covered by the bump to 40 in `0002`.

To check (D8-LINUX): mjsunit `regress/wasm/regress-simd-581962456`; `v8_unittests --gtest_filter='*MoveOptimizer*:*InstructionTest*'`.

# FlyWeb: release after 3.2.1 (softmac `seguridad/siguiente-2`), V8 API 229a53b537 (v8::Object::TryGetWithNoSideEffects), the M156 merge needed by the Blink fix for crbug 574749469

SEGURIDAD-PORTES-33, 23-11-2026 (softmac `FlyWeb/seguridad/siguiente-2/brave-core/0005`). **Merged to V8 15.6
upstream** on 18-11 (after 15.6.75.66). It adds `v8::Object::TryGetWithNoSideEffects()`, which reads a property
without calling accessor getters, `Proxy` traps or interceptors (a read that would need one returns empty). Blink's
ad tracker uses it in the M156 fix 56957c2512 (crbug 574749469, `siguiente-2/chromium/0005`), which does not build
without it.

- The upstream diff applies unchanged to 15.6.75.66 (`git apply --check` clean): `include/v8-object.h`,
  `src/api/api.cc`, `src/objects/js-objects.{h,cc}`, `src/logging/runtime-call-stats.h` and the unittest
  `v8-object-unittest.cc`. No other `patches/v8` file touches them.
- New API only; no change to generated code or bytecode. The bump to 40 in `0002` covers the release anyway.

To check (D8-LINUX): `v8_unittests --gtest_filter='*TryGetWithNoSideEffects*'`.

# FlyWeb: release after 3.2.1 (softmac `seguridad/siguiente-2`), V8 fix 5dde7daf0a (crbug 585624832), the M156 merge of V8 15.6.75.79

SEGURIDAD-PORTES-33, 23-11-2026 (softmac `FlyWeb/seguridad/siguiente-2/brave-core/0004`). **Merged to V8 15.6
upstream** as 15.6.75.79 (bugs 587681266 and 585624832; cherry-pick of e1b2c1bc74 from main). Severity not published.
The upstream diff applies unchanged to 15.6.75.66 (`git apply --check` clean).

- `GapResolver::PerformCycle` picked the destination representation for general-purpose temporaries. On x64, a
  64-bit-to-32-bit move resolved through `kScratchRegister` was emitted as `movl` on both legs, zeroing the upper
  32 bits that a later 64-bit instruction still read. Now the temporary uses `WiderGpRepresentation(src_rep,
  dst_rep)`, and the code generators (x64; also loong64, mips64, riscv, not built for FlyWeb) honour it.
- No other `patches/v8` file touches `gap-resolver.cc`, `instruction.h`, the code generators or
  `test-code-generator.cc`. Plus the cctest change and the mjsunit test `wasm/regress-585624832.js`.

**Cache epoch:** this changes generated code; covered by the bump to 40 in `siguiente-2/brave-core/0002`.

To check (D8-LINUX): `d8`, mjsunit `wasm/regress-585624832`, cctest `test-code-generator/*`, and `compiler/*`, `wasm/*`.

# FlyWeb: release after 3.2.1 (softmac `seguridad/siguiente-2`), V8 fix df4a1dd5f5 (crbug 585614985), the M156 merge of V8 15.6.75.77

SEGURIDAD-PORTES-33, 23-11-2026 (softmac `FlyWeb/seguridad/siguiente-2/brave-core/0003`). **Merged to V8 15.6
upstream** as 15.6.75.77 (bugs 588740103 and 585614985; cherry-pick of cb621e4b70 from main). Severity not published.
The V8 gitlink stays at 15.6.75.66 and the fix goes in as a patch, like the others; the upstream diff applies
unchanged to 15.6.75.66 (`git apply --check` clean).

- During inlining, DeadCodeElimination can replace a Checkpoint's FrameState input, or a FrameState's locals, with
  DeadValue while that node is still on the GraphReducer stack. `JSInliningHeuristic::TryReuseDispatch` then read and
  wrote out of bounds (release builds) when it wrapped that state. Now it bails out when the Checkpoint's frame state
  is not a FrameState or when `CollectStateValuesOwnedUses` meets a DeadValue locals input, and `FrameState::locals()`
  accepts DeadValue like `parameters()` and `outer_frame_state()`.
- No other `patches/v8` file touches `common-operator.h` or `js-inlining-heuristic.cc`. Plus the mjsunit tests
  `compiler/regress-585614985-1.js` and `-2.js`.

**Cache epoch:** this changes optimized code; covered by the bump to 40 in `siguiente-2/brave-core/0002`.

To check (D8-LINUX): `d8`, mjsunit `compiler/regress-585614985-*` and `compiler/*` with and without Maglev.

# FlyWeb: release after 3.2.1 (softmac `seguridad/siguiente-2`), V8 fix a92c222bca (crbug 585625644), ported from the M159 merge

SEGURIDAD-PORTES-33, 23-11-2026 (softmac `FlyWeb/seguridad/siguiente-2/brave-core/0002`). **Not merged to V8 15.6
upstream yet**: ported from the M159 merge a92c222bca (V8 15.9.128.29, bugs 588195794 and 585625644; cherry-pick of
a7644692f0 from main). Severity not published.

- `MachineOptimizationReducer::ReduceLoad` constant-folded any offset-0 load from a HeapObject constant into the
  object's map, as a Tagged HeapConstant. In unreachable code, load elimination and index adjustments can leave a
  raw or non-tagged load (e.g. a Float64 element load whose byte offset folds to 0) on such a constant; folding it
  gave a Tagged value where a Float64 (or other untagged) one was expected. Now the map is folded only for
  `kind.tagged_base`, non-atomic loads whose `loaded_rep` is `TaggedPointer` or `AnyTagged`.
- `machine-optimization-reducer.h` is byte-identical in 15.6.75.66 and at the tip of 15.6; no other `patches/v8`
  file touches it. Same change as upstream for the map fold. **Not carried:** the upstream guard on the `String`
  length fold, because 15.6 does not have that fold. Plus the mjsunit test `wasm/turboshaft/regress-585625644.js`.

**Cache epoch:** this changes optimized code, so **`kFlyWebCacheEpoch` 39 -> 40**, once, for the release that
carries `siguiente-2`. Any other V8 change added to that release is covered by this same bump.

To check (D8-LINUX): `d8`, mjsunit `wasm/turboshaft/regress-585625644` and `compiler/*`, `wasm/*` with and without
Maglev.

# FlyWeb 3.2.1: cctest adaptation for 46c1404 (test only)

SEGURIDAD-PORTES-33, 21-11-2026 (softmac `FlyWeb/seguridad/siguiente/brave-core/0003`; asked by COORDINACIÓN-58 after
D8-LINUX-5 found it). The 3.1.4 patch for **46c1404** (581561827) removed the `frame_at_start` parameter of
`JumpThreading::ComputeForwarding` but left out its cctest change, so `test/cctest/compiler/test-jump-threading.cc`
did not compile. This adds that change: the call in `VerifyForwarding` drops the last argument. Applied to 15.6.75.66
the file is byte-identical to upstream 15.6.75.76. Test code only: no change to d8 or the browser, no cache epoch.

To check (D8-LINUX): cctest builds; `cctest/test-jump-threading/*`.

# FlyWeb 3.2.1: cache epoch

SEGURIDAD-PORTES-33, 21-11-2026 (softmac `FlyWeb/seguridad/siguiente/brave-core/0002`, same pattern as MOTOR-47's
`3.2-v8/0002`; asked by COORDINACIÓN-57). Titín decided (21-11, softmac `docs/DIRECTIVAS.md`, #1166) that the 3.2.0
ships without `siguiente/` and that all of it is the 3.2.1. The 3.2.1 changes V8 on top of 3.2.0 only with
`siguiente/brave-core/0001` (352e9c46c2, crbug 585624828), which changes optimized code, so **`kFlyWebCacheEpoch`
38 -> 39**, once, for the whole release. Any other V8 change added to the 3.2.1 is covered by this same bump.

# FlyWeb: pending (after the 3.2.0 batch unless Titín decides otherwise), V8 fix 352e9c46c2 (crbug 585624828), ported from the M159 merge

SEGURIDAD-PORTES-33, 21-11-2026 (softmac `FlyWeb/seguridad/siguiente/brave-core/0001`). On top of
`pendiente/brave-core/0005`. **Not merged to V8 15.6 upstream yet**: ported from the M159 merge 5b7c1a1f0f (V8
15.9.128.27, bugs 588203225 and 585624828; cherry-pick of 352e9c46c2 from main).

- In `RepresentationChanger::GetWord64RepresentationFor`, a float or tagged number of type
  `kDoubleRepresentableInt64OrMinusZero` with a use that identifies +0 and -0 was converted with
  `ChangeFloat64ToInt64`/`ChangeTaggedToInt64`. Both lower to `ReversibleFloat64ToInt64`, which assumes the Int64 can
  be converted back to the same Float64; that is false for -0.0. Now `TruncateFloat64ToInt64` is used in that case
  (unboxing tagged inputs with `ChangeTaggedToFloat64` first), and `SimplifiedLoweringVerifier` propagates truncations
  through it.
- `representation-change.cc` and `simplified-lowering-verifier.cc` are byte-identical in 15.6.75.66 and in the patched
  tree; no other `patches/v8` file touches them; same diff as upstream (patch-id checked), plus the mjsunit test
  `compiler/regress-585624828.js`. **Not carried:** the upstream unittest changes (`representation-change-unittest.cc`,
  which in 15.6 is the cctest `test-representation-change.cc` with different helpers, and a new Turboshaft
  `machine-optimization-reducer-unittest.cc` case that checks existing reducer behaviour, not the fix).

**Cache epoch:** this changes optimized code. If it ships in 3.2.0, the 3.2.0 bump to 38 covers it; if it ships later,
that release must bump `kFlyWebCacheEpoch` again.

To check (D8-LINUX): `d8`, mjsunit with and without Maglev, especially `compiler/regress-585624828`, and
`cctest/test-representation-change/*`, in release and debug.

# FlyWeb: pending for the next release, V8 15.6.75.76 fix c37ab55c4a (crbug 579314138)

SEGURIDAD-PORTES-33, 20-11-2026 (softmac `FlyWeb/seguridad/pendiente/brave-core/0005`). For FlyWeb 3.2.0, on top of
`FlyWeb/parches/3.2-v8/0002` (the 3.2.0 cache epoch; V8 15.6.75.66 with all the patches below; gitlink unchanged).

- **c37ab55c4a** [M156] "[sandbox] Bound length in String::ToStdString and ToCString" (bugs 587681388, 585869521,
  579314138; V8 15.6.75.76 on the 8078 branch, cherry-pick of 133ba8e4a9). A string corrupted inside the V8 sandbox
  could make `ToStdString`/`ToCString` compute 0xFFFFFFFF UTF-8 bytes, which ICU then truncated to -1 (out-of-bounds
  write in `ultag_parse`). Two `SBXCHECK_LE(length, String::kMaxLength)` close it. Applied to 15.6.75.66 the three
  files are byte-identical to upstream 15.6.75.76; no other `patches/v8` file touches them.
- **Cache epoch:** not needed for this one (runtime C++ only, no bytecode or generated code change); the 3.2.0
  bump to 38 above covers the release anyway.

To check (D8-LINUX): `d8`, mjsunit `sandbox/regress/regress-579314138-1` and `-2` (they need `--sandbox-testing`,
i.e. a build with `v8_enable_sandbox` and the sandbox testing mode; skip and say so if unavailable).

# FlyWeb 3.2.0: final cache epoch

MOTOR-47, 20-11-2026 (softmac `FlyWeb/parches/3.2-v8/0002`, order agreed with SEGURIDAD-PORTES-33). The 3.2.0 changes
V8 on top of 3.1.4 with the pending fixes below (`pendiente/brave-core/0001`-`0004`: d68cecd900, the M159 merges
a0f2c9f8c3 and 51512210b3, which change bytecode and optimized code, and ceb90d38eb, the SHA-256 source hash of the
code cache, which changes its format) and with `src-base-ieee754.cc.patch` (LIBC_MATH, softmac
`3.2-renderer-webgl/0003`). All of them change generated code or the cache format, so **`kFlyWebCacheEpoch` 37 -> 38**,
once, for the whole release.

# FlyWeb: pending for the next release, V8 fix 51512210b3 (crbug 585614984), ported from the M159 merge

SEGURIDAD-PORTES-33, 20-11-2026 (softmac `FlyWeb/seguridad/pendiente/brave-core/0004`). Not in 3.1.4: it waits for
the next FlyWeb release. On top of `pendiente/brave-core/0003`. **Not merged to V8 15.6 upstream yet**: ported from
the M159 merge 202e0e7f26 (V8 15.9.128.22, bugs 587681919 and 585614984; cherry-pick of 51512210b3 from main).

- In `BytecodeGenerator::VisitCall`, optional-chain property calls such as `(a?.foo().bar)()` left the receiver
  register unwritten on the null/undefined short-circuit path while `CallAnyReceiver` still read it, and
  `BytecodeAnalysis` then treated that register as live across preceding `try/catch` blocks. The fix stores
  `undefined` into the receiver register on that path (new `BuildOptionalChain` overload), checks exception-edge
  liveness in `LivenessIsValid` (DEBUG only), and makes Maglev clear dead registers and the accumulator in
  `InterpreterFrameState::CopyFrom` (except for dummy units) and fill the resume targets in
  `VisitSwitchOnGeneratorState` with the optimized-out constant.
- Same content as upstream for every hunk; one hunk is re-anchored: in 15.6 `InterpreterFrameState::CopyFrom`
  also calls `known_node_aspects_->virtual_objects().Snapshot()` inside the `if (known_node_aspects_)` block, and
  the new block goes right after that `if`, as upstream. Every API it uses exists in 15.6.75.66
  (`HandlerTable::LookupHandlerIndexForRange`, the `BytecodeLivenessState` iterator, `GetRootConstant`,
  `MaglevCompilationUnit::NewDummy`, `SubgraphBase`).
- `src-interpreter-bytecode-generator.cc.patch` and `src-maglev-maglev-graph-builder.cc.patch` already existed:
  they are regenerated against 15.6.75.66 with the previous changes plus this fix (the old interpreter patch had
  an older preimage and applied with a one-line offset). The rest are new files.

**Cache epoch:** every V8 patch bumps `kFlyWebCacheEpoch` (`docs/SEGURIDAD.md`); bytecode changes in particular
must not reuse old code caches. It is NOT bumped here; whoever integrates this sets the epoch for that release.

To check (D8-LINUX): `d8`, mjsunit with and without Maglev, especially `maglev/regress-585614984`, in release and
debug (debug runs the new exception-edge liveness check and the new `DCHECK_NOT_NULL` on Maglev frame reads, which
would catch any 15.6-only path that reads a cleared register).

# FlyWeb: pending for the next release, V8 15.6.75.74 fix ceb90d38eb (SHA-256 code-cache source hash)

SEGURIDAD-PORTES-33, 20-11-2026 (softmac `FlyWeb/seguridad/pendiente/brave-core/0003`). Not in 3.1.4: it waits for
the next FlyWeb release. On top of `pendiente/brave-core/0002` (V8 15.6.75.66 with all the patches below; gitlink
unchanged).

- **ceb90d38eb** [M156] "[snapshot] Ship --code-cache-source-hash-sha256 by default" (bugs 587680873, 568907349,
  582651043, 582260175; V8 15.6.75.74 on the 8078 branch). Backport of three trunk changes: the code cache's
  source hash becomes a SHA-256 of the full source and wrapped arguments (with one-byte/two-byte domain separation)
  instead of the source length, and the flag is shipped on. A code cache made for one script can no longer be
  accepted for a different script of the same length. Applied to 15.6.75.66 the five files come out byte-identical
  to upstream 15.6.75.74; no other `patches/v8` file touches them; `src/utils/sha-256.h` is already in 15.6.75.66.
- Side effect: the serialized code-cache format changes, so every existing code cache is rejected once and rebuilt.

**Cache epoch:** every V8 patch bumps `kFlyWebCacheEpoch` (`docs/SEGURIDAD.md`). It is NOT bumped here; whoever
integrates this into the next release sets the epoch for that release.

To check (D8-LINUX): `d8`, mjsunit (especially `code-cache-sha256`), `cctest/test-serialize/*` (code cache tests).

# FlyWeb: pending for the next release, V8 fix a0f2c9f8c3 (crbug 585625642), ported from the M159 merge

SEGURIDAD-PORTES-33, 20-11-2026 (softmac `FlyWeb/seguridad/pendiente/brave-core/0002`). Not in 3.1.4: it waits for
the next FlyWeb release. On top of `pendiente/brave-core/0001` (V8 15.6.75.66 with all the patches below; gitlink
unchanged). **Not merged to V8 15.6 upstream yet**: ported from the M159 merge 27e138a575 (V8 15.9.128.21, bugs
587680496 and 585625642; cherry-pick of a0f2c9f8c3 from main).

- TurboFan lowered `JSLoadContextNoCell`, `JSStoreContextNoCell` and `JSHasContextExtension` with
  `graph()->start()` as control, so context loads could be scheduled before a resumable loop's
  `SwitchOnGeneratorState` (generators and async functions) and read the wrong context. The operators now take a
  control input, `JSTypedLowering` uses the node's own control, and `JSNativeContextSpecialization` passes it.
- `src/compiler/js-typed-lowering.cc`, `js-operator.cc` and `js-native-context-specialization.cc` are
  byte-identical in 15.6.75.66 and in the 15.6 branch head (.73), and no other `patches/v8` file touches them. They
  differ from 15.9 elsewhere, but every upstream hunk applies to 15.6.75.66 with line offsets only and the same
  content (patch-id checked), plus the mjsunit test `compiler/regress-585625642.js` and the
  `js-typed-lowering-unittest.cc` changes. In 15.6 no other site builds these nodes with explicit inputs
  (`bytecode-graph-builder.cc` adds control from the operator; `js-context-specialization.cc` uses `ChangeOp`).
- **FlyWeb adaptation (test only):** in 15.6 the context-specialization tests still live in
  `test/cctest/compiler/test-js-context-specialization.cc` (upstream later moved them to
  `test/unittests/compiler/js-context-specialization-unittest.cc`). The upstream hunks for that unittest apply
  cleanly to the cctest and are carried there, so every `LoadContextNoCell` node in it gets a control input.

**Cache epoch:** every V8 patch bumps `kFlyWebCacheEpoch` (`docs/SEGURIDAD.md`). It is NOT bumped here; whoever
integrates this into the next release sets the epoch for that release.

To check (D8-LINUX): `d8`, mjsunit with and without Maglev (especially `compiler/regress-585625642`, with
`--allow-natives-syntax`), `cctest/test-js-context-specialization/*` and
`unittests --gtest_filter='JSTypedLoweringTest.*'`, in release and debug (debug runs the graph verifier on the
new input counts).

# FlyWeb: pending for the next release, V8 15.6.75.72 fix d68cecd900 (crbug 583479274)

SEGURIDAD-PORTES-32, 19-11-2026 (softmac `FlyWeb/seguridad/pendiente/brave-core/0001`). Not in 3.1.4 (build 47
was already published): it waits for the next FlyWeb release. On top of `local/3.1.4-adapt` (V8 15.6.75.66 with all
the patches below; gitlink unchanged):

- **d68cecd900** (583479274, 587681789; V8 15.6.75.72 on the 8078 branch, cherry-pick of b30c1cdb7f): when the
  debugger stores into a context slot that the parser marked `kNotAssigned`, the isolate now records that
  `kNotAssigned` is no longer reliable, deoptimizes existing code, and TurboFan (`bytecode-graph-builder.cc`,
  `js-heap-broker.cc`) and Maglev (`maglev-reducer-inl.h`) stop constant-folding those slots. Only reachable with
  the debugger attached (DevTools or `chrome.debugger`). The seven source files are byte-identical in 15.6.75.66
  and in the fix's parent (a97fec97ff, .71), and no other `patches/v8` file touches them: clean cherry-pick.
  Test: `test/inspector/debugger/context-set-unassigned-optimized.js`.

**Cache epoch:** every V8 patch bumps `kFlyWebCacheEpoch` (`docs/SEGURIDAD.md`). It is NOT bumped here because the
target release is not decided yet; whoever integrates this into the next release sets the epoch for that release.

To check (D8-LINUX): `d8`, mjsunit with and without Maglev, and the `inspector` suite, especially
`debugger/context-set-unassigned-optimized`.

# FlyWeb: 3.1.4 integration (parts 4 -> 5 -> 6), V8 15.6.75.70 fix and final cache epoch

SEGURIDAD-PORTES-30, 18-11-2026 (softmac `FlyWeb/seguridad/3.1.4/integracion/brave-core/0001`). On top of parts 4,
5 and 6 in that order (V8 15.6.75.66 with all the patches below; gitlink unchanged):

- **fdbb7b1** (577314726; V8 15.6.75.70 on the 8078 branch, from 740f16ea23): object literal boilerplates that were
  normalized to a `NameDictionary` are walked in enumeration order, so the nested `AllocationSite` list stays in
  sync with `DeepWalk` (ElementsKind feedback was attributed to the wrong site). `src/runtime/runtime-literals.cc`
  is identical in .66 and .69: clean cherry-pick. Test `regress/regress-577314726.js`.
- **`kFlyWebCacheEpoch` -> 37**, the single final value for 3.1.4 (part 5 left it alone; part 6 set 36).

Not taken: 229a53b (15.6.75.71, bug 574749469) only adds the `v8::Object::TryGetWithNoSideEffects()` API for a
Blink change that is not on the 8078 branch yet; it changes nothing on its own.

To check (D8-LINUX): `d8` and mjsunit with and without Maglev, especially `regress/regress-577314726.js`.

# FlyWeb: 3.1.4 part 6, V8 15.6.75.66 + four Chrome 158 Lows

SEGURIDAD-PORTES-28, 18-11-2026 (softmac `FlyWeb/seguridad/3.1.4/parte6/brave-core/0001`, on top of part 4). None is merged to 15.6;
all four apply cleanly on the .66 with the earlier patches. The V8 gitlink stays at .66:

- **0b3bd2b** (553263303, CVE-2026-130916): `Runtime.getHeapUsage` and `Runtime.getIsolateId` only for fully
  trusted inspector clients (not `chrome.debugger` extensions). Tests `inspector/runtime/get-heap-usage.js` and
  `get-isolate-id.js`.
- **336a6b3** (568986689, CVE-2026-131005): the deep serialization dedup map keeps indices, bounds-checked on
  lookup, instead of raw pointers in sandbox memory. Test `inspector/regress/regress-crbug-568986689.js`.
- **fb3bcc3** (572312093, CVE-2026-130950): `V8Console` data in a `CppHeapExternal` instead of a `v8::Array`; the
  inspector tags move to the non-wrappable list of `cppheap-pointer-tag.h` (V8-internal).
- **0ac2b27** (574412712, CVE-2026-131098): Maglev `StringLengthStaticLowerBound` only trusts static constants (the
  bound is cached on `StringConcat` across merges); the graph verifier checks the cached bound in debug builds.
  Test `maglev/regress-574412712.js`.
- `kFlyWebCacheEpoch` 35 -> **36** (0ac2b27 changes optimized code).

To check (D8-LINUX): `d8` and mjsunit with and without Maglev, especially `maglev/regress-574412712.js` and
`maglev/*`; if the inspector suite runs, `inspector/runtime/get-heap-usage.js`, `get-isolate-id.js` and
`regress/regress-crbug-568986689.js`.

# FlyWeb: 3.1.4 part 5, two Chrome 157 Mediums

SEGURIDAD-PORTES-27, 18-11-2026 (softmac `FlyWeb/seguridad/3.1.4/parte5/brave-core/0001`). On top of part 4
(V8 15.6.75.66 with the patches below; gitlink unchanged):

- **42d78d0f3d** (564190098, CVE-2026-121132, information leak): `WasmEngine` reuses a cached `Script` for a
  native module only when the source URL matches; a module compiled again with another URL gets its own `Script`
  (`std::vector<WeakScriptHandle>` per module). `include/v8-wasm.h` only changes a comment. Unit test left out.
- **b1457bd47a** (568010379, CVE-2026-121218, type confusion): Maglev only treats `PREVIOUS_INDEX` context loads as
  non-aliasing when rooted at the incoming `InitialValue` context. Test `turbolev/regress-568010379.js`.
- Both change generated code: `kFlyWebCacheEpoch` must move past the shipped 3.1.3 value (34). This patch does not
  set it; the 3.1.4 integration sets a single final epoch above the part 4 one (35).

Not taken: 41c77763fd (same bug as "Bug:", an optimization refactor, no fix); dd1db91ac1 (567169222) is already in
15.6.75.66; a2181b6968 (570104009) only touches `d8`.

To check (D8-LINUX): `d8` and mjsunit with and without Maglev, especially `turbolev/regress-568010379.js`,
`maglev/*`, `turbolev/*` and `wasm/*`.

# FlyWeb: 3.1.4, V8 15.6.75.66 + the 8078 branch fixes of 15.6.75.68 and .69

SEGURIDAD-PORTES-29, 18-11-2026 (softmac `FlyWeb/seguridad/3.1.4/parte4/brave-core/0001`). After 3bd3db9df2 the
8078 branch rolled V8 from 15.6.75.67 to .69 (bd0e1ecfa, ahead of the .111 tag). Of its three merges, b18f156 is
659b8bf (already here); the other two go in as patches, like the rest. The V8 gitlink stays at .66:

- **46c1404** (581561827, [M156] merge of 14a5145e4f): `JumpThreading::ComputeForwarding` no longer forwards jumps
  across frame construction or deconstruction (a loop back edge forwarded into a block that builds the frame
  re-ran the prologue until stack overflow). Touches the Turboshaft register allocation phase too. Test
  `regress/wasm/regress-simd-581561827.js` (the cctest change stays out).
- **c9afe36** (576957750, [M156] merge of f4563ea807): regexp `replace` clears the padding after trimming the
  result string. Test `regress/regress-576957750.js`.
- `kFlyWebCacheEpoch` 34 -> **35** (optimized code changes).

To check (D8-LINUX): `d8` and mjsunit with and without Maglev, especially the two new tests, `compiler/*`,
`regexp*` and `wasm/*simd*`.

# FlyWeb: 3.1.4, V8 15.6.75.66 + 5787048 (branch fix of 15.6.75.67)

SEGURIDAD-PORTES-26, 18-11-2026 (softmac `FlyWeb/seguridad/3.1.5/brave-core/0003`; the `3.1.5/` folder is part 3
of 3.1.4). The 8078 branch rolled V8 to 15.6.75.67 after the .110 tag; its only change is this one. The V8 gitlink
stays at .66 and the fix goes in as a patch, like the others:

- **5787048** (577323082, [M156] merge of d4f0bef5aa): `JSCallReducer::Finalize` calls `Revisit(node)` for
  in-place reductions, so new inputs are visited and the other reducers (dead code elimination, inlining
  heuristic) run on the updated node. Test `compiler/regress-577323082.js`.
- `kFlyWebCacheEpoch` 33 -> **34** (optimized code changes).

To check (D8-LINUX): `d8` and mjsunit with and without Maglev, especially `compiler/regress-577323082.js` and
`compiler/*`.

# FlyWeb: 3.1.5, V8 15.6.75.66 + 659b8bf + three Chrome 158 Mediums

SEGURIDAD-PORTES-25, 18-11-2026 (softmac `FlyWeb/seguridad/3.1.5/`). None is merged to 15.6; all three apply
clean on 15.6.75.66 with the patches above:

- **19048d3** (571348848, CVE-2026-131087, type confusion): Turboshaft wasm `AssertNotNullTypecheck` keeps the
  `AssertNotNull` result and `WasmTypeCheckOp` gets `CanDependOnChecks()`, so a type check cannot be scheduled
  above its null check. Test `regress/wasm/regress-571348848.js`.
- **33ab43a** (576225189, CVE-2026-131097): the regexp results cache no longer hands groups objects of one native
  context to a replace callback in another (cache hit only if created in the current native context). Test
  `regress/regress-576225189.js`.
- **65afc9f** (577305505, CVE-2026-130988, OOB read): wasm Proxy-on-Prototype trap inlining reads the trap from
  the actual holder, requires a stable handler map and records the dependencies. Test
  `regress/wasm/regress-577305505.js`.
- Not ported: 1942561 (568908052, CVE-2026-130923), Android stack size only.
- `kFlyWebCacheEpoch` 32 -> **33** (compiler and runtime changes; one epoch for the whole release).

To check (D8-LINUX): `d8` and mjsunit with and without Maglev, especially the three new tests, `wasm/gc*`,
`wasm/*proxy*`, `regexp*` and `es6/string-replace*`.

# FlyWeb: 3.1.4, V8 15.6.75.66 + 659b8bf

SEGURIDAD-PORTES-24, 18-11-2026 (brave-core `seg/3.1.4`). Inventory in softmac `FlyWeb/seguridad/3.1.4/INVENTARIO.md`.

- **659b8bf** (573263262, CVE-2026-131042, High, Chrome 158; not merged to 15.6): regexp code generation errors from
  `Trace::Flush` are no longer ignored. `Node::LimitVersions` returns the new `FAILED`, the four `Emit` callers return
  `EmitResult::Error()`, `ActionNode::Emit` returns the `Flush` result, `EmitResult` is `V8_NODISCARD` and
  `Compiler::Assemble` CHECKs instead of reporting "too big". Clean on 15.6.75.66; every `Emit`/`Flush` caller in
  15.6's `regexp-compiler.cc` already uses the result, so `V8_NODISCARD` adds no warning. With
  `regress/regress-573263262.js`.
- `kFlyWebCacheEpoch` 31 -> **32**.

To check (D8-LINUX): `d8` and mjsunit with and without Maglev, especially `regress/regress-573263262.js` and
`regexp*`, `harmony/regexp*`, `es6/unicode-regexp*`.

# FlyWeb: 3.0.2, V8 15.6.75.51

SEGURIDAD-PORTES-20, 09-11-2026 (brave-core `seg/3.0.2`). The roll 6500240d22 -> 182f13107b (15.6.75.51, the
`v8_revision` of Chrome 156.0.8078.98) lives in the Chromium series (lamosquita-net/chromium `seg/3.0.2`). It adds
one `[M156]` merge: **34ad010** (579278668), self-referential DeadValue in EscapeAnalysisReducer, an out-of-bounds
access in the Turboshaft OperationBuffer. Compiler only, no bytecode change: cache epoch stays at 31. The patches
in this directory apply unchanged (none touches `src/compiler/`).

# FlyWeb: 3.0.1 (FS.42), post-156.0.8078.90 V8 fixes on 15.6.75.50

SEGURIDAD-PORTES-19, 07-11-2026 (brave-core `seg/3.0.1` on `nube/b2-porte-t11` bf4262a094). Base: V8 6500240d22 =
15.6.75.50, the `v8_revision` of Chrome 156.0.8078.96 (the DEPS roll lives in the Chromium series,
`FlyWeb/seguridad/3.0.1/` in softmac). The 14 `[M156]` merges after .90 come with the roll (5efaafc =
CVE-2026-121068). On top, from main:

- **b56fe9b** (568794851, CVE-2026-121228): no switches or jump tables in dead code. Clean. Changes bytecode, so
  **cache epoch 30 -> 31**. Test `regress/regress-568794851.js`.
- 2481396 (same bug): DCHECK only, not needed in Release.
- **CVE-2026-121082 (567222737), branch `seg/3.0.1-parser` only (proposal, on top of `seg/3.0.1`):** the bug
  is a parser hardening campaign of 20 commits on main (Oct 2026), not 3. None is merged to 15.6. In date order
  on 15.6.75.50 + b56fe9b, 19 apply clean; 1aae39c needs 48baedfda first ("Disallow conditional chaining after
  non-short-circuit expressions", no bug of its own) and then applies clean. Total 21 commits, src +194/-158 in
  6 files (`expression-scope.h`, `parser-base.h`, `parser.{h,cc}`, `preparser.cc`, `scoped-list.h`), 21 new
  mjsunit tests. The cache epoch stays 31 (the same release bumps it). Upstream order (our cherry-picks):
  - a15eb890c [parser] Parse dynamic import arguments as AssignmentExpression
  - 4fd0673c7 [parser] Preserve strict arrow parameter errors across nested parens
  - a196b18e3 [parser] Validate non-arrow call arguments as expressions
  - 507386e2a [parser] Parse yield operand as AssignmentExpression
  - 9eefdd7be [parser] Preserve strict parameter errors when reparsing lazy arrow functions
  - 13627da01 [parser] Consolidate and remove redundant AcceptINScopes
  - 647db5d5b [preparser] Validate formal parameters even when body has syntax error
  - 1ea636d06 [parser] Validate non-pattern sub-expressions in patterns and arrow heads
  - cf59165c1 [parser] Fix error validation in object rest/spread properties
  - 7681b4e74 [parser] Report kStrictEvalArguments in destructuring sub-patterns
  - d59d17acd [parser] Parse bracketed property keys and template spans as expressions
  - b48bd1f28 [parser] Validate expression before rewriting invalid for-in/of LHS
  - 667816fb2 [parser] Fix arrow head declaration and pattern error validation
  - 5c77db809 [parser] Check IsIdentifier for `for (async of ...)` restriction
  - 638adbc78 [parser] Validate expression errors before rewriting invalid LHS
  - 7b9c5a37f [parser] Restrict arrow cover-grammar extensions to arrow head scopes
  - 1573f5126 Reland "[parser] Only classify arrow parameters and set initializers in arrow heads"
  - 113ade0ab [parser] Preserve first strict parameter and arrow declaration error
  - 647555485 [parser] Fix spread errors in async() calls inside async arrow params
  - 92c78618c [parser] Disallow conditional chaining after non-short-circuit expressions
  - 4002a9df0 [parser] Fix over-marking variables as assigned in ValidatePattern

# FlyWeb: FS.38 (rule 17 of level 137), post-137 V8 fixes on 13.7.152.17

SEGURIDAD-PORTES-15, 30-10-2026 (brave-core `seg/fs38-v8` on `nube/motor-137` 78237a70). Base: 13.7.152.17 + the 240
`patches/v8` of level 137 (all apply; the .18/.19 merges 484172fda and 4278d6d37 are already in them). Branch 13.7 has
nothing else after .19; the newest branch head is still 15.8. Reviewed every merge on the branch heads 13.7 (after .17)
to 15.8 (657 commits, 341 originals), each `git apply`-checked against 13.7 + `patches/v8`: 67 already in, 36 apply,
238 conflict (most are already ported by hand in FS.29-FS.37, need code 13.7 does not have, or are Maglev). The FS.36
and FS.37 verdicts were re-read against 13.7. **New in 13.7: JSPI and Wasm deopt are on by default** (`jspi` is a
shipped Wasm feature, `wasm_deopt` defaults to true on x64; 13.5 and 13.6 had both off), and neither gin 116 nor
brave-core touches them (no `--no-experimental-wasm-jspi`/`--no-wasm-deopt`, no `SetWasmJSPIEnabledCallback`). So the
JSPI and Wasm deopt merges that FS.36/FS.37 left as "off" were redone. **Ported, 6 (cache epoch 27 -> 28; none changes
bytecode):**

- **Clean:** 9d9ccafe3b (code cache source hash checked before the background merge; was a risk since FS.36).
- **Almost clean:** c4a1766500 (565328105, Wasm deopt data checks and no cloning of blocks with `DeoptimizeIf` in
  Turboshaft branch elimination; the deoptimizer CHECKs on 13.7's code, which has no `is_simd128_reg` case).
- **By hand, JSPI (x64 only; FlyWeb ships no other architecture):** 49a1dbeb1b (561655173, `WasmResume`/`WasmReject`
  abort unless called with exactly one argument), 3137a74400 (561655173, a returning or rejecting JSPI stack jumps to
  the parent's own return address, kept in `StackSwitchFrameConstants::kParentReturnAddressOffset` = the wrapper
  buffer slot, so `WasmResume`'s two slots are popped), 54cf5fa964 (485784597, `return_switch` clears the active
  suspender's stack EPT entry before the stack goes to the pool; 13.7 has no `return_jspi_stack`), 13c7629466
  (501147587, the same when an exception, e.g. a termination, unwinds through the stack: 13.7's unwind loop does not
  track the suspender, so the chain from `kActiveSuspender` is searched for the owner). All four are sandbox-escape
  hardenings (they need an in-sandbox corruption first). The upstream tests need `--sandbox-testing` and the
  `sandbox/wasm-jspi.js` helper 13.7 lacks; our own `wasm/regress-flyweb-jspi-return.js` checks the normal
  completion and rejection paths instead.

**JSPI / Wasm deopt merges after 13.7.152.17:** ported the five above; already in 13.7 + `patches/v8`: 25e22b601c
(SBXCHECK), 07398289d9, d49d5148c9. Not ported: 7f6e1abfad and 752405a70a (WasmResume formal parameter count /
JSDispatchTable arity metadata: 13.7 has no `GetJSBuiltinState`/JS-trampoline allowlist, and changing the SFI to
`kAdapt` with a fixed-arity builtin could trip the JDT checks; 49a1dbeb1b already blocks over-application),
fd5c378f2a (Windows TEB only), 90e0d729f8/a905bbec03/51d117fbc0/03ac65ce51/23c6caade2 (other architectures),
fast-call deopt 268068728c/32a6c8d4eb/189386bca7 (exceptions thrown from fast API calls: 13.7 differs, and
Blink 116 never throws from a fast call). **None of these is exploited in the wild**, so
nothing has to be turned off from gin. The in-the-wild V8 bugs since 2025 are all covered: CVE-2025-5419 (7bc0a67ebf,
in 13.7), -6554 (22e9d9621d, .19), -10585 (ec6c184783), -13223 (4cf9311810), CVE-2026-3910 (Maglev untagged phis
off), -11645 (3c869652b0), -85046 (e0562d87ad: 13.7 does not inline `Array.prototype.sort`), -87491 (36079c3628,
already in `patches/v8`).

**Not needed on 13.7:** 8118921e3f (no `JS_DETACHED_TYPED_ARRAY_TYPE`), fba00590cb and ab2cad06c8
(`additive_safe_int_feedback` is off in 13.7), e0562d87ad (see above), f56988e020 (13.7's shuffle reducer has no
demanded-lanes halving), 59121a5f05 (no `sfis_without_scope_info_`), c5977fcc75 (13.7 already reads `next_` before
removing the node), 1a00890534 (no lightweight `Summarize`), 3ab87be544 (no embedded feedback), 1868e5fb96 and
32fd863235/bdded6d679 (fix regressions from later changes), e2ffaa3479/a638de4ac0/80c2fa2080/55496daf90 (features 13.7
does not have), 65acd1f043/562b9d1272 and the other ARM/32-bit merges, inspector-only merges (47a3dfaccd,
907d1fa76c, 3c3aab471d: DevTools), GC heuristics and build/test/infra merges. The FS.36/FS.37 "not in 13.5/13.6" list
was rechecked: still not in 13.7.

**Maglev (still off):** 74 originals not ported (the FS.37 debt list is unchanged; a54bf5cd45 is CVE-2026-3910, covered
by `maglev_untagged_phis` off).

**Risks:** b01d779c20/19d60f6362 (stale buffer when a shared Wasm memory is posted while it grows; 13.7 still uses
the old `WasmMemoryObject::New(buffer)` path, a smaller view only, not ported); the FS.37 left list (714b5478d3,
56c28da60f/327251377d, db1a465144, 28fc9a12ce, now with Wasm inlining and deopt on); FS.36 risks 17f229f3ea/
e1ac1f641a, 93fdd4a2bc, 3a6df68901 (JSPI is on for every context, so the feature key matters less); the sandbox
hardenings (cfaa590b51, 3c03b1d9e8, e9f61f1bbc, 58bdae122c, bb8724fd6c, 9c0c301876, dc31719c94, 493ea0b937,
d4374eaec8, 1a4a2b03b1, b5db50f99b), now more relevant with JSPI on.

Not compiled in the cloud: `d8` 13.7 and mjsunit by D8-LINUX (normal, `--always-osr`, `wasm/stack-switching*`,
`wasm/regress-flyweb-jspi-return.js`, `wasm/deopt/*` with and without `--no-wasm-deopt`, and
`--stress-wasm-stack-switching`).

---

# FlyWeb: own crash fix, Float16Array in Blink 128 (MOTOR-39, 30-10-2026; enters 2.5.0)

Not a V8 change, noted here because it comes from a V8 flag. Since 2.4.0, gin turns on `--js-float16array`; a
`Float16Array` passed to a Blink API (e.g. `crypto.getRandomValues(new Float16Array(4))`) reached the
`NOTREACHED_IN_MIGRATION()` in `ToDOMArrayBufferView`, which is fatal in release in 128 (`kNotReachedIsFatal`): any page
could crash its renderer (DoS only; no memory corruption found). Fix: brave-core `nube/float16-abv` f7a89181a (part of
Chromium 130: `DOMFloat16Array`, `kTypeFloat16`, `ABVTrait`, `ReadableByteStreamController`), merged into
`nube/motor-137` (d7ad12b4b). The other gin flags were checked for the same pattern (MOTOR-40, FM.52): no risk.
`--js-explicit-resource-management` adds no public V8 type (DisposableStack is internal; structured clone throws
`DataCloneError`, SuppressedError serializes as a plain `Error`; the use counters 164-166 hit the `default:` of
`use_counter_callback.cc`); `--js-regexp-escape` only adds a static function and is already shipping in 13.7.
Not yet tested in a renderer: `structuredClone(new DisposableStack())`, `postMessage(new SuppressedError(1, 2))`.

# FlyWeb: FS.37 (rule 17 of level 136), post-136 V8 fixes on 13.6.233.10

SEGURIDAD-PORTES-14, 30-10-2026 (brave-core `seg/fs37-v8` on `nube/motor-136` 1747f79f). Base: 13.6.233.10 + the 235
`patches/v8` of level 136 (all apply). Reviewed again every merge on the branch heads 13.6 (after .10) to 15.8 (672
merges, 346 originals), `git apply`-checked against 13.6 + `patches/v8`; the FS.36 verdicts "not in 13.5" and the risks
were re-read against 13.6. **Ported, 11 (cache epoch 25 -> 26):**

- **Clean:** 7e802b909a (574339635, `JSGetTemplateObject` is not `kNoWrite`), 74b6f1e095 (560121552, Promise.race
  catch prediction), 5472defe56 (511290038, `CodeEntry` refcount race), 848d7f4122 (436181695, `await using` in C-style
  for loops; **changes bytecode**), e16e6ceda4 (503869362, the 14.8 form of eb3fc08220: a shared Wasm module with other
  denormal flags is recompiled on import), 81ed440d87 (522126182, FastArray limit in `lower_limits_mode`).
- **By hand:** 7587a107c1 (577318603, normalize non-extensible root maps in MapUpdater; fuzz), d4dbd1dc45 (424905890,
  no code space compaction with stack; "not in 13.5" in FS.36), ebf970d8a3 (515431687, Sparkplug size estimate;
  13.6 has no `base::CheckedNumeric`, so 64-bit arithmetic saturated at `kMaxInt` and an OOM check in `AllocateBuffer`,
  which in 13.6 had no size check at all), 695bea76a6 (560406548, Wasm source map under
  `allocation_mutex_`), d87667efce (559893859, cyclic module SCC initialized before any module becomes `kLinked`; core
  only: `MaybeTransitionComponent`, `GetSharedFunctionInfo`, `Reset`, verifier; `CheckedCast` does not exist in 13.6, so
  a CHECK in `RunInitializationCode`). The first push (179e9dbd) did not compile on 13.6 (8118921e3f, b04613a419,
ebf970d8a3 as upstream); D8-LINUX caught it. One upstream test dropped (`fast-api-calls-nested.js`: needs `call_to_number`).

**Not needed on 13.6:** 8118921e3f (needs `JS_DETACHED_TYPED_ARRAY_TYPE` from `--track-array-buffer-views`, which
13.6 does not have: detaching does not change the map), b04613a419 (needs `IsEmptyNodeType`; still test-only, as in
FS.36), 9236a84b32 (`WellKnown_FastApi` has no `check_for_exception` in 13.6, single caller), e814d52038
(13.6 already installs the dispatch handle by offset), 4cf9311810 (already in `patches/v8`, with 9b5250b9), 7893ac23bc
(the counter overflow is 32-bit only; x64), c055ccbcde/faa4a23b32 (cppgc ordering on weak memory models; x86 is TSO),
3d3e6a10b5 and c2eab5ee18 (13.6 does not have the bug), 97e76199e8 (ICU 77 only). **Left (hardening or low value):**
714b5478d3 (CHECK in `FeedbackVector::SizeFor`, Torque-generated in 13.6), 56c28da60f/327251377d (no allocation in OOM
stack traces), db1a465144 (non-nestable Wasm compile tasks), c4a1766500 (code generator CHECKs; Wasm deopt is off),
28fc9a12ce (WKI inlining exceptions, large). **Still risks from FS.36:** 9d9ccafe3b, 17f229f3ea/e1ac1f641a, 93fdd4a2bc,
3a6df68901 and the sandbox hardenings (cfaa590b51, 3c03b1d9e8, e9f61f1bbc, 58bdae122c, bb8724fd6c, 9c0c301876,
dc31719c94, 493ea0b937, d4374eaec8). **Maglev debt (still off), for when it is turned on:** ffc18dfff9 (changes
bytecode), e321b042d4, 6c83fb0eda, 5c719bd690, 604e1bec59, d05f2fc478, bcefebe849, 4000d6244b, a2b0edcc8c; with
`maglev_untagged_phis` only: e91f547823, 473f721634, e9252d44a8.

Not compiled in the cloud (directive of 30-10): `d8` 13.6 and mjsunit by D8-LINUX (normal, `--always-osr`,
`maglev`/`compiler` with `--maglev --stress-maglev`).

---

# FlyWeb: FS.36 (rule 17 of level 135), post-135 V8 fixes on 13.5.212.10

SEGURIDAD-PORTES-13, 29-10-2026 (brave-core `seg/fs36-v8` on `nube/motor-135` ebd8c17f). Branch 13.5 has nothing after
.10 but a whitespace change (.11). Reviewed: every merge on the 13.6–15.8 branch heads (13.8 = M138-LTS, 14.4 = M144-LTS,
15.0 = M150-LTS; 690 merges, 340 originals), each `git apply`-checked and read against 13.5 + `patches/v8`. Main-only
fixes are out, except the two prerequisites below. **70 fixes ported** (one brave-core commit per area):

- **TurboFan/Turboshaft:** 8378f79d34 (413800519), 1926a0d990 (558734727), 036e5e8f69 (495273999), ec136c5038 (559780376), 057dcc408d (560536731,562243479), be842e713c (546670199), 0cc5dcf121 (522125255), 006d1038ec (430265109,419503126), a10d231ead (577327383), 07398289d9 (497404188), af9e5c36d8 (569659194), dd0f8f20b6 (560233248), a90e80ff48 (527385397).
- **Builtins, runtime, objects, API:** 50a6c0c69c (552342545), de11d56041 (532595489), 615d074ab2 (502830119), 6f81b563fa (545767601), 383120c3ac (535000102), e7f117bdb2 (473851441), 3d445698df (562038980), 5a4d7a78db (568894515), 26b9a1e79b (574351803), 9cfa2ca3fe (531319201,512450179), a9509c5e81 (487746373), 0197c35257 (436140742), 5d91cd2961 (513289241), d49d5148c9 (469878492), fbf1d9e1fd (554236352), ebf22f9a92 (429703123), e48ce362eb (428451956).
- **IC:** 62af07e961 (450328966), 7ce954c3ae (571853016), 243b68bea4 (566091009), 1ea0d1c531 (509312809).
- **Parser and interpreter:** 2a21c75603 (526380803), 58ab897331 (545412300), 9180d91eb6 (511228272), 4615af981a (563716534), 82455926cf (460166688), b371b4f8ba (449760249), 1f5fbf6824 (450618029), b80a7539b7 (536271629), d7d46a7be (421933369), 89ba284081 (506499280), b07860d015 (485267831), 119e64dc34 (490642836), c29f676270 (490642836), d643369e98 (568831100).
- **RegExp and JSON:** ddf1b5dac0 (451663011), ce4bc856e0 (486084137), 50eba5e6c2 (452296415).
- **Wasm and asm.js:** daf86cef6b (408253898), c0a41078e6 (485152421), 1eda9300e2 (433533359), c250ecfd8b (427918760), c82024befb (430960844), c3ea7757b1 (538378084), 11a31ce52c (574223268), a970eed899 (422313191), df3874776c (421403261), dec3cffe63 (487213150), 00250c2d2c (541448581,540430406), dec5f6bdb (490980546), d8801666fd (560536735).
- **Heap, cppgc, code cache:** 5a113ffdf2 (508082779), e19035b316 (575143870), 7fd662da8a (541837151), 81b2acf3bb (541837151), 7e9d59456d (425703809).
- **Maglev (still off):** dd7e9b5ef6 (550360762).

By hand (13.5 differs): af9e5c36d8 also gives the `CreateJSGeneratorObject` intrinsic a FrameState (`linkage.cc`, as
upstream since a1fa446ef); 89ba284081 needs d7d46a7be (main-only `kTooManyEvals`: without it the 20-bit eval index
wraps and the bytecode generator writes a ScopeInfo into another function's `Script::infos()` slot); d8801666fd needs
dec5f6bdb (main-only, `WasmLiftoffSetupFrame::CallingPC()`; its regression test segfaulted on 13.5); 0197c35257 only
its `CopyElementsFromTypedArray` part; 5d91cd2961 keeps the status check next to the new flag; 7e9d59456d only the
flag hash (13.5 has no `FlushDenormalsScope`); ddf1b5dac0 keeps upstream's symmetric bound; 4615af981a, c82024befb,
dec3cffe63, 7fd662da8a/81b2acf3bb, 26b9a1e79b, 7ce954c3ae, 243b68bea4, 1ea0d1c531, a9509c5e81, 50eba5e6c2, 3d445698df,
5a4d7a78db, e19035b316, 5a113ffdf2 (the old `ClearValueIfKeyIsDead` stays), d643369e98, 00250c2d2c (only the lookup) and
dd7e9b5ef6 rewritten for 13.5's code. Four upstream tests dropped (they need d8/runtime helpers 13.5 lacks).

**Maglev debt (still off):** dd7e9b5ef6 now needs its code (13.5 copies the inlinee's for-in state back; its test,
already here, failed with `--maglev`). b04613a419 still test-only (no empty node type in 13.5). The rest of the Maglev
merges fix code 13.5 does not have (KNA processor, range analysis, hole tracking, Turbolev, later reductions) or are
already in 13.5 (4940f770b4); ffc18dfff9 (unreachable catch blocks; changes bytecode) and e321b042d4 (retain constant
TypedArray buffers, defense in depth) are left for when Maglev is turned on. Untagged-phi fixes: not needed
(`maglev_untagged_phis` off).

**Not ported:** not in 13.5 (363347672a, c69bace374, fba00590cb, 56501aaabb, ddee520d8c, 8118921e3f, 7fd7eec11e,
55dcff77d1, a81b3eb9de, 95fa109f9b, 12cc665311/c30fe0dc44/f29abbb8e0, 6fa92847a9/71a8c6aed7, c2eab5ee18, 746dc18862,
fast-call deopt 268068728c/32a6c8d4eb/8a46942d6b, d4dbd1dc45, 3d3e6a10b5, c4a1766500, CVE-2026-85046's e0562d87ad);
already in 13.5 (279d280296) or in `patches/v8` (19c0bf473e, 04d57e1a86, 55cc1df038, bb38f8914d); ARM/32-bit only;
DevTools/inspector only (4ae4e70abd and the inspector merges). **Left as risks:** 9d9ccafe3b (code cache source hash
before the background merge), 17f229f3ea + e1ac1f641a (reparse of `Function()` top-level; needs `Script::CompilationKind`),
93fdd4a2bc and 3a6df68901 (Wasm async compile race, NativeModule cache key), and the sandbox/JSPI hardenings
(9c0c301876, dc31719c94, d4374eaec8, bb8724fd6c, 493ea0b937, 1a4a2b03b1, JSPI ones; JSPI is off in 13.5).

**Cache epoch 24.** Cloud `d8` 13.5 with all 239 `patches/v8` (Linux x64, `dcheck_always_on`, no Intl): mjsunit
7656/7657, with `--always-osr` 7656/7657 (both: the usual `maglev/extras-cped`), `maglev`+`stress_maglev` 15238/15238,
`maglev/*`+`compiler/*` with `--maglev --stress-maglev` (untagged phis off) 1288/1288. The upstream regression tests
of the ported fixes pass (four dropped, see above).

---




---

# FlyWeb: level 138 (FM.53), patches/v8 rebased from 13.7.152.17 to 13.8.258.30

MOTOR-42, 02-11-2026 (brave-core `nube/motor-138`). `v8re.sh 13.7.152.17 13.8.258.30` (three-way merge per file):
189 rebased cleanly; 23 dropped because the merge result equals 13.8 (the fix is upstream in 13.8, among them the 9
`src/objects/js-*.cc` Intl `ResolveLocale` patches, `wasm-gc-lowering.{h,cc}`, `asm-scanner.{h,cc}`, `preparser.cc`,
`source-position.h`, `mark-compact.cc`, `turboshaft/graph-builder.cc` and the arm64/loong64/ppc/riscv builtins); 4
regression tests dropped because 13.8 already has them (`intl/regress-412149700.js`, `regress-425583995.js`,
`regress-430344952.js`, `turboshaft/regress-419503126.js`). Cache epoch 29.

**Left for SEGURIDAD-PORTES (conflict: 13.8 rewrote the code; the patch is still the 13.7 one and does not apply):**
`src/builtins/builtins-wasm-gen.cc` (CVE-2026-87491, 36079c3628), `src/codegen/arm64/macro-assembler-arm64.h` (13.8 has
a `(count + 1)` veneer margin: probably the same fix), `src/debug/liveedit.cc` (13.8 has `Run(literals, eval_calls)`;
check the stack-overflow handling), `src/ic/ic.cc`, `src/json/json-parser.cc` (13.8 has the `FastIterableState` fast
path; the patch replaced it with the plain loop), `src/maglev/maglev-graph-builder.cc` (a068030f51, 811ebc89d5; Maglev
off) and `src/regexp/regexp-compiler.h` (13.8 has `FlushMode` and `action_`; the patch adds `kCPOffsetSlack`).
Resolved files of the merge (with conflict markers) were in the MOTOR-42 container only; rerun `v8re.sh` to get them.

---

# FlyWeb: FS.39 (level 138, SEGURIDAD-PORTES-16), post-138 V8 fixes on 13.8.258.30

SEGURIDAD-PORTES-16, 02-11-2026 (brave-core `seg/fs39-v8` on `nube/motor-138` ae7e11c1). Base: 13.8.258.30 + the
`patches/v8` of level 138 (225): 218 applied, the 7 left as the 13.7 version did not. Branch 13.8 (M138-LTS) ends at
13.8.258.54; every merge .31-.54 was checked against 13.8.258.30 + `patches/v8`. **After FS.39 all 239 patches apply on
a clean 13.8.258.30** (`git apply` in alphabetical order, the `v8-d8.sh` method). Cache epoch 29 -> 30 (no bytecode
change). Not compiled in the cloud.

**The seven 13.7 patches, redone on 13.8 (same intent):**

- `src/builtins/builtins-wasm-gen.cc` (CVE-2026-87491, 36079c3628, crbug 543557673): the CSA `WasmGetOwnProperty` is
  unchanged, placed before 13.8's new `WasmConstructorWrapper` (the `builtins-definitions.h` and `wasm.tq` halves
  already applied).
- `src/debug/liveedit.cc` (b07860d015, crbug 485267831, AST visitors and stack overflow): the upstream hunk applies
  as is on 13.8's `Run(literals, eval_calls)`; the reindexer, traversal visitor and parser halves were already in
  `patches/v8`.
- `src/ic/ic.cc` (access checks and elements in the load/store IC handlers): identical changed lines; the indexed
  interceptor block that moves after the access-check bailout no longer matched 13.8's `LoadElementHandler`
  signature (extra `maybe_transition_target`), so the old block was removed by hand.
- `src/json/json-parser.cc`: replaced by the 13.8 LTS merge 472c23c5db (50eba5e6c2, crbug 452296415, early return
  when `Expect()` fails) as is; 13.8 keeps its `FastIterableState` fast path (the 13.7 patch had no such path). The
  `json-parser.h` half was already in `patches/v8`.
- `src/maglev/maglev-graph-builder.cc` (a068030f51 crbug 495751197, 811ebc89d5 crbug 523884658, the
  `DefineNamedOwnPropertyInLiteral` store-to-constant deopt and the inlined `for-in` map check): same hunks; the
  `SourcePosition::MaxInliningId()` inlining limit is dropped because 13.8 already has it.
- `src/regexp/regexp-compiler.h`: `Trace::kCPOffsetSlack` added next to 13.8's `Flush(..., FlushMode)` (the
  `regexp-compiler.cc` half applied).
- **Dropped:** `src/codegen/arm64/macro-assembler-arm64.h`: 13.8's `InstructionAccurateScope` already has the change
  (mandatory count, `DCHECK_GT`, unconditional bind) plus a `(count + 1)` veneer margin. ARM64 only.

**Checked, nothing to do:** LTS .52 e0a04a9af6 (a9509c5e81, crbug 487746373, RAB/GSAB `Object.keys` on a grown typed
array) is in `src-objects-elements.cc.patch`: every hunk of the merge is there, the only differences are
`size_t initial_list_length` (upstream `uint32_t`) and no `static_cast` on `NumberOfElementsImpl` (it returns
`uint32_t` in 13.8); the patch also carries 0197c35257 (typed array copy with a single elements-kind read).
ea2f03dfff (crbug 574660146, Turboshaft JS frames bounded to 4 KB against stack clash) was already in
`src-compiler-turboshaft-pipelines.cc.patch` and `test-mjsunit-turboshaft-regress-574660146.js.patch` (same code and
test); its Maglev half is only a comment, and 13.8's Maglev already has the 4 KB bailout.

**Ported, 5:**

- **.33 d9453204c3** (7e9d59456d, crbug 425703809): the `compiler.cc` half, clean: background code cache
  deserialization and merge run under the isolate's `FlushDenormalsScope` (the `flags.cc` half, FPU state in the flag
  hash, was already in).
- **.46 f29abbb8e0** (LTS only, crbug 469143679): clean on top of .38: the JSON parser re-checks the descriptor index
  against a descriptor array a GC may have shrunk.
- **137e7f93d7** (crbug 574038247, by hand): star-exported bindings are cached in `Module::exports()` only while the
  module is linking (`status() <= kLinking`), so a linked module's table, indexed by the LoadIC handlers of its
  namespace, is never rehashed (e.g. by a later cyclic dynamic import that fails to link). 13.8 has no deferred
  module namespace, so `ExportsFinalized()` is `IsJSModuleNamespace(module_namespace())`; the `exports` setter is
  Torque-generated, so upstream's `CHECK(!ExportsFinalized())` in it became a `CHECK` in the only writer that runs
  after linking; the factory reordering (needed only by that setter CHECK) is not ported. Test: upstream's
  `--bundle` test (13.8's d8 has no `--bundle`) split into `regress/regress-574038247.mjs` and eleven
  `modules-skip-regress-574038247-*.mjs` resources, like FS.36's `regress-559893859`.
- **e48d942f29** (crbug 577627207, clean): `UnwindAndFindHandler` skips the `DeoptimizationEntry_LazyAfterFastCall`
  handler lookup for exceptions JavaScript cannot catch (a termination during a fast API call that lazily deopts its
  caller was swallowed by the caller's try/catch). With `regress-577627207.js`.
- **85adfcb327** (crbug 578688670, clean): `PromiseAnyRejectElementClosure` keeps its already-called state in the
  errors array (`errors[index] != PromiseHole`, remaining count 0) instead of replacing the closure's context, which
  optimized callers constant-fold; it also CHECKs the value is not `PromiseHole` and the count stays >= 0. With
  `compiler/regress-578688670.js`.

**Not ported:** .48 082a248a66 and .50 e9bb0688e0 (crbug 483853098, inspector: DevTools only, and .50 adds API to
`include/v8-inspector.h`); .35/.54 (ARM64), .43 (32-bit), .39/.44 (rename, infra); 0a60c4aa30 (Maglev prewalk) and
7fd7eec11e (`SetPrototypeProperties`, not in 13.8). **Risks unchanged:** b01d779c20/19d60f6362 (13.8 has the same
old `WasmMemoryObject::New(buffer)` path) and 28fc9a12ce (same `kInlinedTailCall` mode, Wasm inlining on); the rest of
the FS.38 risk list.

To check (D8-LINUX): `d8` 13.8 and mjsunit, especially `regress/regress-574038247.mjs`, `regress/regress-577627207.js`,
`compiler/regress-578688670.js`, `turboshaft/regress-574660146.js`, `json*`, `modules-*`, `es6/promise-any*` and
`wasm/*`.

# MITRE ATT&CK auto-mapping

MalEmu ships a data-driven mapping table at
[`MalEmu/data/attack_map.json`](../MalEmu/data/attack_map.json) that the runtime
`AttackDetector` (see [`MalEmu/src/engine/attack_detector.h`](../MalEmu/src/engine/attack_detector.h))
consumes to fire ATT&CK techniques from `ApiCall` and `StringDetected` events.

The mapping is intentionally **declarative**: adding a new technique requires
editing JSON, not C++. The detector re-parses the file at startup, and the CI
pipeline runs `jq .` over it so a missing comma fails fast.

## File layout

```jsonc
{
  "version": "v15.1",          // ATT&CK enterprise version this catalog targets
  "max_gap_calls": 50,          // global default for sequence matching (see below)
  "mappings": [
    {
      "id":   "T1055",          // ATT&CK technique ID (sub-technique IDs allowed, e.g. T1547.001)
      "name": "Process Injection",
      "indicators": [ /* one or more indicator objects -- see next section */ ]
    }
  ]
}
```

A technique fires when **any** of its indicators matches. Each fire is deduped
by `(technique_id, address)` so the same callsite cannot inflate the score.

## Indicator kinds

The detector understands four indicator kinds today.

### `api_call` -- single API name

Fires the technique on the first `ApiCall` event whose API name matches.

```json
{ "kind": "api_call", "name": "IsDebuggerPresent" }
```

### `api_sequence` -- ordered chain of API names

Fires the technique once the listed APIs are observed **in order** within
`max_gap_calls` of each other (counted as the number of intervening
`ApiCall` events). Unrelated calls between sequence elements do not reset
the matcher; only exceeding the gap budget does.

```json
{ "kind": "api_sequence", "calls": ["VirtualAllocEx", "WriteProcessMemory", "CreateRemoteThread"] }
```

The address recorded for the fire is the address of the **last** API in the
sequence. This matches what an analyst expects to see in evidence ("the
`CreateRemoteThread` call at 0x401234 closed the injection chain").

### `ioc` -- runtime IOC type label

Fires the technique on the first `StringDetected` event whose IOC label
matches. The labels come from
[`MalEmu/src/ioc_extractor.cpp`](../MalEmu/src/ioc_extractor.cpp) (see the
`Match::label()` table). Today the supported labels are:

- `URL`
- `IPv4`
- `IPv6`
- `Domain`
- `Email`
- `File Path`
- `UNC Path`
- `Registry`
- `BTC Address`
- `ETH Address`
- `Monero Address`
- `Solana Address`
- `PowerShell -Enc`
- `Mutex`

```json
{ "kind": "ioc", "ioc_type": "PowerShell -Enc" }
```

### `registry_write` -- regex against registry-write API arguments

Fires the technique on a `RegSetValueExA/W`, `RegSetValueA/W`, `RegCreateKeyA/W`,
or `RegCreateKeyExA/W` event whose formatter output (the `text` field of the
`ApiCall` event) matches the supplied regex. The regex is C++ `std::regex`
ECMAScript syntax, evaluated case-insensitively.

```json
{ "kind": "registry_write",
  "key_regex": "Software\\\\Microsoft\\\\Windows\\\\CurrentVersion\\\\Run" }
```

JSON requires double-escaping of the backslash, so a literal Windows registry
path component reads `\\\\` in the file.

## Adding a new technique

1. Edit `MalEmu/data/attack_map.json`.
2. Add an entry under `mappings` with a unique `id`. Sub-technique IDs are
   allowed (`T1547.001`).
3. Validate locally with one of:
   - `jq . MalEmu/data/attack_map.json` (preferred; matches CI)
   - `Get-Content MalEmu/data/attack_map.json -Raw | ConvertFrom-Json` (PowerShell)
4. Add a unit test under `tests/attack_detector_test.cpp` that synthesizes an
   `EngineEvent` stream which fires your new technique. The pattern is one
   `TEST_F` per indicator kind.
5. Re-run both presets:
   - `cmake --build --preset windows-x86-release`
   - `cmake --build --preset windows-x64-release`
   - `ctest --preset windows-x86-release`
   - `ctest --preset windows-x64-release`

## Navigator export

The GUI's "Save Navigator layer..." button serializes
`engine.attack().snapshot()` into a Navigator-compatible layer JSON via
[`navigator_export.cpp`](../MalEmu/src/engine/navigator_export.cpp). The output
embeds the same `version` field from the source map and matches the Navigator
layer schema v4.5 (Navigator v5, ATT&CK v15). Open the resulting `*.layer.json`
in a fresh Navigator tab via *Open Existing Layer -> Upload from local*.

The layer also carries a `_malemu` provenance block (Navigator's strict
schema validator ignores underscored keys but Navigator preserves them on
round-trip):

```jsonc
{
  "_malemu": {
    "generator":      "MalEmu",
    "created_by":     "Mohammed AbuHassan",                  // sourced from MalEmu/src/branding.h
    "author_url":     "https://github.com/0xMohammedHassan",
    "generated_at":   "2026-04-26T19:05:12Z",
    "sample_label":   "sample.exe",                          // basename only -- no host paths leak
    "attack_version": "v15.1",
    "total_hits":     5
  }
}
```

## Known limitations (v0.5.0)

- Sequence matching is **global-ordered**, not per-thread or per-callsite. A
  multi-threaded sample that interleaves two unrelated sequences may produce
  a false positive. Tracked for PR6.
- Address dedupe uses the **return address of the last API in the sequence**;
  techniques fired by `ioc` or `registry_write` indicators dedupe by the
  scanner's reported address (often the stack pointer at scan time).
- The mapping catalog only ships 10 techniques today. Extending it is the
  primary intended after-shipping contribution path; see the "Adding a new
  technique" section above.

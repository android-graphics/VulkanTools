# Perfetto SDK

The files `perfetto.cc` and `perfetto.h` in this directory are the **Amalgamated Perfetto SDK**.

- **Revision**: `9dcd8e5cef08` (includes upstream PRs #9042 and #9043)
- **Source**: Generated from `google/perfetto` via `tools/gen_amalgamated`
- **Files**: Amalgamated `perfetto.cc` and `perfetto.h`.

## Updating
The `VK_LAYER_GOOGLE_DeviceMemoryReport` layer writes the `VulkanMemoryEvent` fields `tid`,
`offset`, `memory_property_flags` and `usage_flags`, which were added after Perfetto v59.1. Do not
replace these files with a release older than v60.

To regenerate them from a Perfetto checkout at the revision you want:
```
python3 tools/gen_amalgamated --output <VulkanTools>/layersvt/perfetto/perfetto
```
`gen_amalgamated` also writes `perfetto_c.cc` and `perfetto_c.h`; delete those, as only the C++ SDK
is used here.

Once a Perfetto release of v60 or later is available, the files can instead be taken from its release
zip (`sdk/perfetto.cc` and `sdk/perfetto.h`, e.g. with `update_perfetto_sdk.py`).

After updating, update the revision above.

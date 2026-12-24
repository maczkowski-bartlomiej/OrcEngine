# Standards review: deferred-layer-switch

## Must fix

None.

## Fix now

1. **Possible Duplicated Code: the three smoke layer names are written in three files.** `TestProject/source/Menu.cpp:22`, `TestProject/source/LayerSwitchCheck.cpp:8-10`, `TestProject/source/DemoUtilities.cpp:35`.
   ```cpp
   for (const char* name : {"LayerSwitchA", "LayerSwitchB", "LayerSwitchC"})
   constexpr std::string_view A = "LayerSwitchA";   // and B, C
   layerContext.gameLayerManager.requestActiveLayer("LayerSwitchA");
   ```
   Cost: the copies must change together. Renaming or adding a smoke layer takes edits in three files, and a missed one shows only when the Smoke Test aborts at run time. Fix: declare the names once in `TestProject/include/LayerSwitchCheck.hpp` and use them at all three places. Behaviour stays the same.

## Backlog

None.

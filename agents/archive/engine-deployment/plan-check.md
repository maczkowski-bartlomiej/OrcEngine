findings

| Spec item | Task · test |
| :--- | :--- |
| Subfolder via `add_subdirectory`, no install rules; trial not committed | 07 · gameWithScriptsAndAssets |
| Demo on only at top level; C++20 passed to the game | 07 · demoIsOffInAGame, gameGetsCpp20 |
| README: vcpkg reads only the game's `vcpkg.json`; list packages or point to the engine's (spec 23) | MISSING (07 Done when checks only names used in the trial and `never saves`) |
| No 10.x pack stops: folder, versions found, what to install | 03 · noTenStops, noPackStops |
| Highest 10.x wins (10.0.16 over 10.0.9); old build folder leaves 11.0.1 | 03 · highestTenWins, oldCacheMoves |
| `dotnet` folders listed once; packs from the found `dotnet`; Rider, CLion stay | 03 · Done when, highestTenWins |
| Always deployed: shaders, FMOD, `nethost.dll`, SDK; optional scripts, assets | 07 · gameWithoutOptions, gameWithScriptsAndAssets |
| RPATH `$ORIGIN` on Linux (checked by reading) | 04 · Done when |
| Deploys on every build | 04 · shaderEditIsDeployed; 07 · assetEditIsDeployed |
| Deleted and renamed files go from `assets/`, `shaders/` | 04 · mirrorFollowsSource, staleFilesAreGone |
| A game never saves there; its shaders live under `assets/` | 04 · Done when; 07 · Done when |
| `shadersPath` empty by default; set and missing is fatal | 06 · emptyShadersPathLoadsNothing, missingShaderManifestIsFatal |
| Layers get `shaderResources` | 06 · Done when; 07 · layerContextHasShaders |
| Three new files, `EXPECTED` entry, one shader loaded, nothing draws | 06 · Smoke Test entry, Done when |
| New shader is for a mesh with a position and a color (decisions 50) | MISSING (nothing draws with it; no Done when names the two attributes) |
| `Config` loses four fields; const `getLayerContext` goes | 06 · Done when |
| `Logger`: handler and `flush` go, `logImpl` private | 01 · Done when |
| `Random`: functions stay, created on first call | no test by decision (01 · Done when, verify) |
| `ORC_RELEASE`, `ORC_DEBUG_ASSERTS`, CMake platform macros go | 02 · Done when, releaseBuildCompiles, startLogIsUnchanged |
| Vector aliases stay; rule in `CODING_STANDARDS.md` | 02 · Done when |
| `imgui` `PUBLIC`, FMOD `PRIVATE` | 05 · Done when, fmodIsPrivate; 07 · engineLinksImguiPublicly |
| `FindFMOD.cmake` 32-bit and repeats go; one hidden preset base | 05 · Done when, presetsConfigure |
| MSVC only on Windows; vcpkg fallback stays | 05 · Done when (no `MinGW`); fallback kept, no test |
| Backlog files get the new path and line; comment on two deployed targets | 04 · Done when; 06 · Done when |

Contradictions (checks 2 and 3): none.

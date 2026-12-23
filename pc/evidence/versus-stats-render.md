# FStats::Render in Steam 252084 Versus

The editor identifies the statistics display as `FStats::Render`. In the retail image, `FPlayerSceneNode::Render` calls it near the end of the viewport pass. Its frame, renderer, actor and network pages use 308 distinct UTF-16 display literals. The counters they read correspond to the stat indices initialized by `FEngineStats::Init`.

The entry is at file offset `0xce3f0` and its return ends at `0xdc265` (exclusive). The five intervals in the function map contain 53,659 bytes. Rebuilding the function also reproduces every interval between them. The public receipt compares all 56,949 consecutive bytes, with SHA-256 `66de3b5cec4ca115ac1ceab86ccf18f43245ad76288195d8553fbddbd7534e5d`. Only the renderer receives credit from this receipt.

The recorded x86 compiler is Microsoft C/C++ 13.00.9466 with `/O2 /Gy /GX /GL /GF-`. The link includes the player-scene caller, the engine-stat initializer, the string and canvas operations, counter smoothing and the writable globals. Each translation unit has its own compile command in the manifest.

The [Versus Rich header](versus-vc70-switches.md) identifies VC7.0 build 9466 as the only compiler build represented by link-time code generation objects. A control build using the same VC7.0 toolset without `/GL` for the renderer changed its entry sequence and register allocation. VC7.1 13.10.3052 with the equivalent optimization settings and its own headers also changed the entry sequence.

With VC7.0 `/GL`, `/GX` reproduces the renderer's C++ exception frame and all 250 cleanup states. Removing `/GX` or replacing it with `/EHa` changes the emitted code. The retail renderer references 308 separate writable UTF-16 literals, all verified against the rebuild. Enabling `/GF` changes their storage and fails verification. The evidence records the effective no-pooling setting as `/GF-`.

Both `/O2` and `/Ox` reproduce all 56,949 bytes, all 250 cleanup states and the five globals. `/O1` and `/Od` fail. The evidence records `/GL`, `/GX` and `/GF-`. The full original command line, including the choice between `/O2` and `/Ox`, remains undetermined.

The regular build verifies the renderer. A second check follows its installed exception handler in both images, compares all 250 unwind transitions and their calls to `FString::~FString`, and checks the initial contents of five writable globals. Run both from the repository root with the installed Steam folder and the recorded compiler.

```powershell
python pc/verify_build.py $SteamRoot --cl $Cl --source src/versus/engine/stats_render.cpp
python pc/evidence/versus_stats_render_eh.py $SteamRoot --cl $Cl
```

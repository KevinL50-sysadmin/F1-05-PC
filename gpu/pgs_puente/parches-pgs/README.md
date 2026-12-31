# paraLLEl-GS patches

Patches applied on top of the pinned paraLLEl-GS commit (`cc6184a`, cloned into `third_party/parallel-gs`).
`scripts/obtener-parallel-gs.ps1` applies every `*.patch` here in name order (`git apply`); patches that are
already applied are skipped, and the clone is never reset or checked out. They are the same patches as the F1 06
recompilation, which wrote them; F1 05 uses them unchanged.

- `0001-salida-4x.patch`: adds `VSyncInfo::full_resolution_scanout` (default off, so the output is unchanged).
  With `high_resolution_scanout` and ordered 16x super-sampling it scans out the whole 4x4 sample grid (4x per
  axis, one exact sample per output pixel) instead of 2x. `ScanoutResult::scale_log2` reports the scale (0, 1 or 2).
  Field-aware rendering stays 2x only. The patch includes the regenerated `gs/shaders/slangmosh.hpp`, so no shader
  tool is needed to apply it. The game uses it for RESOLUTION 4X (`alta_resolucion = 2`), which raises
  supersampling to X16.

## License

These patches modify paraLLEl-GS, so they are under its license: GNU LGPL 3.0 or later (`COPYING.LGPLv3` in its
source tree). `pgs_puente.dll` is built from the pinned commit plus these patches; see `../LICENSE.txt`.
`scripts/empaquetar.ps1` ships this folder inside `licenses/fuente/pgs_puente.zip` with the paraLLEl-GS source.

## Regenerating a patch

After editing the shaders under `third_party/parallel-gs/gs/shaders`, rebuild `slangmosh.hpp` from
`third_party/parallel-gs/gs` with Granite's `slangmosh` tool (the `slangmosh` target of a build configured on
`third_party/parallel-gs`):

```
slangmosh --namespace ParallelGS shaders/slangmosh.json --output shaders/slangmosh.hpp --output-interface shaders/slangmosh_iface.hpp -O --strip
```

Then save the patch with `git -C third_party/parallel-gs diff -- gs/ > gpu/pgs_puente/parches-pgs/<name>.patch`
(keep the default `core.autocrlf`; forcing it off produces whole-file diffs).

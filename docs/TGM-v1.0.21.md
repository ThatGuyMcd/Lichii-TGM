# Lichii-tgm-v1.0.21

I've brought across fixes for Ocarina's upscaling fallback, Vulkan mesh
rendering and texture uploads. I've kept Forest Lantern, Horizon Couch
Mode, our settings and save locations intact.

- I've made Ocarina's No sharpening option stay useful if FSR repeatedly
  turns down the scene's depth buffer before its first successful frame.
  The emulator retries FSR periodically. This brings across the retry
  behaviour from Lichii, adapted to our existing fallback. Thanks to
  Zortos and capy-ai[bot]. [Lichii #2813](https://github.com/zortos293/Lichii/pull/2813)
- I've fixed the Vulkan mesh fallback's task lookup for large draws so it
  can find the last task that produced geometry. Thanks to Zortos and
  the original reporter. [Lichii #2819](https://github.com/zortos293/Lichii/issues/2819) ·
  [Lichii #2820](https://github.com/zortos293/Lichii/pull/2820)
- I've made the Vulkan mesh fallback clip points, lines and triangles
  whose vertex indices fall outside the mesh. Thanks to Zortos and the
  original reporter. [Lichii #2825](https://github.com/zortos293/Lichii/issues/2825) ·
  [Lichii #2826](https://github.com/zortos293/Lichii/pull/2826)
- I've made Vulkan FSR 1 sample at the edges of the image, which keeps
  the upscaling and sharpening passes from sampling outside the frame.
  Thanks to kraibse, Zortos and capy-ai[bot].
  [Lichii #2822](https://github.com/zortos293/Lichii/pull/2822)
- I've made regularly changing shader uniforms upload directly where
  possible, and removed duplicate register checks when sending batches
  of constant-buffer words. Thanks to Zortos, skolvolt, Damfortx and capy-ai[bot].
  [Lichii #2883](https://github.com/zortos293/Lichii/pull/2883) ·
  [Lichii #2886](https://github.com/zortos293/Lichii/pull/2886)
- I've made sparse texture uploads keep their pending changes when
  allocation temporarily fails. A successful reload now clears the
  pending upload so a later read keeps the GPU's newer data. Thanks to
  Zortos and capy-ai[bot].
  [Lichii #2891](https://github.com/zortos293/Lichii/pull/2891) ·
  [Lichii #2893](https://github.com/zortos293/Lichii/pull/2893)

Frame generation is off by default. Existing per-game choices still apply.
Both downloads come from the same source commit.

Shader precompile system by Frizti (Fritchii). Shader precompile recipe by Frizti
(Fritchii), included with redistribution permission and its original notice.

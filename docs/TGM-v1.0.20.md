# Lichii-tgm-v1.0.20

I've brought across fixes for Vulkan rendering, graphics synchronisation and
audio. I've kept Forest Lantern, Horizon Couch Mode, our settings and save
locations intact.

- I've fixed a Vulkan vertex input update that could reuse the previous stride
  when a game changed how it laid out its vertices. Thanks to airgapkiddie.
  [Lichii #2754](https://github.com/zortos293/Lichii/pull/2754)
- I've made the Vulkan mesh fallback stop at its task arena capacity, so a
  large dispatch can't wrap the counter and reuse occupied space. Thanks to
  Zortos and capy-ai[bot].
  [Lichii #2777](https://github.com/zortos293/Lichii/pull/2777)
- I've made screenshot and frame-dump copies keep their Vulkan resources alive
  if adding another readback fails. Thanks to Zortos and capy-ai[bot].
  [Lichii #2733](https://github.com/zortos293/Lichii/pull/2733)
- I've made the Vulkan buffer cache keep its existing aliases and in-flight
  copy sources if it runs out of space while retiring them. Thanks to
  GoatTech-42 for the upstream ownership fix.
  [Lichii #2759](https://github.com/zortos293/Lichii/pull/2759) ·
  [Lichii #2765](https://github.com/zortos293/Lichii/pull/2765)
- I've fixed two timing cases where a forced GPU wait could return before its
  work finished, or an old syncpoint could signal a slot after it was reused.
  Thanks to CletusYetus, fefw-contrib and RomainROCH.
  [Lichii #2818](https://github.com/zortos293/Lichii/pull/2818) ·
  [Lichii #2746](https://github.com/zortos293/Lichii/pull/2746)
- I've corrected audio resampling and how the emulator reads limiter and
  circular-buffer commands. Thanks to kraibse, Zortos and capy-ai[bot].
  [Lichii #2766](https://github.com/zortos293/Lichii/pull/2766)

Frame generation is off by default. Existing per-game choices still apply.
Both downloads come from the same source commit.

Shader precompile system by Frizti (Fritchii). Shader precompile recipe by Frizti
(Fritchii), included with redistribution permission and its original notice.

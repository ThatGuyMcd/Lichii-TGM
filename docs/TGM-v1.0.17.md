# Lichii-tgm-v1.0.17

I've brought across fixes for presentation, controller vibration and the
data settings. I've kept Forest Lantern, Horizon Couch Mode, our settings
and save locations intact.

- I've made the native present queue return an error cleanly if it
  cannot allocate a new release, without leaving a gap in the fence
  sequence. Thanks to RomainROCH.
  [Lichii #2646](https://github.com/zortos293/Lichii/pull/2646)
- I've made timing events cancel cleanly even when there isn't memory
  available for the usual cancellation list. Thanks to RomainROCH.
  [Lichii #2648](https://github.com/zortos293/Lichii/pull/2648)
- I've corrected the alignment returned for qualifying RGB10A2 native
  windows, including the HDR window path used during Star Fox boot.
  Thanks to Amir Tarbiyat.
  [Image layout change from Lichii #2676](https://github.com/zortos293/Lichii/pull/2676)
- I've fixed N64 vibration requests so the emulated controller receives
  both start and stop. Thanks to GoatTech-42.
  [Lichii #2683](https://github.com/zortos293/Lichii/pull/2683)
- I've stopped the data settings from throwing an error while measuring
  files that disappear or become inaccessible. Thanks to GoatTech-42.
  [Lichii #2700](https://github.com/zortos293/Lichii/pull/2700)

Frame generation is off by default. Existing per-game choices still apply.
Both downloads come from the same source commit.

Shader precompile system by Frizti (Fritchii). Shader precompile recipe by Frizti
(Fritchii), included with redistribution permission and its original notice.

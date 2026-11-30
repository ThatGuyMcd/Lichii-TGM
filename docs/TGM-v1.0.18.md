# Lichii-tgm-v1.0.18

I've brought across another set of rendering and file-handling fixes.
I've kept Forest Lantern, Horizon Couch Mode, our settings and save
locations intact.

- I've made Ocarina's upscaler keep its image history through ordinary
  camera movement using the camera from the frame it saved. It still
  resets on cuts, frame gaps and invalid reprojection. Thanks to Zortos.
  [Lichii #2715](https://github.com/zortos293/Lichii/pull/2715)
- I've corrected where native shader capture stops when it sees the
  predicated relative NOINC instruction on the Yoshi path. Thanks to
  Zortos, capy-ai[bot], Rhys Denno and MythosOfs.
  [Lichii #2650](https://github.com/zortos293/Lichii/pull/2650)
- I've made legacy compute dispatch reject a failed shader capture
  cleanly so it can handle the next dispatch. Thanks to Zortos.
  [Lichii #2722](https://github.com/zortos293/Lichii/pull/2722)
- I've made the file service return an error to the game if the
  backing file only writes part of a request or cannot change its
  size. Thanks to DuskDarf1.
  [File service change from Lichii #2716](https://github.com/zortos293/Lichii/pull/2716)

Frame generation is off by default. Existing per-game choices still apply.
Both downloads come from the same source commit.

Shader precompile system by Frizti (Fritchii). Shader precompile recipe by Frizti
(Fritchii), included with redistribution permission and its original notice.

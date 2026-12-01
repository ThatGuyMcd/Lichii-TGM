# Lichii-tgm-v1.0.19

I've brought across fixes for render targets, Vulkan pipeline builds and the
game library. I've kept Forest Lantern, Horizon Couch Mode, our settings and
save locations intact.

- I've made clears keep any texture data they won't replace, including
  neighbouring attachments, untouched channels and layers. Thanks to
  Daniel Jesús Martín Flores. [Lichii #2719](https://github.com/zortos293/Lichii/pull/2719)
- I've made Vulkan leave blending off for integer targets and refresh the
  enable flags when an attachment switches between integer and non-integer
  formats. Thanks to Zortos and capy-ai[bot].
  [Lichii #2738](https://github.com/zortos293/Lichii/pull/2738) ·
  [Lichii #2742](https://github.com/zortos293/Lichii/pull/2742)
- I've made Vulkan mark an image ready only after recording the command that
  establishes its layout. Thanks to Daniel Jesús Martín Flores.
  [Image-recording change from Lichii #2321](https://github.com/zortos293/Lichii/pull/2321)
- I've made optional shader-pool reuse and pipeline diagnostics recover from
  allocation failure without aborting the build. Thanks to Zortos and
  capy-ai[bot]. [Lichii #2730](https://github.com/zortos293/Lichii/pull/2730) ·
  [Lichii #2732](https://github.com/zortos293/Lichii/pull/2732)
- I've added the destination-register check for native Ampere surface loads,
  so a load that would overwrite reserved registers uses the existing fallback.
  Thanks to Zortos. [Register check from Lichii #2651](https://github.com/zortos293/Lichii/pull/2651)
- I've made the installed-game scan keep whichever parts of a game's name and
  icon metadata are available. Thanks to GoatTech-42.
  [Lichii #2711](https://github.com/zortos293/Lichii/pull/2711)

Frame generation is off by default. Existing per-game choices still apply.
Both downloads come from the same source commit.

Shader precompile system by Frizti (Fritchii). Shader precompile recipe by Frizti
(Fritchii), included with redistribution permission and its original notice.

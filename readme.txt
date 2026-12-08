1. LICENSE for SOURCE CODE
2. INTRODUCTION and OVERVIEW
3. CODE STRUCTURE
4. CODE STYLE
5. OBSERVATIONS ABOUT THE IMPLEMENTATION
6. RUNNING THE EXECUTABLE


===========================================
1. LICENSE

The files in the list immediately below are in the public domain (I am
the sole author of the files, and I am disclaiming copyright over the
files):

   *.c
   *.h EXCEPT glext.h
   glsl/*.txt
   frag_prog/*.txt

glext.h is under the SGI free software license B.

tex/earth*.jpg, tex/jupiter*.jpg, and tex/mars*.jpg are imagery from
NASA, and subject to standard NASA copyright or whatever it is the
federal government does with their imagery these day.

tex/skyrender*.jpg are free images available from turbosquid.com:
   http://www.turbosquid.com/FullPreview/Index.cfm/ID/348560
These images are copyright the author, but included here under the
"free to use and modify" license shown there.

Unless they contain information to the contrary, files not listed
above are copyright 2008 Sean Barrett, in particular the talk itself
and the slides. (Although I may have forgotten to name something that
I meant to be PD, so feel free to ask.)



===========================================
2. INTRODUCTION and OVERVIEW

Slides in text file:
    data/talk.txt

Earlier draft of slides, more readable without the talk:
    data/old_talk.txt

Executable (you really shouldn't be messing with this):
    svt.exe
    (see section 6 for controls)

This was a research codebase. The code may not run on
many pieces of hardware, simply because it doesn't test
things correctly at startup and makes wrong assumptions.
This is not a problem with the technique, just the code.
(The hardware it has been tested on are: GF 8600, GF 7300,
and the Intel Media Graphics Accelerator 950.)

There are four possible shader setups:
crappy asm, regular asm, GLSL, and GLSL with gradients.

CRAPPY LAPTOP MODE

If GLSL isn't available, the program sets the flag
"opt_shader", and has one pixel shading path. It uses
a simplified assembly shader without normal maps.
If opt_shader is true it also triggers a number of other
simplifications and speed-ups, including a lower-resolution
virtual texture for the terrain, no normal-map generation,
etc.

REGULAR MODE

If GLSL is available, the program runs in two possible
modes (on a keyboard toggle): either using GLSL or
using ARB_fragment_program assembly. The two have been
designed to produce as similar results as possible by
default.

The fourth rendering path is the GLSL path if the
GL_EXT_gpu_shader4 extension is available; this enables
explicit gradient calculation and sampling with
explicit gradients. The implementation lies entirely
inside glsl/virt_tex.txt, which abstracts the mapping
from virtual to physical to work either way. (There
is no way to switch between them at run-time.)

===========================================
3. CODE STRUCTURE

glsl/*          GLSL (high-level) shaders
frag_prog/*     GL_fragment_program (low-level) shaders

demo.c -- the main codebase
  * main loop, keyboard interface
  * procedural generators - terrain, slides
  * page readback, high-level processing
svt_vtex.c        -- page table management
svt_phystex.c     -- trivial, physical-texture allocation/filtering
svt_sparsetex.c   -- sparse downloading (for page table)
pgen_bitmap.c     -- bitmap compositing/mipmapping for procedural generator


Tangential stuff:

slides/*          -- slides as jpegs
fonts/*           -- bitmapped fonts for slides
tex/*             -- texture data
data/*            -- slide text, data, diagrams, etc.

text.c            -- text processing for slide text generation
map.c             -- the 3d landscape
diagram.c         -- secondary diagram parser (anti-aliased lines aren't
                     baked into the procedural texture, but overlaid in slide mode)
iprof*            -- interactive profiler
gl*               -- handling gl extensions
vec3f*            -- C vector library
stb*              -- various libraries of my own for handling windows, image loading, gl, general functionality

===========================================
4. CODE STYLE

The code is written in C, not C++. Some parts of the code use
an "stb_arr", which is a dynamic array rather like vector<> but
for C; these are declared as regular pointers, but manipulated
with the stb_arr functions.

There is more cut-and-pasting than one would like.

===========================================
5. OBSERVATIONS ABOUT THE IMPLEMENTATION

This is a research codebase. It was not written to determine the best
performance possible for sparse virtual textures, but to figure out how
to make sparse virtual textures work in the first place. So there's
dumb stuff, like the page size is hardcoded.

* Written in OpenGL
* Page size is hardcoded
* Light hard-coded into the shader
* Shaders are not optimal (nor identical to those in the talk)
* biases in the shader, even though they're constants (should be on the textures)
* the definition of "mip level" is inverted from that in the talk,
  so within-page texture coordinates are computed from mip level
  in a more complicated way
* for the readback the following data is written to the framebuffer
  * S: 12 bits
  * T: 12 bits
  * mip level: 4 bits
  * texture space: 4 bits (there are 16 sparse virtual textures, indicated with these bits)
* the procedural texture generators are not necessarily particularly
  efficient, or a smart approach. I started to try to thread it to use
  a second CPU to speed-up the demo on my laptop, but then noticed
  I was already running at 100% on both CPUs without it (the laptop
  graphics adaptor doesn't do hardware T&L, so the second CPU was
  presumably consumed with that sort of thing). So you can see some
  '#if 0' code to handle that, but that code was never finished.
* My procedural generator generates arbitrary blocks of arbitrary
  mipmap levels on the fly by compositing bitmaps in software.
  It does not use a texture mapper or something similar capable
  of subtexel sampling. This means that when you precompute the
  mipmap levels for the bitmap naively, those mipmaps are only
  actually aligned with those below if the bitmap below falls
  on an even texture coordinate. One approach would be to precompute
  a separate mipmap for each possible alignment, but this would
  turn into a giant tree and end up requiring an awful lots of
  pixels. Instead I make the mipmap for a given bitmap be the
  average of the mipmap of each of the four possible positions
  of that bitmap. (This is the 'arbitrary' mipmapper.)
* When I download a new physical page, I do not generate the mipmap
  for that page by box filtering; I run the compositing block-generator
  to generate the correct data for that mip level. This guarantees
  that I have the exact same data across mipmap transitions, as mentioned
  in the talk.
* The global variable 'coerce_mip' controls whether the "trilinear hack"
  is used. It should get automatically disabled if you're using gradient
  rendering, but I didn't.
* I never got around to making the skybox use SVT, but you trivially
  could. Should you, though? I dunno.

===========================================
6. RUNNING THE EXECUTABLE

If the program runs but things look bad (or blank), try pressing 'f'
to toggle shading languages.

Debug builds do not load all texture data, so the procedural terrain
is not very procedural, and garbage will appear for the nearest mipmaps
of the planets.

Press ESC or perform mouse navigation to exit slide mode.
Press shift-S to re-enter slide mode.

Mouse navigation works by holding down either mouse button, or both,
and moving the mouse. Note that mouse mode reveals that my mip levels
are slightly misaligned; it's just a dumb bug that I never got around
to fixing. It reveals this because the pop-in is much more severe with
mouselook than in flight mode. (This would be improved by faster procedural
generation and downloading so it couldn't fall as far behind, or even
if I just allowed more downloads per frame (and accept a lower frame rate).
The current system was tuned to make flying look good, not mouselook. If
you don't mind a variable frame rate, one reasonable approach might be
to allow MORE downloads for a frame or three after the mouse turn velocity
falls below some rate, to allow catching up after the player whips the
mouse, but to not slow the frame rate WHILE the player whips the mouse.)

Flight controls don't work in slideshow mode. Out of slideshow
mode, use 'a' and 'd' to turn, 'w' and 's' to accelerate forwards
and backwards, 'q' and 'e' to move up and down, 'z' and 'c' to
sidestep, and 'r' and 'v' to pich up and down. Press spacebar to
halt all movement.

General keyboard controls:
      h       hud (see explanation below)
      u       toggle page updating (freezes current textures)
   shift-T    toggle trilinear
      m       toggle colored mips (visualize page table mip transitions)
      t       toggle white coarse-hardware-mip-level (visualize trilinear)
      y       show pages with checkerboard
      f       switch between GLSL and ARB_fragment_program
      i       visualize page table, physical texture in overlay
      o       visualize page ID readback
      b       toggle trilinear page-edge fixup

Bias controls... I'm not sure which of these is which, they allow
some independence, to e.g. allow tuning the trilinear bias to match
the page transition properly.
     - +      mip_bias_debug
     , .      mip_trilerp_bias
     { }      mip_sample_bias_base

Slide controls:
     spacebar moves to next slide
     left/right arrows move to next/prev slide
     shift-left, shift-right arrows skip 5 slides

Hud display ('h'):
    ptouch:  number of page table entries altered this frame
    pageDLs: number of page table texels downloaded this frame
    allocated: number of pages in use
    updated: number of pages downloaded this frame
    desired: number of pages demanded according to readback
    mipforced: number of pages forced due to requiring all mipmaps

Note that the pageDLs are much higher than ptouch, because the
sparse update manager merges nearby changes into larger blocks
in a rather wasteful fashion. The implementation includes an
alternate, more minimal strategy, but it uses more CPU.

====================================================
2008-02-23
sean@nothings.org

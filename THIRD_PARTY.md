# Third-party code and fonts

Everything here is permissively licensed and cleared for commercial, closed
products. Nothing is GPL, and nothing carries a competitor's copyright — which
was one of the reasons for writing this library rather than adopting an existing
engine. Retain these notices when redistributing.

## JPEGDEC — `src/jpegdec/`

Baseline JPEG decoder, **1.8.5**, by Larry Bank (BitBank Software). Apache
License 2.0; the full licence text is in `src/jpegdec/LICENSE.txt`.

> Copyright 2020 BitBank Software, Inc.  All rights reserved.
>
> Licensed under the Apache License, Version 2.0 (the "License"); you may not
> use this file except in compliance with the License. You may obtain a copy
> of the License at <http://www.apache.org/licenses/LICENSE-2.0>. Unless
> required by applicable law or agreed to in writing, software distributed
> under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
> CONDITIONS OF ANY KIND, either express or implied.

Source: <https://github.com/bitbank2/JPEGDEC>

Vendored files: `JPEGDEC.h`, `jpeg.inl` and the ESP32-S3 SIMD routines
`s3_simd_420.S`, `s3_simd_444.S`, `s3_simd_dequant.S`. The Arduino wrapper
(`JPEGDEC.cpp`, file and display helpers) is **not** included.

**Modified** (as the Apache licence asks us to say): the four global symbols
`s3_ycbcr_convert_444`, `s3_ycbcr_convert_420`, `s3_dequant` and `i16_Consts`
are renamed with an `lb_` prefix, in `jpeg.inl` and the three `.S` files.
Nothing else is changed. The rename, plus compiling `jpeg.inl` inside
`lb_jpegdec.cpp` where all its functions are `static`, lets a sketch install
the JPEGDEC library itself next to this one without a duplicate symbol.
`lb_jpegdec.cpp` / `lb_jpegdec.h` are ours.

Replaced TJpgDec (ChaN) in 0.2.0: on the ESP32-S3 JPEGDEC is several times
faster - a 128x64 frame went from 19 ms to under 4 ms. Baseline JPEG only.
JPEGDEC would "succeed" on a progressive file while drawing only its first
scan, so `lb_jpegdec.cpp` checks the SOF marker and refuses it, which keeps
`drawJpg`'s promise: baseline draws, anything else returns false.

## Spleen — `src/LB_Fonts.cpp`

Bitmap fonts, by Frederic Cambus. BSD 2-Clause. Converted from the upstream BDF
files by `tools/gen_fonts.py`; the glyph data is unmodified.

> Copyright (c) 2018-2026, Frederic Cambus
> All rights reserved.
>
> Redistribution and use in source and binary forms, with or without
> modification, are permitted provided that redistributions retain the above
> copyright notice, this list of conditions and the following disclaimer.

Source: <https://github.com/fcambus/spleen>

## efont — CJK, `src/LB_FontCJ16.cpp`, `src/LB_FontKR16.cpp`

16×16 Chinese, Japanese and Korean glyphs from **efont-unicode-bdf 0.4.2**
(`f16.bdf`), by /efont/ The Electronic Font Open Laboratory. BSD 3-Clause.
Converted by `tools/gen_fonts.py --efont`; the glyph bitmaps are unmodified, and
only the subset listed in each generated file's header is included (CJK Unified
Ideographs, kana, CJK and fullwidth punctuation; Hangul syllables and jamo).

> (c) Copyright 2000-2001 /efont/ The Electronic Font Open Laboratory.
> All rights reserved.
>
> Redistribution and use in source and binary forms, with or without
> modification, are permitted provided that the following conditions
> are met:
>
> 1. Redistributions of source code must retain the above copyright
>    notice, this list of conditions and the following disclaimer.
> 2. Redistributions in binary form must reproduce the above copyright
>    notice, this list of conditions and the following disclaimer in the
>    documentation and/or other materials provided with the distribution.
> 3. Neither the name of the team nor the names of its contributors
>    may be used to endorse or promote products derived from this font
>    without specific prior written permission.
>
> THIS FONT IS PROVIDED BY THE TEAM AND CONTRIBUTORS \`\`AS IS'' AND
> ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
> IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
> PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE TEAM OR CONTRIBUTORS BE
> LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
> CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
> SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
> BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
> WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
> OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS FONT, EVEN
> IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Source: <http://openlab.ring.gr.jp/efont/unicode/>

**Product documentation obligation.** Clause 2 applies to firmware: a product
whose firmware links one of the CJK fonts (`LB_Font8x16_CJ`, `_KR`, `_CJK`,
`LB_FontCJ16`, `LB_FontKR16`) must reproduce the notice above, and the two
below, in its documentation or other materials. A sketch that does not use a
CJK font links none of this.

efont merged its 16-pixel set from older bitmap fonts (`taipei16`, `gb16fs`,
`dotum16`, `jiskan16`, `shinonome16` and others). Per efont's README all of them
are public domain except two, whose notices travel with the glyphs:

*`gb16fs` (simplified Chinese), from GNU intlfonts:*

> Copyright (C) 1988  The Institute of Software, Academia Sinica.
>
> Correspondence Address:  P.O.Box 8718, Beijing, China 100080.
>
> Permission to use, copy, modify, and distribute this software and
> its documentation for any purpose and without fee is hereby granted,
> provided that the above copyright notices appear in all copies and
> that both those copyright notices and this permission notice appear
> in supporting documentation, and that the name of "the Institute of
> Software, Academia Sinica" not be used in advertising or publicity
> pertaining to distribution of the software without specific, written
> prior permission.  The Institute of Software, Academia Sinica,
> makes no representations about the suitability of this software
> for any purpose.  It is provided "as is" without express or
> implied warranty.
>
> THE INSTITUTE OF SOFTWARE, ACADEMIA SINICA, DISCLAIMS ALL WARRANTIES
> WITH REGARD TO THIS SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF
> MERCHANTABILITY AND FITNESS, IN NO EVENT SHALL THE INSTITUTE OF
> SOFTWARE, ACADEMIA SINICA, BE LIABLE FOR ANY SPECIAL, INDIRECT OR
> CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
> LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
> NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION
> WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

*`dotum16` (Hangul), from Baekmuk:*

> (c) Copyright 1986-2000, Hwan Design Inc.
>
> You are hereby granted permission under all Hwan Design propriety rights
> to use, copy, modify, sublicense, sell, and redistribute the 4 Baekmuk
> truetype outline fonts for any purpose and without restriction;
> provided, that this notice is left intact on all copies of such fonts
> and that Hwan Design Int.'s trademark is acknowledged as shown below
> on all copies of the 4 Baekmuk truetype fonts.
>
> BAEKMUK BATANG is a registered trademark of Hwan Design Inc.
> BAEKMUK GULIM is a registered trademark of Hwan Design Inc.
> BAEKMUK DOTUM is a registered trademark of Hwan Design Inc.
> BAEKMUK HEADLINE is a registered trademark of Hwan Design Inc.

### Why efont and not Unifont or WenQuanYi

The other obvious CJK bitmap fonts — GNU Unifont and WenQuanYi — are GPL with a
font-embedding exception, and that exception is written about embedding a font
in a *document*. Whether firmware counts as a document is a grey area, and not
one worth entering when a BSD-licensed font of equal quality exists.

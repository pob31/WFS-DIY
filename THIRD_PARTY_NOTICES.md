# Third-Party Notices

WFS-DIY incorporates the following third-party libraries. Their respective
licenses and copyright notices are reproduced below.

---

## JUCE Framework

- **Website**: https://juce.com
- **License**: AGPLv3 or commercial JUCE License
- **Copyright**: Raw Material Software Limited

The JUCE Framework modules are dual-licensed under the AGPLv3
(https://www.gnu.org/licenses/agpl-3.0.en.html) and the commercial JUCE
End User Licence Agreement (https://juce.com/legal/juce-8-licence/ —
the JUCE 9 release kept the JUCE 8 terms unchanged).

WFS-DIY uses JUCE 9 under the AGPLv3, which is compatible with GPLv3.

JUCE bundles additional dependencies with their own licenses (since
JUCE 9 this includes lunasvg, MIT-licensed, used for SVG rendering). See
`ThirdParty/JUCE/LICENSE.md` for the full list.

---

## Steinberg ASIO SDK

- **Website**: https://www.steinberg.net
- **License**: Steinberg proprietary or GPLv3 (dual license)
- **Copyright**: (c) 2025 Steinberg Media Technologies GmbH

Used under the GPLv3 path. Since JUCE 8.0.11 the ASIO SDK ships bundled
with JUCE; full license text in
`ThirdParty/JUCE/modules/juce_audio_devices/native/asio/LICENSE.txt`.

THE SDK IS PROVIDED BY STEINBERG MEDIA TECHNOLOGIES GMBH "AS IS" AND ANY
EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL STEINBERG MEDIA TECHNOLOGIES GMBH BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

---

## HIDAPI

- **Website**: https://github.com/libusb/hidapi
- **License**: GPLv3, BSD, or original HIDAPI license (at user's discretion)
- **Copyright**: (c) 2023 Alan Ott, Signal 11 Software / libusb/hidapi Team

Used under the GPLv3 path. Full license texts available at:
https://github.com/libusb/hidapi

---

## ROLI Blocks Basics

- **Website**: https://github.com/WeAreROLI
- **License**: ISC
- **Copyright**: (c) 2020 ROLI Ltd.

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND ROLI LTD DISCLAIMS ALL WARRANTIES WITH
REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
AND FITNESS. IN NO EVENT SHALL ROLI LTD BE LIABLE FOR ANY SPECIAL, DIRECT,
INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR
OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
PERFORMANCE OF THIS SOFTWARE.

---

## PSN-CPP (PosiStageNet)

- **Website**: https://www.posistage.net
- **License**: MIT
- **Copyright**: (c) 2014 VYV Corporation

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.

---

## juce_simpleweb

- **Website**: https://github.com/benkuper/juce_simpleweb
- **License**: GPLv3
- **Author**: Ben Kuperberg

JUCE module providing HTTP and WebSocket server functionality using
SimpleWeb and standalone ASIO. Used for the OSCQuery protocol's WebSocket
transport (LISTEN/IGNORE subscriptions and real-time parameter streaming).

Includes standalone ASIO (https://github.com/chriskohlhoff/asio) under the
Boost Software License 1.0.

---

## headtracker_v1 (host client library)

- **Website**: https://github.com/pob31/headtracker_v1
- **License**: GPLv3; the protocol code it shares with the firmware (`firmware/`): MIT
- **Copyright**: (c) Pierre-Olivier Boulant

First-party sibling project, vendored as the submodule
`ThirdParty/headtracker`. Its host client library (serial transport, COBS/CRC
framing, protocol parser, orientation recentering) is compiled directly into
the application to talk to the USB head-tracker dongle — no runtime plugin,
as the library is dependency-free C++17. The firmware lives in the same
repository and is not built here; the app carries its finished files, see below.

---

## Head tracker firmware

- **Website**: https://github.com/pob31/headtracker_v1 (folder `firmware/`)
- **License**: MIT, with parts under the licenses below
- **Copyright**: (c) 2026-2027 Pierre-Olivier Boulant

The app carries the finished firmware of the USB head tracker's dongle and head
unit and writes it to the boards (System Config > Head Tracking > Set up
boards). It runs on those boards, not in the app. It was built with the nRF
Connect SDK 3.3.0 and contains, besides the project's own code:

- the Enhanced ShockBurst library and MPSL of Nordic Semiconductor (Nordic
  5-Clause; parts of MPSL are (c) ARM Ltd, BSD-3-Clause),
- nrfx of Nordic Semiconductor (BSD-3-Clause),
- Zephyr and Arm CMSIS (Apache License 2.0),
- VQF (MIT), in the head unit only,
- picolibc (BSD and similar) and the GCC runtime library (GPL-3.0 with the GCC
  Runtime Library Exception).

The full texts, those of Apache 2.0 and picolibc among them, are at
https://github.com/pob31/headtracker_v1/tree/main/firmware/licenses. Nordic's
parts may only be used on chips of Nordic Semiconductor.

### Nordic 5-Clause

Copyright (c) 2018, Nordic Semiconductor ASA

All rights reserved.

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form, except as embedded into a Nordic
   Semiconductor ASA integrated circuit in a product or a software update for
   such product, must reproduce the above copyright notice, this list of
   conditions and the following disclaimer in the documentation and/or other
   materials provided with the distribution.

3. Neither the name of Nordic Semiconductor ASA nor the names of its
   contributors may be used to endorse or promote products derived from this
   software without specific prior written permission.

4. This software, with or without modification, must only be used with a
   Nordic Semiconductor ASA integrated circuit.

5. Any software provided in binary form under this license must not be reverse
   engineered, decompiled, modified and/or disassembled.

THIS SOFTWARE IS PROVIDED BY NORDIC SEMICONDUCTOR ASA "AS IS" AND ANY EXPRESS
OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
OF MERCHANTABILITY, NONINFRINGEMENT, AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL NORDIC SEMICONDUCTOR ASA OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

### MPSL, part of ARM Ltd

Copyright (c) 2013 ARM Ltd
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.
3. The name of the company may not be used to endorse or promote
products derived from this software without specific prior written
permission.

THIS SOFTWARE IS PROVIDED BY ARM LTD ``AS IS'' AND ANY EXPRESS OR IMPLIED
WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL ARM LTD BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

### nrfx

Copyright (c) 2016 - 2026, Nordic Semiconductor ASA
All rights reserved.

SPDX-License-Identifier: BSD-3-Clause

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its
   contributors may be used to endorse or promote products derived from this
   software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
POSSIBILITY OF SUCH DAMAGE.

### VQF

MIT License

Copyright (c) 2021 Daniel Laidig <laidig@control.tu-berlin.de>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

---

## libmysofa

- **Website**: https://github.com/hoene/libmysofa
- **License**: BSD-3-Clause
- **Copyright**: (c) 2016-2017, Symonics GmbH, Christian Hoene

SOFA (Spatially Oriented Format for Acoustics) file reader used by the
binaural renderer's HRTF loading. A source subset (HDF5 reader + HRTF
lookup/resampling) is vendored at `ThirdParty/libmysofa`; the full license
text is reproduced at `ThirdParty/libmysofa/LICENSE`.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the conditions of the
BSD-3-Clause license are met. THIS SOFTWARE IS PROVIDED BY THE AUTHOR
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES ARE DISCLAIMED.

---

## SQLite

- **Website**: https://www.sqlite.org
- **License**: Public domain (https://www.sqlite.org/copyright.html)

The amalgamation is vendored unchanged at `ThirdParty/sqlite`. It reads d&b
ArrayCalc projects for the import of speaker systems.

---

## zlib (inflate subset)

- **Website**: https://zlib.net
- **License**: zlib License
- **Copyright**: (c) 1995-2024 Jean-loup Gailly and Mark Adler

A minimal inflate-only subset is vendored at `ThirdParty/zlib` for
libmysofa's compressed-HDF5 reading (symbol-prefixed to coexist with the
zlib JUCE embeds). This software is provided 'as-is', without any express
or implied warranty. In no event will the authors be held liable for any
damages arising from the use of this software.

---

## OpenCV

- **Website**: https://opencv.org
- **License**: Apache License 2.0
- **Copyright**: (c) OpenCV team and contributors

Used by the optional `wfs_headtrack` webcam head-tracking plugin
(`tools/headtrack/`) for camera capture, DNN inference and face detection.
OpenCV is not linked into the application itself: on Windows its runtime
library is redistributed alongside the plugin (`opencv_world*.dll`); on
macOS and Linux a minimal OpenCV build is statically linked into the
plugin. License text: https://github.com/opencv/opencv/blob/master/LICENSE

---

## YuNet face detection model

- **Website**: https://github.com/opencv/opencv_zoo (models/face_detection_yunet)
- **License**: MIT
- **Authors**: Wei Wu, Hanyang Peng, Shiqi Yu

The `face_detection_yunet_2023mar.onnx` model (~230 KB) ships with the
webcam head-tracking plugin and is vendored at `tools/headtrack/models/`.
Reference: W. Wu, H. Peng, S. Yu, *YuNet: A Tiny Millisecond-level Face
Detector*, Machine Intelligence Research, 2023.

---

# Bundled Data

## SADIE II KU100 HRTF set

- **Website**: https://www.york.ac.uk/sadie-project/database.html
- **License**: Apache License 2.0
- **Source**: The Audio Lab, Department of Electronic Engineering,
  University of York — Cal Armstrong, Lewis Thresh and Gavin Kearney

The binaural renderer's built-in HRTF set (`assets/SOFA/`) is the SADIE II
database's Neumann KU100 dummy-head measurement (subject D1, 48 kHz,
8802 directions), repacked losslessly for size (see `tools/repack_sofa.py`;
the impulse-response data is bit-identical to the original). Per the
database's terms, the original dataset is referenced here in accordance
with its Apache-2.0 license:

> C. Armstrong, L. Thresh, D. Murphy, G. Kearney, *A Perceptual Evaluation
> of Individual and Non-Individual HRTFs: A Case Study of the SADIE II
> Database*, Applied Sciences, 2018.

---

## NVIDIA CUDA runtime

- **Website**: https://developer.nvidia.com/cuda-toolkit
- **License**: NVIDIA CUDA Toolkit End User License Agreement
  (https://docs.nvidia.com/cuda/eula/index.html)
- **Copyright**: (c) NVIDIA Corporation

The Windows installer and the Linux archive contain the CUDA Runtime (`cudart`)
and the runtime compiler (`nvrtc`, `nvrtc-builtins`), redistributed unmodified
under Attachment A of that agreement. They are used only with an NVIDIA GPU, and
belong to WFS-DIY's optional `wfs_cuda` plugin, not to the application itself.

---

# Standards & Protocols

## OSCQuery

* **Website**: <https://github.com/Vidvox/OSCQueryProposal>
* **Original Proposal**: Vidvox / VDMX
* **License**: Specification is freely available; no code redistributed

WFS-DIY implements the OSCQuery protocol for parameter discovery, value
requests, and subscription-based change notifications (HTTP + WebSocket
transport over an OSC namespace). Our implementation follows the spec
directly; no code from reference implementations (OSSIA, etc.) is included.

The OSCQuery WebSocket transport in WFS-DIY is provided by the
juce_simpleweb module (see above).

## ADM-OSC

- **Website**: https://immersive-audio-live.github.io/ADM-OSC/
- **Repository**: https://github.com/immersive-audio-live/ADM-OSC
- **License**: Apache 2.0
- **Maintainers**: Immersive Audio Live (L-ISA / L-Acoustics initiative)

WFS-DIY implements the ADM-OSC protocol for object-based audio positioning
over OSC. ADM-OSC is an open specification — no code from the repository is
redistributed; only the protocol grammar is implemented.

---

# Academic References

## Reverb Engine

The reverb implementation in WFS-DIY (SDN, FDN, and IR algorithms) is based
on the work presented in:

> Martin Guesney, *Réverbération artificielle pour la synthèse de champ
> d'ondes (Wave Field Synthesis)*, Master's thesis, ENS Louis-Lumière, 2020.
> https://www.ens-louis-lumiere.fr/wp-content/uploads/2023/10/ENSLL_SON_GUESNEY_2020.pdf

Key references from the thesis include:

- De Sena, E., Hacıhabiboğlu, H., & Cvetković, Z. (2015). *Scattering Delay
  Network: An Interactive Reverberator for Large-Scale Virtual Environments.*
  IEEE/ACM Transactions on Audio, Speech, and Language Processing.
- Jot, J.-M., & Chaigne, A. (1991). *Digital Delay Networks for Designing
  Artificial Reverberators.* AES Convention.

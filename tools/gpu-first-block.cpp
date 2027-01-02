// gpu-first-block.cpp - how long the first blocks after prepare() take.
//
// The first launch of a kernel pays for what the driver puts off until then
// (memory, the pipeline's own code). prepare() runs on the setup thread, the
// first block on the audio pump: a first block longer than the cushion, about
// 20 ms, is heard as a hole at every Start. This prints the first three blocks
// next to the usual one for every backend at a show's size, each backend made
// and prepared anew three times. The very first line of a family also has what
// the vendor's runtime does once per process.
//
// Windows:  cl /nologo /EHsc /O2 /std:c++17 /DWFS_GPU_NATIVE=1 /I..\spatcore\gpu gpu-first-block.cpp
// Linux:    g++ -O2 -std=c++17 -DWFS_GPU_NATIVE=1 -I../spatcore/gpu gpu-first-block.cpp -ldl -o gpu-first-block
//           <plugin-path> [device-index] [inputs outputs reverb-nodes]   (macOS: the plugin's place is left out, as in "- 0 64 64 32")
// macOS:    clang++ -O2 -std=c++17 -fobjc-arc -DWFS_GPU_NATIVE=1 -I.. -I../spatcore/gpu -x objective-c++ \
//               gpu-first-block.cpp ../spatcore/gpu/Metal*Backend.mm -framework Metal -framework Foundation -o gpu-first-block

#include "GpuBackendInterface.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <thread>
#include <vector>

#if defined(__APPLE__)
 #include "MetalFdnBackend.h"
 #include "MetalIrBackend.h"
 #include "MetalObBackend.h"
 #include "MetalSdnBackend.h"
 #include "MetalWfsBackend.h"
#elif defined(_WIN32)
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 static HMODULE lib;
 static bool load (const char* path)     { return (lib = LoadLibraryA (path)) != nullptr; }
 static void* sym (const char* name)     { return (void*) GetProcAddress (lib, name); }
#else
 #include <dlfcn.h>
 static void* lib;
 static bool load (const char* path)     { return (lib = dlopen (path, RTLD_NOW | RTLD_LOCAL)) != nullptr; }
 static void* sym (const char* name)     { return dlsym (lib, name); }
#endif

static int ins = 32, outs = 32, nodes = 16;
constexpr int block = 256;
constexpr double rate = 48000.0;

/** Blocks at their real pace: a GPU that is never idle is quicker than in a show. */
template <class Backend>
static void time (const char* name, Backend& b, int numIn, int numOut)
{
    std::vector<std::vector<float>> in ((size_t) numIn, std::vector<float> (block)), out ((size_t) numOut, std::vector<float> (block));
    std::vector<const float*> inP;
    std::vector<float*> outP;
    for (auto& c : in)  { for (auto& v : c) v = 0.1f * ((float) std::rand() / RAND_MAX - 0.5f); inP.push_back (c.data()); }
    for (auto& c : out) outP.push_back (c.data());

    using Clock = std::chrono::steady_clock;
    std::vector<double> ms;
    for (int i = 0; i < 60; ++i)
    {
        const auto start = Clock::now();
        if (! b.processBlock (inP.data(), outP.data()))
        {
            std::printf ("%-4s FAILED: %s\n", name, b.getLastError().c_str());
            return;
        }
        ms.push_back (std::chrono::duration<double, std::milli> (Clock::now() - start).count());
        std::this_thread::sleep_until (start + std::chrono::microseconds ((int) (1.0e6 * block / rate)));
    }
    std::vector<double> usual (ms.begin() + 10, ms.end());
    std::sort (usual.begin(), usual.end());
    std::printf ("%-4s first %7.2f  second %6.2f  third %6.2f  usual %6.2f  worst after ten %6.2f ms\n",
                 name, ms[0], ms[1], ms[2], usual[usual.size() / 2], usual.back());
}

int main (int argc, char** argv)
{
    if (argc > 5) { ins = std::atoi (argv[3]); outs = std::atoi (argv[4]); nodes = std::atoi (argv[5]); }
#if defined(__APPLE__)
    const auto wfs = [] { return new MetalWfsBackend (0); };
    const auto ob  = [] { return new MetalObBackend (0); };
    const auto ir  = [] { return new MetalIrBackend (0); };
    const auto fdn = [] { return new MetalFdnBackend (0); };
    const auto sdn = [] { return new MetalSdnBackend (0); };
    const auto let = [] (auto* b) { delete b; };
#else
    if (argc < 2 || ! load (argv[1])) { std::printf ("usage: %s <plugin-path> [device-index]\n", argv[0]); return 2; }
    const int device = argc > 2 ? std::atoi (argv[2]) : 0;
    const auto wfs = [device] { return ((IWfsBackend* (*) (int)) sym ("wfs_plugin_create_wfs")) (device); };
    const auto ob  = [device] { return ((IObBackend* (*) (int)) sym ("wfs_plugin_create_ob")) (device); };
    const auto ir  = [device] { return ((IIrBackend* (*) (int)) sym ("wfs_plugin_create_ir")) (device); };
    const auto fdn = [device] { return ((IFdnBackend* (*) (int)) sym ("wfs_plugin_create_fdn")) (device); };
    const auto sdn = [device] { return ((ISdnBackend* (*) (int)) sym ("wfs_plugin_create_sdn")) (device); };
    const auto let = [] (IGpuBackend* b) { ((void (*) (IGpuBackend*)) sym ("wfs_plugin_destroy")) (b); };
#endif

    std::vector<float> delays ((size_t) (ins * outs)), gains ((size_t) (ins * outs), 0.2f), none ((size_t) (ins * outs), 0.0f);
    for (size_t i = 0; i < delays.size(); ++i) delays[i] = 1.0f + 0.03f * (float) i;
    std::vector<float> response (3 * 48000), places;
    for (size_t i = 0; i < response.size(); ++i) response[i] = std::exp (-5.0f * (float) i / (float) response.size()) * ((i & 1) ? -0.1f : 0.1f);
    for (int n = 0; n < nodes; ++n)
        places.insert (places.end(), { 6.0f * std::cos (0.4f * (float) n), 5.0f * std::sin (0.4f * (float) n), 2.0f + 0.1f * (float) n });

    for (int again = 0; again < 3; ++again)
    {
        const auto run = [&] (const char* name, auto* b, int numIn, int numOut, auto ready)
        {
            if (b == nullptr || ! ready (b))
                std::printf ("%-4s not prepared: %s\n", name, b != nullptr ? b->getLastError().c_str() : "no device");
            else
                time (name, *b, numIn, numOut);
            if (b != nullptr)
                let (b);
        };
        run ("WFS", wfs(), ins, outs, [&] (auto* b) { if (! b->prepare (ins, outs, block, rate, 0.0, 1.0)) return false;
                     b->setMatrixPointers (delays.data(), gains.data(), none.data(), none.data(), none.data(), none.data()); return true; });
        run ("OB",  ob(), ins, outs, [&] (auto* b) { if (! b->prepare (ins, outs, block, rate, 0.0, 1.0)) return false;
                     b->setMatrixPointers (delays.data(), gains.data(), none.data(), none.data(), none.data(), none.data()); return true; });
        run ("IR",  ir(), nodes, nodes, [&] (auto* b) { if (! b->prepare (nodes, block, rate, (int) response.size())) return false;
                     b->stageIr (response.data(), (int) response.size()); return true; });
        run ("FDN", fdn(), nodes, nodes, [&] (auto* b) { if (! b->prepare (nodes, block, rate, 1.0f)) return false;
                     b->setParameters (1.5f, 1.3f, 0.5f, 200.0f, 4000.0f, 0.5f); return true; });
        run ("SDN", sdn(), nodes, nodes, [&] (auto* b) { if (! b->prepare (nodes, block, rate)) return false;
                     b->setGeometry (places.data(), nodes); b->setParameters (1.5f, 1.3f, 0.5f, 200.0f, 4000.0f, 0.5f, 1.0f); return true; });
    }
    return 0;
}

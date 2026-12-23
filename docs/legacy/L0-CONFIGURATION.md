# L0 configuration comparison — 2026-12-23

**Recommendation.** Use E for the first separately authorized build. It
reproduces the recorded global C/C++ flag lists, debug definitions and
module selection more closely than A. Retain A as a control. No simulator
build, simulation or claim of binary or numerical equivalence follows.

## Evidence and procedure

- H is the 2022-08-16 record under build/ at legacy-v1.0,
  `7c74228a3a21be8949b1317235e1d202e83ba978`. The tracked build tree was
  checked against the tag. Historical artifacts were read only.
- A is the automatic third trial under `$HOME/l0.aCnHR9Tb`.
- E is the fresh export under `$HOME/l0.XHt810GZ`. Both exports excluded
  build and Python caches. Their results directories hold logs and caches.
  Both used the same local rootless image, verified by ID
  `b8cca92d2416d1ed3af4c928e988e83f856a567002dc32e3e27f8f4b3259c43b`.
- E used the container README procedure with --pull=never, --network=none,
  keep-id, UID/GID 1001 and the additional Podman argument
  `-e CXXFLAGS="-Wall -g -O0 -std=c++17"`. The same shell ran printenv,
  asserted the exact value, checked Waf 2.0.21 and ran the command below.
  The configure log and Waf lock independently confirm the input.

```bash
./waf --build-profile=debug --enable-examples --enable-tests \
  --disable-python --cxx-standard=-std=c++17 configure
```

The historical config.log records debug, examples and tests without the
last two options. The environ mapping of build/.lock-waf_linux_build
records **CXXFLAGS=-Wall -g -O0**. CFLAGS, CCFLAGS, CPPFLAGS, LDFLAGS and
LINKFLAGS were absent there. No full environment was copied. No CXXFLAGS
reference was found in tracked sh, bash, slurm or sbatch scripts. The lock
establishes configure-time input, not who set it or what every campaign used.
The root wscript defaults to C++17 when neither input supplies a standard.
E makes that standard explicit. waf-tools/cflags.py skips default C++
debug flags and CXXDEFINES when CXXFLAGS is populated. The root wscript
copies C++ flags into CCFLAGS before testing aliasing flags independently
for C and C++. This accounts for the repeated values below.

## Ordered cache comparison

Parsed literal assignments without executing cache code. Compared all
keys including missing entries and ordered lists. H, A and E have 177,
146 and 145 keys. H and E differ on 43 of 177 keys. A and E differ only
on CCFLAGS, CXXFLAGS and CXXDEFINES. Missing means no global cache entry,
not an absence of compiler or linker defaults.

| Cache key | H | A | E |
|---|---|---|---|
| BUILD_PROFILE | debug | debug | debug |
| CXXFLAGS | `-Wall -g -O0 -std=c++17` | `-O0 -ggdb -g3 -Wall -Werror -std=c++17 -fstrict-aliasing -Wstrict-aliasing` | `-Wall -g -O0 -std=c++17` |
| CFLAGS | missing | missing | missing |
| CCFLAGS | `-O0 -ggdb -g3 -Wall -Werror -Wall -g -O0 -std=c++17 -fstrict-aliasing -Wstrict-aliasing` | `-O0 -ggdb -g3 -Wall -Werror -O0 -ggdb -g3 -Wall -Werror -std=c++17 -fstrict-aliasing -Wstrict-aliasing` | `-O0 -ggdb -g3 -Wall -Werror -Wall -g -O0 -std=c++17 -fstrict-aliasing -Wstrict-aliasing` |
| LINKFLAGS | missing | missing | missing |
| CCDEFINES | `_DEBUG` | `_DEBUG` | `_DEBUG` |
| CXXDEFINES | missing | `_DEBUG` | missing |
| CC | `/usr/bin/gcc` | `gcc-9` | `gcc-9` |
| CXX | `/usr/bin/g++` | `g++-9` | `g++-9` |
| LINK_CC | `/usr/bin/gcc` | `gcc-9` | `gcc-9` |
| LINK_CXX | `/usr/bin/g++` | `g++-9` | `g++-9` |

Common DEFINES (same order)

`NS3_BUILD_PROFILE_DEBUG NS3_ASSERT_ENABLE NS3_LOG_ENABLE HAVE_SYS_IOCTL_H=1 HAVE_IF_NETS_H=1 HAVE_NET_ETHERNET_H=1 HAVE_PACKET_H=1 HAVE_SQLITE3=1 HAVE_SEMAPHORE_H=1 HAVE_IF_TUN_H=1 HAVE_GSL=1`

Assertions and ns-3 logging are enabled in all three. Tests and examples are enabled.

Enabled modules (41, ns3- prefix omitted)

antenna, aodv, applications, bridge, buildings, config-store, core, csma, csma-layout, dsdv, dsr, energy, fd-net-device, flow-monitor, internet, internet-apps, lr-wpan, lte, mesh, mobility, netanim, network, nix-vector-routing, nr, nr-energy, olsr, point-to-point, point-to-point-layout, propagation, sixlowpan, spectrum, stats, tap-bridge, test, topology-read, traffic-control, uan, virtual-net-device, wave, wifi, wimax

Excluded in MODULES_NOT_BUILT — brite, click, dpdk-net-device, mpi, openflow, visualizer. No contributed modules listed.

Optional features enabled in all three — XmlIo, Threading Primitives, Real Time Simulator, File descriptor NetDevice, Tap FdNetDevice, Emulation FdNetDevice, SQLite stats support, Tap Bridge, Tests, Examples, GNU Scientific Library (GSL).

Optional features disabled in all three — Python Bindings, BRITE Integration, NS-3 Click Integration, GtkConfigStore, DPDK NetDevice, Netmap emulation FdNetDevice, PlanetLab FdNetDevice, Network Simulation Cradle, MPI Support, NS-3 OpenFlow Integration, PyViz visualizer, Use sudo to set suid bit, Gcrypt library, DES Metrics event collection.

### Complete H versus E difference index

CC, CCFLAGS_PYEXT, CFLAGS_PYEMBED, CFLAGS_PYEXT, CXX, CXXFLAGS_PYEMBED, CXXFLAGS_PYEXT, DEFINES_PYEMBED, DEFINES_PYEXT, DEFINE_COMMENTS, DOXYGEN, EXAMPLE_DIRECTORIES, HAVE_PYEMBED, HAVE_PYEXT, HAVE_PYTHON_H, INCLUDES_PYEMBED, INCLUDES_PYEXT, LIBPATH_PYEMBED, LIBPATH_PYEXT, LIB_PYEMBED, LIB_PYEXT, LINKFLAGS_PYEMBED, LINKFLAGS_PYEXT, LINK_CC, LINK_CXX, NS3_EXECUTABLE_PATH, NS3_MODULE_PATH, NS3_OPTIONAL_FEATURES, PYC, PYFLAGS, PYFLAGS_OPT, PYO, PYTAG, PYTHON, PYTHONARCHDIR, PYTHONDIR, PYTHON_CONFIG, PYTHON_VERSION, SUDO, VALGRIND, VALGRIND_FOUND, cfg_files, pyext_PATTERN

### SHA-256 of source evidence

```
ccf8c92f9f1b68589bb3ed2517444add83b0a93cb160c43cee90bbadb4214d86 H config.log
858e6ecff6d3b2377085fe4375f24fa5f5c9f84834ca33feee1d645740d6bd2d H c4che/_cache.py
434e3cb5326540c6afc53dea42d09205b1de71de9c66e1aa3af7abc25f18aba6 H c4che/build.config.py
fe42bac9094c10481294654eb98a712e4eba266b5576b63c6d6f844e169b5853 H .lock-waf_linux_build
69a2f3a9098ad4655b7360bafa011e9d9636d5a022893dc366daa16cd9c1b242 H ns3/core-config.h
0ed9ddeab485c398a0299d58e7404cd3e49b2b544ff1a424c673e4d03d507e8f H ns3/config-store-config.h
e8a9829f8da8eb591102305654cdcb2040fdf49dc9960140b223cda945328815 A config.log
58231e9d9edb47c14648f5bbe41db223b104a18385b8af0ae355a74859350a4f A c4che/_cache.py
e34ec65565a68be986f62310e1afcb26b2e540672cc2665e6d82fe71ff1e4cfa A c4che/build.config.py
6edc145a3809e0b6b92195008ad5f33d395e2120e4f6fde38ae8ad6097ee1c55 A .lock-waf_linux_build
69a2f3a9098ad4655b7360bafa011e9d9636d5a022893dc366daa16cd9c1b242 A ns3/core-config.h
d97bb9ad7e5cdbc4135a1360251952bbfaa05e47dc1112adce98db2b29ef8000 A ns3/config-store-config.h
51998eeae4c5b31db42fb19e39897a9ca1ea95e2c442330ddd68fc277d673943 E config.log
c0618f42b00fcc3bef210217b4b297de20cee7cf2a71cd8a7ce2f0e4a3cda287 E c4che/_cache.py
e34ec65565a68be986f62310e1afcb26b2e540672cc2665e6d82fe71ff1e4cfa E c4che/build.config.py
a1710f94bf2aba3c9545109b8721748a169b57c3993ee6d9f1f2e3816d1c7628 E .lock-waf_linux_build
69a2f3a9098ad4655b7360bafa011e9d9636d5a022893dc366daa16cd9c1b242 E ns3/core-config.h
d97bb9ad7e5cdbc4135a1360251952bbfaa05e47dc1112adce98db2b29ef8000 E ns3/config-store-config.h
```

### Module flags and dependencies

All three cache -pthread for CCFLAGS_PTHREAD, CXXFLAGS_PTHREAD and
LINKFLAGS_PTHREAD. Shared C/C++ objects use -fPIC and -shared, static
link settings use -Wl,-Bstatic. The cached Mac bundle options also match
and do not target this Linux build. GSL links gsl, gslcblas and m,
SQLite links sqlite3, XML links xml2 with /usr/include/libxml2 and
real-time support links rt. The semaphore header was detected.
No direct flag overrides were found in src/nr or src/nr-energy wscript.
The fd-net-device and tap-bridge scripts set helper executable definitions
at build time, including TAP_DEV_CREATOR, RAW_SOCK_CREATOR and TAP_CREATOR.
Target-specific command lines cannot be inferred completely from configure.

### Differences and limits

- **Cosmetic.** Relocated workspace prefixes in example, executable and
  generated file paths and different messages for disabled bindings.
  The 16 example directory basenames agree.
- **Operational.** The compiler and linker drivers use gcc-9/g++-9
  instead of absolute unversioned paths. Valgrind, Doxygen and sudo were
  detected only in H. H probed Anaconda Python development support but
  lacked PyBindGen. A and E explicitly disabled bindings. This explains
  the different Python embed/extension flags, includes, link settings and
  comments. core-config.h is byte-identical. config-store-config.h
  retains HAVE_LIBXML2 but A and E omit PYTHONDIR, PYTHONARCHDIR,
  HAVE_PYEMBED, HAVE_PYEXT and HAVE_PYTHON_H. No references to these five
  macros were found in tracked src C++ sources or headers.
- **Potentially scientific.** A's cached CXXDEFINES includes _DEBUG and
  its C++ flags include strict aliasing and warnings as errors. Conditional
  code and build acceptance could change. E resolves these cache differences.
  The historical OS, exact library revisions, runtime search paths and
  per-target commands remain unverified. Matching feature switches cannot
  rule out ABI or numerical differences. No behavioral comparison was run.

Keep the E work directory mounted at /work. For a separately authorized
first build, retain the explicit environment, use one job and capture verbose
commands. Check for reconfiguration, effective NR and energy module defines,
link inputs and loaded libraries before interpreting any later tests.
The historical lock contains unrelated environment data and should stay private.

The E results directory has a verified six-file manifest at ../SHA256SUMS.
The configure.log SHA-256 is
`79854f9be330890d6c931a952a34f3123a76b696c16d8f6a82d76bcdf4ec1cb1`.

Phase 1.3 subsequently completed the [E build and flag audit](L0-BUILD.md).
Functional and numerical equivalence remain pending.

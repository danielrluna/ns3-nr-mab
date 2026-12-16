# Research decisions

1. L0 is the immutable local historical tag legacy-v1.0. Use its resolved commit for exports. Never repair historical code in place. Historical build metadata is evidence only.
2. L1 contains individually validated scientific corrections on the legacy stack. M1 migrates to modern ns-3 and 5G-LENA. Compare L1 with L0 to isolate corrections and M1 with L1 to isolate migration effects. Report all three separately.
3. Reserve M2 for a possible external O-RAN Near-RT RIC. The in-process controller alone does not establish E2 interoperability.
4. Prefer rootless Podman for local recovery. Keep the host toolchain intact. Use Focal as a candidate based on compiler availability. The original OS is unknown. Restrict obsolete software to isolated reproduction.
5. Preserve all original campaign scripts, seeds, notebooks, archives and caches until provenance and regeneration are established. Never infer completed runs from commands.
6. Set acceptance tolerances before definitive comparisons, informed by baseline variability. Record failed and excluded runs with reasons. No automatic acceptance from successful compilation.

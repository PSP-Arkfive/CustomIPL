# CustomIPL
Custom IPL for PSP. Allows CFW to be loaded from cold-boot.

The installer uses a VLF menu. Keep `vlf.prx` and `intraFont-vlf.prx` next to
the installer, or install them in `ms0:/PSP/LIBS/` (or `ef0:/PSP/LIBS/`).

## 6.20 and 6.39 Memory Stick IPLs

The PRO and LME builds produce `CIPL620.PRO`, `CIPL639.PRO`,
`CIPL620.LME`, and `CIPL639.LME`. These packages contain Memory Stick IPLs
only; they do not contain a NAND cIPL or an original NAND IPL. The 6.20
packages support 01g-05g, and the 6.39 packages support 01g-05g, 07g and 09g.

Original IPLs are organized by firmware in `Resources/620`, `Resources/639`,
and `Resources/660`. The 05g IPLs come from the Go firmware updaters. The
stage-one pre-IPL HMACs are included in the firmware headers.

Packages are written to `dist/CustomIPL`. Extract the package's `msipl.raw` and
model-specific `msipl_*.bin` into the corresponding Time Machine directory,
such as `/TM/620PRO`. `msipl.bin` is the Memory Stick boot IPL; how it is
installed or selected depends on the boot setup. The NAND cIPL's L-trigger
recovery path remains `/TM/DCARK/msipl.raw`.

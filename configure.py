#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "G4SE01",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = "GC/1.3.2"
config.shift_jis = False


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "game",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "auto/text_80021840.c"),
            Object(NonMatching, "auto/text_80021D60.c"),
            Object(NonMatching, "auto/text_80021F24.c"),
            Object(NonMatching, "auto/text_800228B4.c"),
            Object(NonMatching, "auto/text_80023B74.c"),
            Object(NonMatching, "auto/text_80024B50.c"),
            Object(NonMatching, "auto/text_80025474.c"),
            Object(NonMatching, "auto/text_80025D68.c"),
            Object(NonMatching, "auto/text_80026060.c"),
            Object(NonMatching, "auto/text_8002622C.c"),
            Object(NonMatching, "auto/text_80026560.c"),
            Object(NonMatching, "auto/text_80026FD8.c"),
            Object(NonMatching, "auto/text_80027654.c"),
            Object(NonMatching, "auto/text_80027770.c"),
            Object(NonMatching, "auto/text_80028268.c"),
            Object(NonMatching, "auto/text_80028D24.c"),
            Object(NonMatching, "auto/text_8002A55C.c"),
            Object(NonMatching, "auto/text_8002AAF8.c"),
            Object(NonMatching, "auto/text_8002C308.c"),
            Object(NonMatching, "auto/text_8002C54C.c"),
            Object(NonMatching, "auto/text_8002D78C.c"),
            Object(NonMatching, "auto/text_8002E428.c"),
            Object(NonMatching, "auto/text_8002E90C.c"),
            Object(NonMatching, "auto/text_800304C4.c"),
            Object(NonMatching, "auto/text_80030828.c"),
            Object(NonMatching, "auto/text_800309B8.c"),
            Object(NonMatching, "auto/text_80030BD0.c"),
            Object(NonMatching, "auto/text_8003189C.c"),
            Object(NonMatching, "auto/text_80033018.c"),
            Object(NonMatching, "auto/text_80033730.c"),
            Object(NonMatching, "auto/text_80035F4C.c"),
            Object(NonMatching, "auto/text_80039704.c"),
            Object(NonMatching, "auto/text_80039B7C.c"),
            Object(NonMatching, "auto/text_8003AE9C.c"),
            Object(NonMatching, "auto/text_8003B288.c"),
            Object(NonMatching, "auto/text_8003B400.c"),
            Object(NonMatching, "auto/text_8003B85C.c"),
            Object(NonMatching, "auto/text_8003C30C.c"),
            Object(NonMatching, "auto/text_8003C794.c"),
            Object(NonMatching, "auto/text_8003D488.c"),
            Object(NonMatching, "auto/text_8003EE14.c"),
            Object(NonMatching, "auto/text_8003F610.c"),
            Object(NonMatching, "auto/text_80066EF0.c"),
            Object(NonMatching, "auto/text_800672B4.c"),
            Object(NonMatching, "auto/text_80067A8C.c"),
            Object(NonMatching, "auto/text_80079EA8.c"),
            Object(NonMatching, "auto/text_8007B1F4.c"),
            Object(NonMatching, "auto/text_8007B694.c"),
            Object(NonMatching, "auto/text_8007ED18.c"),
            Object(NonMatching, "auto/text_8007FB14.c"),
            Object(NonMatching, "auto/text_80081400.c"),
            Object(NonMatching, "auto/text_800834E8.c"),
            Object(NonMatching, "auto/text_80085968.c"),
            Object(NonMatching, "auto/text_8008CAEC.c"),
            Object(NonMatching, "auto/text_8008E6A4.c"),
            Object(NonMatching, "auto/text_80093758.c"),
            Object(NonMatching, "auto/text_80097064.c"),
            Object(NonMatching, "auto/text_800A68D4.c"),
            Object(NonMatching, "auto/text_800BB618.c"),
            Object(NonMatching, "auto/text_800C2710.c"),
            Object(NonMatching, "auto/text_800DF700.c"),
            Object(NonMatching, "auto/text_800E2B40.c"),
            Object(NonMatching, "auto/text_800E6540.c"),
            Object(NonMatching, "auto/text_800F4720.c"),
            Object(NonMatching, "auto/text_800FD498.c"),
            Object(NonMatching, "auto/text_800FDE38.c"),
            Object(NonMatching, "auto/text_800FE090.c"),
            Object(NonMatching, "auto/text_800FE8C0.c"),
            Object(NonMatching, "auto/text_800FEE30.c"),
            Object(NonMatching, "auto/text_801030DC.c"),
            Object(NonMatching, "auto/text_80103100.c"),
            Object(NonMatching, "auto/text_80104C9C.c"),
            Object(NonMatching, "auto/text_801080B8.c"),
            Object(NonMatching, "auto/text_8010DF44.c"),
            Object(NonMatching, "auto/text_8010FA54.c"),
            Object(NonMatching, "auto/text_801123C8.c"),
            Object(NonMatching, "auto/text_80112C8C.c"),
            Object(NonMatching, "auto/text_80113788.c"),
            Object(NonMatching, "auto/text_80113E98.c"),
            Object(NonMatching, "auto/text_801162B8.c"),
            Object(NonMatching, "auto/text_80117498.c"),
            Object(NonMatching, "auto/text_80119958.c"),
            Object(NonMatching, "auto/text_8011AAB0.c"),
            Object(NonMatching, "auto/text_8011BDAC.c"),
            Object(NonMatching, "auto/text_8011D4B4.c"),
            Object(NonMatching, "auto/text_8011FFB8.c"),
            Object(NonMatching, "auto/text_80120040.c"),
            Object(NonMatching, "auto/text_80120F38.c"),
            Object(NonMatching, "auto/text_80121040.c"),
            Object(NonMatching, "auto/text_801213EC.c"),
            Object(NonMatching, "auto/text_80121DB0.c"),
            Object(NonMatching, "auto/text_80121F34.c"),
            Object(NonMatching, "auto/text_801227D4.c"),
            Object(NonMatching, "auto/text_80123E80.c"),
            Object(NonMatching, "auto/text_8012562C.c"),
            Object(NonMatching, "auto/text_80125830.c"),
            Object(NonMatching, "auto/text_80126EF8.c"),
            Object(NonMatching, "auto/text_80128398.c"),
            Object(NonMatching, "auto/text_80128B18.c"),
            Object(NonMatching, "auto/text_80128C58.c"),
            Object(NonMatching, "auto/text_801296FC.c"),
            Object(NonMatching, "auto/text_8012C910.c"),
            Object(NonMatching, "auto/text_8012DCE8.c"),
            Object(NonMatching, "auto/text_8012F008.c"),
            Object(NonMatching, "auto/text_8012F494.c"),
            Object(NonMatching, "auto/text_801300B4.c"),
            Object(NonMatching, "auto/text_80131EC0.c"),
            Object(NonMatching, "auto/text_801321DC.c"),
            Object(NonMatching, "auto/text_80132AE0.c"),
            Object(NonMatching, "auto/text_80134CC0.c"),
            Object(NonMatching, "auto/text_80134DC0.c"),
            Object(NonMatching, "auto/text_80134FBC.c"),
            Object(NonMatching, "auto/text_8013A884.c"),
            Object(NonMatching, "auto/text_8013C394.c"),
            Object(NonMatching, "auto/text_8013C824.c"),
            Object(NonMatching, "auto/text_8013F584.c"),
            Object(NonMatching, "auto/text_80142224.c"),
            Object(NonMatching, "auto/text_80146890.c"),
            Object(NonMatching, "auto/text_80147834.c"),
            Object(NonMatching, "auto/text_801583D4.c"),
            Object(NonMatching, "auto/text_80158B3C.c"),
            Object(NonMatching, "auto/text_8015945C.c"),
            Object(NonMatching, "auto/text_801597B8.c"),
            Object(NonMatching, "auto/text_8015F8FC.c"),
            Object(NonMatching, "auto/text_801601E0.c"),
            Object(NonMatching, "auto/text_801615EC.c"),
            Object(NonMatching, "auto/text_801675E0.c"),
            Object(NonMatching, "auto/text_801685C8.c"),
            Object(NonMatching, "auto/text_8016A330.c"),
            Object(NonMatching, "auto/text_8016ED88.c"),
            Object(NonMatching, "auto/text_8016FDE0.c"),
            Object(NonMatching, "auto/text_80178EB8.c"),
            Object(NonMatching, "auto/text_8017EC38.c"),
            Object(NonMatching, "auto/text_801826E4.c"),
            Object(NonMatching, "auto/text_801831A8.c"),
            Object(NonMatching, "auto/text_8018330C.c"),
            Object(NonMatching, "auto/text_80183CC0.c"),
            Object(NonMatching, "auto/text_8018A684.c"),
            Object(NonMatching, "auto/text_8018E964.c"),
            Object(NonMatching, "auto/text_8018FAB4.c"),
            Object(NonMatching, "auto/text_801902C0.c"),
            Object(NonMatching, "auto/text_8019169C.c"),
            Object(NonMatching, "auto/text_80191E00.c"),
            Object(NonMatching, "auto/text_80196DF0.c"),
            Object(NonMatching, "auto/text_8019C4F4.c"),
            Object(NonMatching, "auto/text_8019CDC4.c"),
            Object(NonMatching, "auto/text_801A360C.c"),
            Object(NonMatching, "auto/text_801A3944.c"),
            Object(NonMatching, "auto/text_801A7C48.c"),
            Object(NonMatching, "auto/text_801A8CB8.c"),
            Object(NonMatching, "auto/text_801AF7D0.c"),
            Object(NonMatching, "auto/text_801B0710.c"),
            Object(NonMatching, "auto/text_801B2138.c"),
            Object(NonMatching, "auto/text_801B3FC0.c"),
            Object(NonMatching, "auto/text_801B49DC.c"),
            Object(NonMatching, "auto/text_801B69AC.c"),
            Object(NonMatching, "auto/text_801B6C50.c"),
            Object(NonMatching, "auto/text_801B7550.c"),
            Object(NonMatching, "auto/text_801BA65C.c"),
            Object(NonMatching, "auto/text_801BB1A8.c"),
            Object(NonMatching, "auto/text_801BCD70.c"),
            Object(NonMatching, "auto/text_801BE2CC.c"),
            Object(NonMatching, "auto/text_801C0D70.c"),
            Object(NonMatching, "auto/text_801C11F0.c"),
            Object(NonMatching, "auto/text_801C1314.c"),
            Object(NonMatching, "auto/text_801C1440.c"),
            Object(NonMatching, "auto/text_801C151C.c"),
            Object(NonMatching, "auto/text_801C2D40.c"),
            Object(NonMatching, "auto/text_801C5340.c"),
            Object(NonMatching, "auto/text_801C53C4.c"),
            Object(NonMatching, "auto/text_801C5660.c"),
            Object(NonMatching, "auto/text_801CAED4.c"),
            Object(NonMatching, "auto/text_801CB7A0.c"),
            Object(NonMatching, "auto/text_801CC29C.c"),
            Object(NonMatching, "auto/text_801CC8E4.c"),
            Object(NonMatching, "auto/text_801CD2F8.c"),
            Object(NonMatching, "auto/text_801CD8E4.c"),
            Object(NonMatching, "auto/text_801CD970.c"),
            Object(NonMatching, "auto/text_801CE00C.c"),
            Object(NonMatching, "auto/text_801CE4E0.c"),
            Object(NonMatching, "auto/text_801CE594.c"),
            Object(NonMatching, "auto/text_801CE914.c"),
            Object(NonMatching, "auto/text_801CECEC.c"),
            Object(NonMatching, "auto/text_801D0020.c"),
            Object(NonMatching, "auto/text_801D0D50.c"),
            Object(NonMatching, "auto/text_801D0ECC.c"),
            Object(NonMatching, "auto/text_801D2608.c"),
            Object(NonMatching, "auto/text_801D2918.c"),
            Object(NonMatching, "auto/text_801D47D8.c"),
            Object(NonMatching, "auto/text_801D6CEC.c"),
            Object(NonMatching, "auto/text_801D76B4.c"),
            Object(NonMatching, "auto/text_801D77B4.c"),
            Object(NonMatching, "auto/text_801D7DB4.c"),
            Object(NonMatching, "auto/text_801D84E0.c"),
            Object(NonMatching, "auto/text_801DA7C0.c"),
            Object(NonMatching, "auto/text_801DAC6C.c"),
            Object(NonMatching, "auto/text_801DAEAC.c"),
            Object(NonMatching, "auto/text_801DB3F0.c"),
            Object(NonMatching, "auto/text_801DC264.c"),
            Object(NonMatching, "auto/text_801DC758.c"),
            Object(NonMatching, "auto/text_801DD1AC.c"),
            Object(NonMatching, "auto/text_801E1CF8.c"),
            Object(NonMatching, "auto/text_801E331C.c"),
            Object(NonMatching, "auto/text_801E4758.c"),
            Object(NonMatching, "auto/text_801E4A18.c"),
            Object(NonMatching, "auto/text_801E4B0C.c"),
            Object(NonMatching, "auto/text_801E4D54.c"),
            Object(NonMatching, "auto/text_801E7C84.c"),
            Object(NonMatching, "auto/text_801E8EB4.c"),
            Object(NonMatching, "auto/text_801E90BC.c"),
            Object(NonMatching, "auto/text_801E9B54.c"),
            Object(NonMatching, "auto/text_801E9C00.c"),
            Object(NonMatching, "auto/text_801EA6D8.c"),
            Object(NonMatching, "auto/text_801EA8C0.c"),
            Object(NonMatching, "auto/text_801EAB0C.c"),
            Object(NonMatching, "auto/text_801EBA14.c"),
            Object(NonMatching, "auto/text_801ED3DC.c"),
            Object(NonMatching, "auto/text_801ED798.c"),
            Object(NonMatching, "auto/text_801ED968.c"),
            Object(NonMatching, "auto/text_801EE3C0.c"),
            Object(NonMatching, "auto/text_801EE4F0.c"),
            Object(NonMatching, "auto/text_801F3128.c"),
            Object(NonMatching, "auto/text_801F349C.c"),
            Object(NonMatching, "auto/text_801F36D4.c"),
            Object(NonMatching, "auto/text_801F4704.c"),
            Object(NonMatching, "auto/text_801F5778.c"),
            Object(NonMatching, "auto/text_801F5930.c"),
            Object(NonMatching, "auto/text_801F6058.c"),
            Object(NonMatching, "auto/text_801F6204.c"),
            Object(NonMatching, "auto/text_801F6644.c"),
            Object(NonMatching, "auto/text_801F681C.c"),
            Object(NonMatching, "auto/text_801F714C.c"),
            Object(NonMatching, "auto/text_801F75B4.c"),
            Object(NonMatching, "auto/text_801F8448.c"),
            Object(NonMatching, "auto/text_801F856C.c"),
            Object(NonMatching, "auto/text_801FF630.c"),
            Object(NonMatching, "auto/text_801FF698.c"),
            Object(NonMatching, "auto/text_801FFCDC.c"),
            Object(NonMatching, "auto/text_80200544.c"),
            Object(NonMatching, "auto/text_80200A80.c"),
            Object(NonMatching, "auto/text_80203594.c"),
            Object(NonMatching, "auto/text_80204834.c"),
            Object(NonMatching, "auto/text_802049E0.c"),
            Object(NonMatching, "auto/text_80204ABC.c"),
            Object(NonMatching, "auto/text_80204D44.c"),
            Object(NonMatching, "auto/text_802068A0.c"),
            Object(NonMatching, "auto/text_802072E4.c"),
            Object(NonMatching, "auto/text_80207AB8.c"),
            Object(NonMatching, "auto/text_80207B2C.c"),
            Object(NonMatching, "auto/text_80207F00.c"),
            Object(NonMatching, "auto/text_80209264.c"),
            Object(NonMatching, "auto/text_80209640.c"),
            Object(NonMatching, "auto/text_80209CF4.c"),
            Object(NonMatching, "auto/text_8020A008.c"),
            Object(NonMatching, "auto/text_8020AE2C.c"),
            Object(NonMatching, "auto/text_8020B500.c"),
            Object(NonMatching, "auto/text_8020B838.c"),
            Object(NonMatching, "auto/text_8020BC2C.c"),
            Object(NonMatching, "auto/text_8020BCE4.c"),
            Object(NonMatching, "auto/text_8020D65C.c"),
            Object(NonMatching, "auto/text_8020D8C0.c"),
            Object(NonMatching, "auto/text_80210990.c"),
            Object(NonMatching, "auto/text_80210E90.c"),
            Object(NonMatching, "auto/text_80212AC0.c"),
            Object(NonMatching, "auto/text_80212BA0.c"),
            Object(NonMatching, "auto/text_80212F5C.c"),
            Object(NonMatching, "auto/text_80213EE4.c"),
            Object(NonMatching, "auto/text_80214244.c"),
            Object(NonMatching, "auto/text_802142A8.c"),
            Object(NonMatching, "auto/text_802150B8.c"),
            Object(NonMatching, "auto/text_8021515C.c"),
            Object(NonMatching, "auto/text_80215558.c"),
            Object(NonMatching, "auto/text_802157B8.c"),
            Object(NonMatching, "auto/text_80215D38.c"),
            Object(NonMatching, "auto/text_80215E48.c"),
            Object(NonMatching, "auto/text_80216A8C.c"),
            Object(NonMatching, "auto/text_80218020.c"),
            Object(NonMatching, "auto/text_80218F80.c"),
            Object(NonMatching, "auto/text_80219E04.c"),
            Object(NonMatching, "auto/text_8021ACE0.c"),
            Object(NonMatching, "auto/text_8021BCBC.c"),
            Object(NonMatching, "auto/text_8021BFA8.c"),
            Object(NonMatching, "auto/text_8021C848.c"),
            Object(NonMatching, "auto/text_8021CFF8.c"),
            Object(NonMatching, "auto/text_8021D794.c"),
            Object(NonMatching, "auto/text_8021F064.c"),
            Object(NonMatching, "auto/text_8021F1F0.c"),
            Object(NonMatching, "auto/text_8021F914.c"),
            Object(NonMatching, "auto/text_8021FB44.c"),
            Object(NonMatching, "auto/text_80221158.c"),
            Object(NonMatching, "auto/text_8022ADB0.c"),
            Object(NonMatching, "auto/text_8022B130.c"),
            Object(NonMatching, "auto/text_80230B70.c"),
            Object(NonMatching, "auto/text_80230CFC.c"),
            Object(NonMatching, "auto/text_80233BA0.c"),
            Object(NonMatching, "auto/text_80233C08.c"),
            Object(NonMatching, "auto/text_80238430.c"),
            Object(NonMatching, "auto/text_8023A654.c"),
            Object(NonMatching, "auto/text_8023B22C.c"),
            Object(NonMatching, "auto/text_8023B520.c"),
            Object(NonMatching, "auto/text_8023DE58.c"),
            Object(NonMatching, "auto/text_8023E10C.c"),
            Object(NonMatching, "auto/text_8023E45C.c"),
            Object(NonMatching, "auto/text_8023F264.c"),
            Object(NonMatching, "auto/text_8023F984.c"),
            Object(NonMatching, "auto/text_8023FBF0.c"),
            Object(NonMatching, "auto/text_8023FF88.c"),
            Object(NonMatching, "auto/text_80240628.c"),
            Object(NonMatching, "auto/text_80240808.c"),
            Object(NonMatching, "auto/text_802408C0.c"),
            Object(NonMatching, "auto/text_80240AD4.c"),
            Object(NonMatching, "auto/text_80240D50.c"),
            Object(NonMatching, "auto/text_80240ED4.c"),
            Object(NonMatching, "auto/text_8024119C.c"),
            Object(NonMatching, "auto/text_80241284.c"),
            Object(NonMatching, "auto/text_802414D0.c"),
            Object(NonMatching, "auto/text_80241514.c"),
            Object(NonMatching, "auto/text_8024157C.c"),
            Object(NonMatching, "auto/text_80241618.c"),
            Object(NonMatching, "auto/text_802422C4.c"),
            Object(NonMatching, "auto/text_802426E0.c"),
            Object(NonMatching, "auto/text_8024322C.c"),
            Object(NonMatching, "auto/text_80247F0C.c"),
            Object(NonMatching, "auto/text_80248DAC.c"),
            Object(NonMatching, "auto/text_80249068.c"),
            Object(NonMatching, "auto/text_8024B24C.c"),
            Object(NonMatching, "auto/text_8024B9E8.c"),
            Object(NonMatching, "auto/text_8024BB88.c"),
            Object(NonMatching, "auto/text_8024C35C.c"),
            Object(NonMatching, "auto/text_8024C448.c"),
            Object(NonMatching, "auto/text_8024CA0C.c"),
            Object(NonMatching, "auto/text_8024D98C.c"),
            Object(NonMatching, "auto/text_8024E018.c"),
            Object(NonMatching, "auto/text_8024EE0C.c"),
            Object(NonMatching, "auto/text_8024F630.c"),
            Object(NonMatching, "auto/text_8024FF54.c"),
            Object(NonMatching, "auto/text_802517E4.c"),
            Object(NonMatching, "auto/text_80252BAC.c"),
            Object(NonMatching, "auto/text_80256410.c"),
            Object(NonMatching, "auto/text_802573E0.c"),
            Object(NonMatching, "auto/text_802586CC.c"),
            Object(NonMatching, "auto/text_80258880.c"),
            Object(NonMatching, "auto/text_80258BA8.c"),
            Object(NonMatching, "auto/text_80259778.c"),
            Object(NonMatching, "auto/text_8025AAF4.c"),
            Object(NonMatching, "auto/text_8025AEB0.c"),
            Object(NonMatching, "auto/text_8025B218.c"),
            Object(NonMatching, "auto/text_8025B35C.c"),
            Object(NonMatching, "auto/text_8025BDC8.c"),
            Object(NonMatching, "auto/text_8025C79C.c"),
            Object(NonMatching, "auto/text_8025D090.c"),
            Object(NonMatching, "auto/text_8025D6A0.c"),
            Object(NonMatching, "auto/text_8025EDD4.c"),
            Object(NonMatching, "auto/text_8025F418.c"),
            Object(NonMatching, "auto/text_8025F500.c"),
            Object(NonMatching, "auto/text_8025F648.c"),
            Object(NonMatching, "auto/text_8025FCC8.c"),
            Object(NonMatching, "auto/text_80261468.c"),
            Object(NonMatching, "auto/text_8026152C.c"),
            Object(NonMatching, "auto/text_802632A4.c"),
            Object(NonMatching, "auto/text_802635C8.c"),
            Object(NonMatching, "auto/text_802636C4.c"),
            Object(NonMatching, "auto/text_80263848.c"),
            Object(NonMatching, "auto/text_80264410.c"),
            Object(NonMatching, "auto/text_80264768.c"),
            Object(NonMatching, "auto/text_80265D68.c"),
            Object(NonMatching, "auto/text_80267018.c"),
            Object(NonMatching, "auto/text_80267684.c"),
            Object(NonMatching, "auto/text_802684A4.c"),
            Object(NonMatching, "auto/text_80269420.c"),
            Object(NonMatching, "auto/text_8026F9E8.c"),
            Object(NonMatching, "auto/text_8026FC68.c"),
            Object(NonMatching, "auto/text_8027023C.c"),
            Object(NonMatching, "auto/text_802708D0.c"),
            Object(NonMatching, "auto/text_80270948.c"),
            Object(NonMatching, "auto/text_80270A58.c"),
            Object(NonMatching, "auto/text_80270D08.c"),
            Object(NonMatching, "auto/text_80272184.c"),
            Object(NonMatching, "auto/text_8027221C.c"),
            Object(NonMatching, "auto/text_802729F0.c"),
            Object(NonMatching, "auto/text_80276538.c"),
            Object(NonMatching, "auto/text_802771BC.c"),
            Object(NonMatching, "auto/text_80277580.c"),
            Object(NonMatching, "auto/text_8027774C.c"),
            Object(NonMatching, "auto/text_802791AC.c"),
            Object(NonMatching, "auto/text_8027A178.c"),
            Object(NonMatching, "auto/text_8027C6B8.c"),
            Object(NonMatching, "auto/text_8027CB24.c"),
            Object(NonMatching, "auto/text_8027CB9C.c"),
            Object(NonMatching, "auto/text_8027D4F4.c"),
            Object(NonMatching, "auto/text_8027EDDC.c"),
            Object(NonMatching, "auto/text_80280DD8.c"),
            Object(NonMatching, "auto/text_80281A18.c"),
            Object(NonMatching, "auto/text_80281E84.c"),
            Object(NonMatching, "auto/text_8028286C.c"),
            Object(NonMatching, "auto/text_80282AA8.c"),
            Object(NonMatching, "auto/text_80282FC8.c"),
            Object(NonMatching, "auto/text_80283944.c"),
            Object(NonMatching, "auto/text_80283CEC.c"),
            Object(NonMatching, "auto/text_80283D20.c"),
            Object(NonMatching, "auto/text_80284290.c"),
            Object(NonMatching, "auto/text_80284328.c"),
            Object(NonMatching, "auto/text_802848F0.c"),
            Object(NonMatching, "auto/text_80284DD0.c"),
            Object(NonMatching, "auto/text_80285068.c"),
            Object(NonMatching, "auto/text_8028537C.c"),
            Object(NonMatching, "auto/text_80285668.c"),
            Object(NonMatching, "auto/text_802857C8.c"),
            Object(NonMatching, "auto/text_802859B8.c"),
            Object(NonMatching, "auto/text_80285C28.c"),
            Object(NonMatching, "auto/text_8028E1E8.c"),
            Object(NonMatching, "auto/text_8028F890.c"),
            Object(NonMatching, "auto/text_80291B64.c"),
            Object(NonMatching, "auto/text_802922D0.c"),
            Object(NonMatching, "auto/text_802925C4.c"),
            Object(NonMatching, "auto/text_80293760.c"),
            Object(NonMatching, "auto/text_80293B1C.c"),
            Object(NonMatching, "auto/text_80295240.c"),
            Object(NonMatching, "auto/text_802954B8.c"),
            Object(NonMatching, "auto/text_80295584.c"),
            Object(NonMatching, "auto/text_8029B2EC.c"),
            Object(NonMatching, "auto/text_8029B7BC.c"),
            Object(NonMatching, "auto/text_8029BD78.c"),
            Object(NonMatching, "auto/text_8029D490.c"),
            Object(NonMatching, "auto/text_8029D634.c"),
            Object(NonMatching, "auto/text_802A3D80.c"),
            Object(NonMatching, "auto/text_802A4404.c"),
            Object(NonMatching, "auto/text_802A6BC0.c"),
            Object(NonMatching, "auto/text_802A7D3C.c"),
            Object(NonMatching, "auto/text_802A7FCC.c"),
            Object(NonMatching, "auto/text_802A8280.c"),
            Object(NonMatching, "auto/text_802A96AC.c"),
            Object(NonMatching, "auto/text_802AA0B8.c"),
            Object(NonMatching, "auto/text_802AA3C4.c"),
            Object(NonMatching, "auto/text_802AAC5C.c"),
            Object(NonMatching, "auto/text_802AB234.c"),
            Object(NonMatching, "auto/text_802ABCD4.c"),
            Object(NonMatching, "auto/text_802ABDDC.c"),
            Object(NonMatching, "auto/text_802AC09C.c"),
            Object(NonMatching, "auto/text_802AC5EC.c"),
            Object(NonMatching, "auto/text_802AC8AC.c"),
            Object(NonMatching, "auto/text_802ACB58.c"),
            Object(NonMatching, "auto/text_802AF6B0.c"),
            Object(NonMatching, "auto/text_802B0A4C.c"),
            Object(NonMatching, "auto/text_802B1D60.c"),
            Object(NonMatching, "auto/text_802B1EFC.c"),
            Object(NonMatching, "auto/text_802B33AC.c"),
            Object(NonMatching, "auto/text_802B344C.c"),
            Object(NonMatching, "auto/text_802B394C.c"),
            Object(NonMatching, "auto/text_802B3A3C.c"),
            Object(NonMatching, "auto/text_802B3AB4.c"),
            Object(NonMatching, "auto/text_802B67F8.c"),
            Object(NonMatching, "auto/text_802B78F0.c"),
            Object(NonMatching, "auto/text_802B7A3C.c"),
            Object(NonMatching, "auto/text_802B8FDC.c"),
            Object(NonMatching, "auto/text_802B9D0C.c"),
            Object(NonMatching, "auto/text_802B9E20.c"),
            Object(NonMatching, "auto/text_802BA0A8.c"),
            Object(NonMatching, "auto/text_802BA10C.c"),
            Object(NonMatching, "auto/text_802BA9F0.c"),
            Object(NonMatching, "auto/text_802BC88C.c"),
            Object(NonMatching, "auto/text_802BD920.c"),
            Object(NonMatching, "auto/text_802BE3FC.c"),
            Object(NonMatching, "auto/text_802BE628.c"),
            Object(NonMatching, "auto/text_802BED94.c"),
            Object(NonMatching, "auto/text_802BF09C.c"),
            Object(NonMatching, "auto/text_802BF470.c"),
            Object(NonMatching, "auto/text_802C0EE0.c"),
            Object(NonMatching, "auto/text_802C59B0.c"),
            Object(NonMatching, "auto/text_802C7CB8.c"),
            Object(NonMatching, "auto/text_802C8500.c"),
            Object(NonMatching, "auto/text_802C89F8.c"),
            Object(NonMatching, "auto/text_802C9284.c"),
            Object(NonMatching, "auto/text_802C9554.c"),
            Object(NonMatching, "auto/text_802C96E0.c"),
            Object(NonMatching, "auto/text_802CCF10.c"),
            Object(NonMatching, "auto/text_802CDA70.c"),
            Object(NonMatching, "auto/text_802D06BC.c"),
            Object(NonMatching, "auto/text_802D1270.c"),
            Object(NonMatching, "auto/text_802D2F18.c"),
            Object(NonMatching, "auto/text_802D3758.c"),
            Object(NonMatching, "auto/text_802D39B8.c"),
            Object(NonMatching, "auto/text_802D46D8.c"),
            Object(NonMatching, "auto/text_802D49A8.c"),
            Object(NonMatching, "auto/text_802D6A9C.c"),
            Object(NonMatching, "auto/text_802DEE2C.c"),
            Object(NonMatching, "auto/text_802DFA80.c"),
            Object(NonMatching, "auto/text_802E0128.c"),
            Object(NonMatching, "auto/text_802E03EC.c"),
            Object(NonMatching, "auto/text_802E0828.c"),
            Object(NonMatching, "auto/text_802E0AB4.c"),
            Object(NonMatching, "auto/text_802E1BA0.c"),
            Object(NonMatching, "auto/text_802E20D4.c"),
            Object(NonMatching, "auto/text_802E2990.c"),
            Object(NonMatching, "auto/text_802E4108.c"),
            Object(NonMatching, "auto/text_802E43E0.c"),
            Object(NonMatching, "auto/text_802E4D60.c"),
            Object(NonMatching, "auto/text_802E5CA4.c"),
            Object(NonMatching, "auto/text_802E69AC.c"),
            Object(NonMatching, "auto/text_802E6F94.c"),
            Object(NonMatching, "auto/text_802E72A4.c"),
            Object(NonMatching, "auto/text_802E7694.c"),
            Object(NonMatching, "auto/text_802E7700.c"),
            Object(NonMatching, "auto/text_802E79AC.c"),
            Object(NonMatching, "auto/text_802E7DB4.c"),
            Object(NonMatching, "auto/text_802E8E5C.c"),
            Object(NonMatching, "auto/text_802E916C.c"),
            Object(NonMatching, "auto/text_802E9488.c"),
            Object(NonMatching, "auto/text_802EB908.c"),
            Object(NonMatching, "auto/text_802EC234.c"),
            Object(NonMatching, "auto/text_802EC4A8.c"),
            Object(NonMatching, "auto/text_802EC79C.c"),
            Object(NonMatching, "auto/text_802EC894.c"),
            Object(NonMatching, "auto/text_802ECAD4.c"),
            Object(NonMatching, "auto/text_802ED1EC.c"),
            Object(NonMatching, "auto/text_802ED7D8.c"),
            Object(NonMatching, "auto/text_802EEA24.c"),
            Object(NonMatching, "auto/text_802EECB0.c"),
            Object(NonMatching, "auto/text_802EF100.c"),
            Object(NonMatching, "auto/text_802EF4A8.c"),
            Object(NonMatching, "auto/text_802EF530.c"),
            Object(NonMatching, "auto/text_802EF76C.c"),
            Object(NonMatching, "auto/text_802F032C.c"),
            Object(NonMatching, "auto/text_802F3BD4.c"),
            Object(NonMatching, "auto/text_802F3FDC.c"),
            Object(NonMatching, "auto/text_802F45DC.c"),
            Object(NonMatching, "auto/text_802F4880.c"),
            Object(NonMatching, "auto/text_802F4B4C.c"),
            Object(NonMatching, "auto/text_802F5FF4.c"),
            Object(NonMatching, "auto/text_802F6BBC.c"),
            Object(NonMatching, "auto/text_802F9908.c"),
            Object(NonMatching, "auto/text_8030029C.c"),
            Object(NonMatching, "auto/text_803006E8.c"),
            Object(NonMatching, "auto/text_80301D30.c"),
            Object(NonMatching, "auto/text_8030361C.c"),
            Object(NonMatching, "auto/text_80304D64.c"),
            Object(NonMatching, "auto/text_803074A4.c"),
            Object(NonMatching, "auto/text_80308D0C.c"),
            Object(NonMatching, "auto/text_803099FC.c"),
            Object(NonMatching, "auto/text_80309D24.c"),
            Object(NonMatching, "auto/text_8030AAF4.c"),
            Object(NonMatching, "auto/text_8030AC4C.c"),
            Object(NonMatching, "auto/text_8030BDF8.c"),
            Object(NonMatching, "auto/text_8030C058.c"),
            Object(NonMatching, "auto/text_8030E150.c"),
            Object(NonMatching, "auto/text_8030EA00.c"),
            Object(NonMatching, "auto/text_8030FDC0.c"),
            Object(NonMatching, "auto/text_80310A9C.c"),
            Object(NonMatching, "auto/text_80311504.c"),
            Object(NonMatching, "auto/text_80313988.c"),
            Object(NonMatching, "auto/text_80315C80.c"),
            Object(NonMatching, "auto/text_80316E34.c"),
            Object(NonMatching, "auto/text_8031709C.c"),
            Object(NonMatching, "auto/text_803221F4.c"),
            Object(NonMatching, "auto/text_803273E0.c"),
            Object(NonMatching, "auto/text_80328AC8.c"),
            Object(NonMatching, "auto/text_803291D4.c"),
            Object(NonMatching, "auto/text_8032D534.c"),
            Object(NonMatching, "auto/text_8033571C.c"),
            Object(NonMatching, "auto/text_80336294.c"),
            Object(NonMatching, "auto/text_803373B0.c"),
            Object(NonMatching, "auto/text_80338AE0.c"),
            Object(NonMatching, "auto/text_8033C0E0.c"),
            Object(NonMatching, "auto/text_8033D4AC.c"),
            Object(NonMatching, "auto/text_8033F4A8.c"),
            Object(NonMatching, "auto/text_8033F748.c"),
            Object(NonMatching, "auto/text_80340650.c"),
            Object(NonMatching, "auto/text_80340BC8.c"),
            Object(NonMatching, "auto/text_80347EF0.c"),
            Object(NonMatching, "auto/text_80347F88.c"),
            Object(NonMatching, "auto/text_80348218.c"),
            Object(NonMatching, "auto/text_80349628.c"),
            Object(NonMatching, "auto/text_80349B14.c"),
            Object(NonMatching, "auto/text_8034A380.c"),
            Object(NonMatching, "auto/text_8034A800.c"),
            Object(NonMatching, "auto/text_8034DBF4.c"),
            Object(NonMatching, "auto/text_80351F24.c"),
            Object(NonMatching, "auto/text_803524C8.c"),
            Object(NonMatching, "auto/text_8035286C.c"),
            Object(NonMatching, "auto/text_80354B2C.c"),
            Object(NonMatching, "auto/text_80356268.c"),
            Object(NonMatching, "auto/text_80357938.c"),
            Object(NonMatching, "auto/text_80357E48.c"),
            Object(NonMatching, "auto/text_803581AC.c"),
            Object(NonMatching, "auto/text_8035BE00.c"),
            Object(NonMatching, "auto/text_8035C15C.c"),
            Object(NonMatching, "auto/text_8035C4B8.c"),
            Object(NonMatching, "auto/text_8035D6C4.c"),
            Object(NonMatching, "auto/text_8035DAD8.c"),
            Object(NonMatching, "auto/text_8035E238.c"),
            Object(NonMatching, "auto/text_8035E5DC.c"),
            Object(NonMatching, "auto/text_8035E93C.c"),
            Object(NonMatching, "auto/text_8035EE30.c"),
            Object(NonMatching, "auto/text_803613D0.c"),
            Object(NonMatching, "auto/text_8036335C.c"),
            Object(NonMatching, "auto/text_80363F7C.c"),
            Object(NonMatching, "auto/text_80364900.c"),
            Object(NonMatching, "auto/text_80364F00.c"),
            Object(NonMatching, "auto/text_80365220.c"),
            Object(NonMatching, "auto/text_803676CC.c"),
            Object(NonMatching, "auto/text_8036B018.c"),
            Object(NonMatching, "auto/text_8036C8F4.c"),
            Object(NonMatching, "auto/text_8036D91C.c"),
            Object(NonMatching, "auto/text_8036DDCC.c"),
            Object(NonMatching, "auto/text_8036E5E4.c"),
            Object(NonMatching, "auto/text_803703C8.c"),
            Object(NonMatching, "auto/text_80372EA8.c"),
            Object(NonMatching, "auto/text_8037691C.c"),
            Object(NonMatching, "auto/text_80378D94.c"),
            Object(NonMatching, "auto/text_80379F84.c"),
            Object(NonMatching, "auto/text_8037ADD8.c"),
            Object(NonMatching, "auto/text_8037B374.c"),
            Object(NonMatching, "auto/text_8037B488.c"),
            Object(NonMatching, "auto/text_8037D7E4.c"),
            Object(NonMatching, "auto/text_8037DD38.c"),
            Object(NonMatching, "auto/text_8037EB0C.c"),
            Object(NonMatching, "auto/text_80383E2C.c"),
            Object(NonMatching, "auto/text_803846A4.c"),
            Object(NonMatching, "auto/text_8038FA54.c"),
            Object(NonMatching, "auto/text_80390818.c"),
            Object(NonMatching, "auto/text_80390B64.c"),
            Object(NonMatching, "auto/text_80394194.c"),
            Object(NonMatching, "auto/text_8039427C.c"),
            Object(NonMatching, "auto/text_803944C8.c"),
            Object(NonMatching, "auto/text_8039A510.c"),
            Object(NonMatching, "auto/text_8039C258.c"),
            Object(NonMatching, "auto/text_8039D30C.c"),
            Object(NonMatching, "auto/text_8039FB28.c"),
            Object(NonMatching, "auto/text_8039FE54.c"),
            Object(NonMatching, "auto/text_803A3484.c"),
            Object(NonMatching, "auto/text_803A65EC.c"),
            Object(NonMatching, "auto/text_803A85E4.c"),
            Object(NonMatching, "auto/text_803B3358.c"),
            Object(NonMatching, "auto/text_803B7B90.c"),
            Object(NonMatching, "auto/text_803B89D0.c"),
            Object(NonMatching, "auto/text_803B8C74.c"),
            Object(NonMatching, "auto/text_803BACF8.c"),
            Object(NonMatching, "auto/text_803CE4B0.c"),
            Object(NonMatching, "auto/text_803D2FFC.c"),
            Object(NonMatching, "auto/text_803D6618.c"),
            Object(NonMatching, "auto/text_803D6D00.c"),
            Object(NonMatching, "auto/text_803D6D74.c"),
            Object(NonMatching, "auto/text_803DAC3C.c"),
            Object(NonMatching, "auto/text_803DD19C.c"),
            Object(NonMatching, "auto/text_803DD3DC.c"),
            Object(NonMatching, "auto/text_803DD760.c"),
            Object(NonMatching, "auto/text_803DD8E8.c"),
            Object(NonMatching, "auto/text_803E2A0C.c"),
            Object(NonMatching, "auto/text_803E3548.c"),
            Object(NonMatching, "auto/text_803E3C80.c"),
            Object(NonMatching, "auto/text_803E4308.c"),
            Object(NonMatching, "auto/text_803E45FC.c"),
            Object(NonMatching, "auto/text_803E6A28.c"),
            Object(NonMatching, "auto/text_803F1C5C.c"),
            Object(NonMatching, "auto/text_803F2580.c"),
            Object(NonMatching, "auto/text_803F2B48.c"),
            Object(NonMatching, "auto/text_803F32E8.c"),
            Object(NonMatching, "auto/text_8040305C.c"),
            Object(NonMatching, "auto/text_8040336C.c"),
            Object(NonMatching, "auto/text_80403E24.c"),
            Object(NonMatching, "auto/text_80404270.c"),
            Object(NonMatching, "auto/text_8040E278.c"),
            Object(NonMatching, "auto/text_8040E700.c"),
            Object(NonMatching, "auto/text_8040F474.c"),
            Object(NonMatching, "auto/text_8041499C.c"),
            Object(NonMatching, "auto/text_80414F6C.c"),
            Object(NonMatching, "auto/text_80427F34.c"),
            Object(NonMatching, "auto/text_8042828C.c"),
            Object(NonMatching, "auto/text_8042E780.c"),
            Object(NonMatching, "auto/text_8042EB14.c"),
            Object(NonMatching, "auto/text_804310BC.c"),
            Object(NonMatching, "auto/text_8043824C.c"),
            Object(NonMatching, "auto/text_804389C8.c"),
            Object(NonMatching, "auto/text_80438E10.c"),
            Object(NonMatching, "auto/text_80439AB0.c"),
            Object(NonMatching, "auto/text_8043A0E8.c"),
            Object(NonMatching, "auto/text_8043CEA0.c"),
            Object(NonMatching, "auto/text_8044148C.c"),
            Object(NonMatching, "auto/text_8044172C.c"),
            Object(NonMatching, "auto/text_80441778.c"),
            Object(NonMatching, "auto/text_80443494.c"),
            Object(NonMatching, "auto/text_804435B8.c"),
            Object(NonMatching, "auto/text_80443688.c"),
            Object(NonMatching, "auto/text_8044BDCC.c"),
            Object(NonMatching, "auto/text_8044C028.c"),
            Object(NonMatching, "auto/text_8044CB00.c"),
            Object(NonMatching, "auto/text_8044D290.c"),
            Object(NonMatching, "auto/text_8044F664.c"),
            Object(NonMatching, "auto/text_80453AF8.c"),
            Object(NonMatching, "auto/text_8045560C.c"),
            Object(NonMatching, "auto/text_80455A74.c"),
            Object(NonMatching, "auto/text_80456154.c"),
            Object(NonMatching, "auto/text_80457840.c"),
            Object(NonMatching, "auto/text_80457C08.c"),
            Object(NonMatching, "auto/text_80457DFC.c"),
            Object(NonMatching, "auto/text_80457F60.c"),
            Object(NonMatching, "auto/text_8045873C.c"),
            Object(NonMatching, "auto/text_8045A6F4.c"),
            Object(NonMatching, "auto/text_8045AD30.c"),
            Object(NonMatching, "auto/text_8045B010.c"),
            Object(NonMatching, "auto/text_8045B6F0.c"),
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)

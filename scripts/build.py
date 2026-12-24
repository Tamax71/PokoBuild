#!/usr/bin/env python3
"""Build one native PokoBuild library; pack.py assembles the verified package."""
from pathlib import Path
import argparse, os, shutil, subprocess, hashlib, platform

ROOT = Path(__file__).resolve().parents[1]
PLATFORMS = {
    "windows-x64": "mod.dll",
    "linux-x64": "mod.so",
    "linux-arm64": "mod.so",
    "android-arm64": "mod.so",
    "macos-arm64": "mod.dylib",
}
WINDOWS_SHA = "5ba1456be353fddff938cea435aa03a44580f00a57d5619d200ffadfa7c0264a"
COMMON = ["-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
          "-ffreestanding", "-fno-builtin", "-fno-stack-protector",
          "-Icompat", "-Ivendor/modtopia/sdk/include"]

def run(*args):
    print("+", *map(str, args), flush=True)
    subprocess.run([str(x) for x in args], cwd=ROOT, check=True)

def require(name):
    path = shutil.which(name)
    if not path:
        raise SystemExit(f"Missing compiler/tool: {name}")
    return path

def main():
    p = argparse.ArgumentParser()
    p.add_argument("platform", choices=PLATFORMS)
    p.add_argument("--cc", help="C compiler path; default: clang (Linux x64 also accepts gcc)")
    p.add_argument("--rebuild-windows", action="store_true", help="Recompile instead of keeping the previously tested Windows binary")
    p.add_argument("--ndk", help="Android NDK installation directory")
    args = p.parse_args()
    plat = args.platform
    output = ROOT / "bin" / plat / PLATFORMS[plat]
    output.parent.mkdir(parents=True, exist_ok=True)
    if plat == "windows-x64" and not args.rebuild_windows:
        verified = ROOT / "validated/windows-x64/mod.dll"
        if hashlib.sha256(verified.read_bytes()).hexdigest() != WINDOWS_SHA:
            raise SystemExit("Previously validated Windows binary checksum mismatch")
        shutil.copyfile(verified, output)
        print("Previously tested Windows 1.2.1 code retained verbatim:", output)
        return
    if output.exists():
        output.unlink()
    if plat == "windows-x64":
        cc = args.cc or require("clang")
        linker = require("lld-link")
        obj = output.with_suffix(".obj")
        run(cc, "-target", "x86_64-pc-windows-msvc", *COMMON, "-c", "mod.c", "-o", obj)
        run(linker, "/dll", "/noentry", "/nodefaultlib", f"/out:{output}", obj)
        obj.unlink()
    elif plat == "linux-x64":
        cc = args.cc or require("clang")
        run(cc, *COMMON, "-fPIC", "-fvisibility=hidden", "-shared", "-nostdlib",
            "-Wl,--no-undefined", "-Wl,-z,relro,-z,now", "mod.c", "-o", output)
    elif plat == "linux-arm64":
        native_arm = platform.system() == "Linux" and platform.machine() in ("aarch64", "arm64")
        cc = args.cc or require("gcc" if native_arm else "clang")
        target = [] if native_arm else ["--target=aarch64-linux-gnu", "-fuse-ld=lld"]
        run(cc, *target, "-mno-outline-atomics",
            *COMMON, "-fPIC", "-fvisibility=hidden", "-shared", "-nostdlib",
            "-Wl,--no-undefined", "-Wl,-z,relro,-z,now", "mod.c", "-o", output)
    elif plat == "android-arm64":
        ndk = args.ndk or os.getenv("ANDROID_NDK_LATEST_HOME") or os.getenv("ANDROID_NDK_HOME")
        if not ndk:
            raise SystemExit("Android NDK r27+ is required")
        compiler = Path(ndk) / "toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android30-clang"
        if not compiler.is_file():
            raise SystemExit(f"NDK compiler not found: {compiler}")
        run(str(compiler), "-mno-outline-atomics", *COMMON, "-fPIC", "-fvisibility=hidden",
            "-shared", "-nostdlib", "-Wl,--no-undefined", "-Wl,-z,relro,-z,now",
            "mod.c", "-o", output)
    elif plat == "macos-arm64":
        cc = args.cc or require("clang")
        run(cc, "-arch", "arm64", "-mmacosx-version-min=11.0", *COMMON,
            "-fPIC", "-fvisibility=hidden", "-dynamiclib", "-Wl,-undefined,error",
            "-Wl,-install_name,@rpath/mod.dylib", "mod.c", "-o", output)
        # Apple Silicon needs a valid signature, even for locally built code.
        run(require("codesign"), "--force", "--sign", "-", output)
        run(require("codesign"), "--verify", "--strict", output)
    print("Built", output)
if __name__ == "__main__":
    main()

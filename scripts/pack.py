#!/usr/bin/env python3
"""Pack only real native libraries. Universal packaging refuses missing targets."""
from pathlib import Path
import argparse, hashlib, re, struct, tomllib, zipfile
from build import ROOT, PLATFORMS, WINDOWS_SHA

def assert_binary(platform, data):
    if platform.startswith("windows"):
        assert data[:2] == b"MZ"
        pe = struct.unpack_from("<I", data, 0x3c)[0]
        assert data[pe:pe+4] == b"PE\0\0"
        machine = struct.unpack_from("<H", data, pe+4)[0]
        characteristics = struct.unpack_from("<H", data, pe+22)[0]
        assert machine == 0x8664 and characteristics & 0x2000
        assert hashlib.sha256(data).hexdigest() == WINDOWS_SHA, "Windows payload differs from verified original"
    elif platform.startswith("macos"):
        assert data[:4] == b"\xcf\xfa\xed\xfe"
        cpu, subtype, kind = struct.unpack_from("<III", data, 4)
        assert cpu == 0x0100000c and kind == 6, (cpu, subtype, kind)
    else:
        assert data[:6] == b"\x7fELF\x02\x01"
        kind, machine = struct.unpack_from("<HH", data, 16)
        assert kind == 3 and machine == (62 if platform == "linux-x64" else 183)
    for symbol in (b"mod_init\0", b"modtopia_api_version\0"):
        assert symbol in data, (platform, symbol)

def main():
    p = argparse.ArgumentParser()
    p.add_argument("--out", type=Path, default=ROOT / "dist")
    p.add_argument("--partial-x64", action="store_true", help="Explicitly create Windows/Linux x64 only; never mark it universal")
    args = p.parse_args()
    targets = ["windows-x64", "linux-x64"] if args.partial_x64 else list(PLATFORMS)
    original = (ROOT / "mod.toml").read_text(encoding="utf-8")
    manifest = re.sub(r'^platforms = .*$', 'platforms = [' + ', '.join(f'"{x}"' for x in targets) + ']', original, flags=re.M)
    meta = tomllib.loads(manifest)
    assert meta["platforms"] == targets and meta["id"] == "pokopia_builder"
    assert len(meta["hooks"]["3.0.0"]) == 9 and len(meta["settings"]) == 3
    files = {"mod.toml": manifest.encode()}
    for platform in targets:
        path = f"bin/{platform}/{PLATFORMS[platform]}"
        data = (ROOT / path).read_bytes()
        assert_binary(platform, data)
        files[path] = data
    for path in ("LICENSE", "third-party/PACE-LICENSE", "third-party/SDK-LICENSE", "README.txt"):
        files[path] = (ROOT / path).read_bytes()
    if args.partial_x64:
        files["README.txt"] = files["README.txt"].replace(
            b"PACKAGE=universal", b"PACKAGE=windows-x64,linux-x64")
    args.out.mkdir(parents=True, exist_ok=True)
    suffix = "-Windows-Linux-x64" if args.partial_x64 else ""
    out = args.out / f'PokoBuild-{meta["version"]}{suffix}.pkmod'
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, allowZip64=False) as z:
        for name, data in files.items():
            info = zipfile.ZipInfo(name, (2026, 12, 23, 0, 0, 0))
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o100644 << 16
            z.writestr(info, data)
    with zipfile.ZipFile(out) as z:
        assert z.testzip() is None and set(z.namelist()) == set(files)
        for name, data in files.items():
            assert z.read(name) == data
    print(out, hashlib.sha256(out.read_bytes()).hexdigest())
if __name__ == "__main__":
    main()

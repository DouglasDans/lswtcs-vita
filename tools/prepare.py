"""Assemble a personal install kit without uploading any files."""

import argparse
import re
import shutil
import struct
import zlib
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile

from manifest import ANDROID, FILES

CORE = {"eboot.bin", "sce_sys/param.sfo"}
BANK = "gxp/programs.bin"


def shader_bank(files):
    """Bundle verified named programs for one sequential read at startup."""
    entries = []
    for path, binary in files.items():
        if not path.endswith(".gxp") or path in (
            "gxp/dummy_vp.gxp",
            "gxp/dummy_fp.gxp",
        ):
            continue
        name = Path(path).stem
        if (
            not re.fullmatch("[0-9A-F]{16}", name)
            or path != f"gxp/{name[0]}/{name}.gxp"
        ):
            raise ValueError("Unexpected shader path")
        if len(binary) < 12 or binary[:4] != b"GXP\0":
            raise ValueError("Invalid shader")
        length = struct.unpack_from("<I", binary, 8)[0]
        if length < 12 or not 0 <= len(binary) - length <= 3:
            raise ValueError("Invalid shader size")
        entries.append((int(name, 16), binary))
    if not 0 < len(entries) <= 1024:
        raise ValueError("Invalid shader count")
    table = bytearray()
    data = bytearray()
    start = 16 + 16 * len(entries)
    for key, binary in sorted(entries):
        table.extend(struct.pack("<QII", key, start + len(data), len(binary)))
        data.extend(binary)
        data.extend(bytes(-len(binary) % 4))
    payload = table + data
    if len(payload) + 16 > 512 * 1024:
        raise ValueError("Shader bank exceeds loader limit")
    return (
        struct.pack(
            "<4sIII", b"GXB1", len(entries), 16 + len(payload), zlib.crc32(payload)
        )
        + payload
    )


def verify_file(path, name):
    size, digest = ANDROID[name]
    if not path.is_file() or path.stat().st_size != size:
        raise ValueError(f"Missing or wrong size: {name}")
    h = sha256()
    with path.open("rb") as src:
        for block in iter(lambda: src.read(1024 * 1024), b""):
            h.update(block)
    if h.hexdigest() != digest:
        raise ValueError(f"Different Android build: {name}")


def resources(archive, wanted):
    if archive.is_dir():
        for key in wanted:
            path = archive / key
            if path.stat().st_size > 4 * 1024 * 1024:
                raise ValueError(f"Oversized file: {key}")
            yield key, path.read_bytes()
    else:
        with ZipFile(archive) as z:
            if len(set(z.namelist())) != len(z.namelist()):
                raise ValueError("Duplicate archive names")
            for key in wanted:
                if z.getinfo(key).file_size > 4 * 1024 * 1024:
                    raise ValueError(f"Oversized entry: {key}")
                yield key, z.read(key)


def assemble(loader, base):
    files = dict(resources(loader, CORE))
    files.update(resources(base, FILES.keys() - CORE - {BANK}))
    files[BANK] = shader_bank(files)
    for name, expected in FILES.items():
        if sha256(files[name]).hexdigest() != expected:
            raise ValueError(f"Unexpected port resource: {name}")
    return files


def stage_data(android, data):
    if android.is_dir():
        for name in ANDROID:
            verify_file(android / name, name)
            shutil.copyfile(android / name, data / name)
    else:
        with ZipFile(android) as z:
            for name, (size, _) in ANDROID.items():
                entries = [
                    e for e in z.infolist() if e.filename in (name, "lswtcs/" + name)
                ]
                if len(entries) != 1 or entries[0].file_size != size:
                    raise ValueError(f"Missing, duplicate or wrong size: {name}")
                with z.open(entries[0]) as src, (data / name).open("xb") as dst:
                    shutil.copyfileobj(src, dst, 1024 * 1024)
    for name in ANDROID:
        verify_file(data / name, name)


def prepare(loader, base, android, output):
    if output.exists():
        raise FileExistsError(f"Choose a new output directory: {output}")
    files = assemble(loader, base)
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as temp:
        kit = Path(temp) / "kit"
        data = kit / "ux0" / "data" / "lswtcs"
        data.mkdir(parents=True)
        stage_data(android, data)
        package = kit / "Lego-Star-Wars-TCS-00.82.vpk"
        with ZipFile(package, "x", ZIP_DEFLATED) as z:
            for name, content in sorted(files.items()):
                z.writestr(name, content)
        with ZipFile(package) as z:
            if set(z.namelist()) != set(FILES) or any(
                z.read(k) != files[k] for k in FILES
            ):
                raise ValueError("VPK validation failed")
        kit.rename(output)
    print(
        f"Verified {len(files)} VPK files and {len(ANDROID)} Android files in {output}"
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--loader", type=Path, default=Path("dist/VitaLab-00.82-loader.vpk")
    )
    parser.add_argument(
        "--base", type=Path, required=True, help="Existing port VPK or LSWCS0000 folder"
    )
    parser.add_argument(
        "--android",
        type=Path,
        required=True,
        help="Folder or ZIP with the five Android files",
    )
    parser.add_argument(
        "--out", dest="output", type=Path, default=Path("dist/private-kit")
    )
    from zipfile import BadZipFile

    try:
        prepare(**vars(parser.parse_args()))
    except (OSError, ValueError, KeyError, BadZipFile) as exc:
        parser.error(str(exc))

"""Exercise the loader and mixer logic on the host and an isolated Vita3K profile."""

import argparse
import hashlib
import os
import re
import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
PORT = ROOT
AUDIO = ROOT / "sdk/softfp"


def sources():
    paths = sorted((PORT / "tests").glob("test_*.c")) + sorted(
        AUDIO.glob("test_*.c")
    )
    if not paths or len(paths) != len({p.stem for p in paths}):
        raise RuntimeError("Missing tests or duplicate names")
    return paths


def host(build):
    for src in sources():
        exe = build / src.stem
        subprocess.run(
            [
                "cc",
                "-std=c11",
                "-Wall",
                "-Wextra",
                "-Werror",
                "-fsanitize=address,undefined",
                str(src),
                "-lm",
                "-lz",
                "-o",
                str(exe),
            ],
            check=True,
        )
        subprocess.run([str(exe)], check=True, timeout=20)
        print("Host PASS", src.stem, flush=True)


def emulate(build, bindings=False):
    app = Path(
        os.getenv(
            "VITA3K_BIN",
            str(Path.home() / "Applications/Vita3K.app/Contents/MacOS/Vita3K"),
        )
    )
    if not app.is_file():
        raise RuntimeError("Set VITA3K_BIN to the Vita3K executable")
    image = re.search(r"^image=(\S+)$", (PORT / "build.sh").read_text(), re.MULTILINE)[
        1
    ]
    subprocess.run(
        [
            "docker",
            "run",
            "--rm",
            "--platform",
            "linux/arm64",
            "--network",
            "none",
            "-v",
            f"{PORT}/tests:/loader/tests:ro",
            "-v",
            f"{PORT}/source:/loader/source:ro",
            "-v",
            f"{PORT}/lib/so_util:/loader/lib/so_util:ro",
            "-e",
            f"CHECK_BINDINGS={int(bindings)}",
            "-v",
            f"{AUDIO}:/audio:ro",
            "-v",
            f"{build}:/out",
            "-v",
            f"{ROOT}/tools/test-vita-arm.sh:/runner.sh:ro",
            image,
            "sh",
            "/runner.sh",
        ],
        check=True,
    )
    home = build / "home"
    home.mkdir()
    env = dict(os.environ, HOME=str(home), CFFIXED_USER_HOME=str(home))
    # Vita3K validates the title ID in its default profile before parsing -c.
    profile = home / "Library/Application Support/Vita3K/Vita3K"
    fs = profile / "fs"
    record = fs / "ux0/data/vitalab-results.txt"
    record.parent.mkdir(parents=True)
    expected = [p.stem for p in sources()]
    if bindings:
        library = (ROOT / "lswtcs/libTTapp.so").read_bytes()
        if hashlib.sha256(library).hexdigest() != (
            "fa198ed40030fde90829b6e0bb12a4b7490b25c5bfd75fbca2b1bb092cf3d528"
        ):
            raise RuntimeError("Unsupported Android library for binding checks")
        (record.parent / "bindings.bin").write_bytes(library)
        expected.append("binding_check")
    dest = fs / "ux0/app/VLABTEST1"
    (dest / "sce_sys").mkdir(parents=True)
    shutil.copyfile(build / "eboot.bin", dest / "eboot.bin")
    shutil.copyfile(build / "param.sfo", dest / "sce_sys/param.sfo")
    config = profile / "config.yml"
    config.write_text(
        f'pref-path: "{fs}"\ninitial-setup: true\nuser-id: "00"\nuser-auto-connect: true\naudio-volume: 0\n'
    )
    with (ROOT / "logs/arm-emulator.log").open("w") as log:
        result = subprocess.run(
            [
                str(app),
                "--frontend",
                "sdl",
                "-z",
                "-f",
                "-w",
                "-c",
                str(config),
                "-r",
                "VLABTEST1",
            ],
            check=False,
            env=env,
            cwd=build,
            stdout=log,
            stderr=log,
            timeout=45,
        )
    lines = record.read_text().splitlines() if record.is_file() else []
    print("\n".join(lines))
    passed = [line[5:] for line in lines if line.startswith("PASS ")]
    if (
        result.returncode
        or lines[-1:] != ["ALL OK"]
        or sorted(passed) != sorted(expected)
    ):
        raise RuntimeError("Incomplete ARM run. Check logs/arm-emulator.log")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--arm", action="store_true", help="Also run the tests in Vita3K on macOS"
    )
    parser.add_argument(
        "--bindings",
        action="store_true",
        help="Include ARM checks against local lswtcs/libTTapp.so",
    )
    opts = parser.parse_args()
    (ROOT / "work").mkdir(exist_ok=True)
    (ROOT / "logs").mkdir(exist_ok=True)
    with TemporaryDirectory(prefix="port-tests-", dir=ROOT / "work") as temp:
        host(Path(temp))
        if opts.arm or opts.bindings:
            emulate(Path(temp), opts.bindings)


if __name__ == "__main__":
    main()

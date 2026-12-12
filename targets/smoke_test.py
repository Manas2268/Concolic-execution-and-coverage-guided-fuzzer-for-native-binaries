import subprocess
from pathlib import Path


BIN_DIR = Path(__file__).parent / "bin"


def run_target(name: str, data: bytes) -> subprocess.CompletedProcess[bytes]:
    return subprocess.run(
        [str(BIN_DIR / name)],
        input=data,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
    )


def main() -> None:
    valid_magic = b"HYBR\x04\x00DATA"
    valid_payload = b"test"
    checksum = 0
    for byte in valid_payload:
        checksum ^= byte
    valid_checksum = bytes((len(valid_payload), checksum)) + valid_payload

    cases = (
        ("01_magic_header", valid_magic),
        ("02_checksum_parser", valid_checksum),
    )
    for name, sample in cases:
        result = run_target(name, sample)
        if result.returncode != 0:
            raise SystemExit(
                f"{name} rejected its valid smoke-test sample "
                f"(exit {result.returncode})"
            )
        print(f"PASS {name}: valid sample accepted")


if __name__ == "__main__":
    main()

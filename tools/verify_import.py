#!/usr/bin/env python3
"""Verify the byte-for-byte provenance of the reduced upstream import."""
import csv
import hashlib
from pathlib import Path

root = Path(__file__).resolve().parents[1]
with (root / "UPSTREAM-FILES.tsv").open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
assert rows, "No upstream entries"
paths = set()
for row in rows:
    rel = row["import_path"]
    assert rel not in paths, rel
    paths.add(rel)
    p = root / rel
    data = p.read_bytes()
    assert not data.startswith(b"version https://git-lfs.github.com/spec/v1\n"), rel
    assert hashlib.sha256(data).hexdigest() == row["sha256"], f"SHA-256 mismatch: {rel}"
    git_blob = f"blob {len(data)}\0".encode() + data
    assert hashlib.sha1(git_blob).hexdigest() == row["git_blob_sha1"], f"Git blob mismatch: {rel}"
assert not (root / ".gitmodules").exists(), "Unexpected Git submodules"
print(f"UPSTREAM_IMPORT_PASS ({len(paths)} files)")

#!/usr/bin/env python3
"""Refresh the Payload Manager catalog from GitHub's published stable release."""
import hashlib
import json
import re
import subprocess
import tempfile
from pathlib import Path

REPO = "porhe911/Common-FPS-for-PS5"
ROOT = Path(__file__).resolve().parents[1]
PATH = ROOT / "repo.json"

def gh(*args):
    return subprocess.check_output(["gh", *args], text=True)

def version_key(tag):
    if not re.fullmatch(r"v[0-9]+\.[0-9]+\.[0-9]+", tag):
        raise ValueError(f"Not a stable semantic version: {tag}")
    return tuple(map(int, tag[1:].split(".")))

def main():
    release = json.loads(gh("api", f"repos/{REPO}/releases/latest"))
    tag = release["tag_name"]
    version = version_key(tag)
    if release["draft"] or release["prerelease"]:
        raise ValueError("Refusing non-public or pre-release payload")
    filename = f"Common_FPS_PS5_{tag}.elf"
    assets = [a for a in release["assets"] if a["name"] == filename]
    if len(assets) != 1 or assets[0]["state"] != "uploaded":
        raise ValueError("Expected exactly one uploaded standalone ELF")
    asset = assets[0]
    url = f"https://github.com/{REPO}/releases/download/{tag}/{filename}"
    if asset["browser_download_url"] != url:
        raise ValueError("Unexpected download URL")
    digest = asset.get("digest", "")
    if not re.fullmatch(r"sha256:[0-9a-f]{64}", digest):
        raise ValueError("Missing or invalid GitHub SHA-256")
    catalog = json.loads(PATH.read_text(encoding="utf-8"))
    if len(catalog["payloads"]) != 1 or catalog["payloads"][0]["id"] != "common-fps":
        raise ValueError("Unexpected catalog identity")
    entry = catalog["payloads"][0]
    old = version_key(entry["version"])
    if version < old:
        raise ValueError("Refusing automatic downgrade")
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(["gh", "release", "download", tag, "--repo", REPO,
                        "--pattern", filename, "--dir", tmp], check=True)
        data = (Path(tmp) / filename).read_bytes()
        if len(data) != asset["size"] or not data.startswith(b"\x7fELF"):
            raise ValueError("ELF size or magic mismatch")
        if hashlib.sha256(data).hexdigest() != digest[7:]:
            raise ValueError("SHA-256 mismatch")
    entry.update(filename=filename, url=url, version=tag,
                 last_update=release["published_at"][:10], checksum=digest[7:])
    output = json.dumps(catalog, indent=2, ensure_ascii=False) + "\n"
    if PATH.read_text(encoding="utf-8") != output:
        pending = PATH.with_suffix(".json.tmp")
        pending.write_text(output, encoding="utf-8")
        pending.replace(PATH)
    print(f"Verified published {tag}: {filename}, {digest}")

if __name__ == "__main__":
    main()

#!/usr/bin/env python3

###
# Uploads the objdiff progress report of a published commit to ByteMatch
# (https://bytematch.dev/TechLovin/zelda-four-swords-decomp). CI cannot build the
# report, since the build needs the original main.dol, so it is sent from here.
# Only report.json is sent, never the DOL.
#
# Usage:
#   python3 tools/upload_report.py [--dry-run]
#
# The token is the project's upload token from https://bytematch.dev (manage page). It is
# read from $BYTEMATCH_TOKEN, or from ~/.config/bytematch/<repository name>.token.
# Fetches the commit (default: the tip of main) from GitHub and builds it in a temporary
# folder, so the report always describes what is public, and work in this folder is not
# touched. The DOL and the tool paths (the last `python configure.py` run) come from here.
###

import argparse
import gzip
import json
import os
import re
import shlex
import subprocess
import sys
import tempfile
import urllib.error
import urllib.parse
import urllib.request

script_dir = os.path.dirname(os.path.realpath(__file__))
root_dir = os.path.abspath(os.path.join(script_dir, ".."))

PROJECT = "TechLovin/zelda-four-swords-decomp"
REPO = f"https://github.com/{PROJECT}.git"
SITE = "https://bytematch.dev"

TOKEN_FILE = os.path.join(
    os.environ.get("XDG_CONFIG_HOME") or os.path.expanduser("~/.config"), "bytematch", PROJECT.split("/")[1] + ".token"
)


def read_token() -> str:
    token = os.environ.get("BYTEMATCH_TOKEN", "")
    if not token and os.path.exists(TOKEN_FILE):
        with open(TOKEN_FILE, encoding="utf-8") as f:
            token = f.read()
    return token.strip()


def configure_args(root: str) -> list:
    """Arguments of the last configure.py run, with local paths made absolute."""
    try:
        with open(os.path.join(root, "build.ninja"), encoding="utf-8") as f:
            # ninja continues long lines with a trailing "$"
            text = re.sub(r"\$\n\s*", "", f.read())
    except FileNotFoundError:
        sys.exit("No build.ninja: run python configure.py first.")
    match = re.search(r"^configure_args = ?(.*)$", text, re.M)
    args = shlex.split(match.group(1)) if match else []
    return [
        os.path.join(root, a) if not a.startswith("-") and os.path.exists(os.path.join(root, a)) else a for a in args
    ]


def run(tree: str, *command: str) -> str:
    result = subprocess.run(command, cwd=tree, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if result.returncode:
        sys.exit(f"{result.stdout[-4000:]}\n{command[0]} failed: nothing uploaded.")
    return result.stdout.strip()


def build_report(tree: str, root: str, version: str) -> bytes:
    dol = os.path.join("orig", version, "sys", "main.dol")
    if not os.path.exists(os.path.join(root, dol)):
        sys.exit(f"{dol} is missing.")
    os.makedirs(os.path.dirname(os.path.join(tree, dol)), exist_ok=True)
    os.symlink(os.path.join(root, dol), os.path.join(tree, dol))

    report = os.path.join("build", version, "report.json")
    run(tree, sys.executable, "configure.py", *configure_args(root))
    # The first run splits the DOL and rewrites build.ninja; "ok" checks main.dol's hash.
    run(tree, "ninja", "--quiet", os.path.join("build", version, "ok"), report)
    with open(os.path.join(tree, report), "rb") as f:
        return f.read()


def main() -> int:
    parser = argparse.ArgumentParser(description="Upload the progress report to ByteMatch.")
    parser.add_argument("--version", default="G4SE01", help="game version (default: %(default)s)")
    parser.add_argument("--commit", default="refs/heads/main", help="full hash of a published commit (default: the tip of main)")
    parser.add_argument("--root", default=root_dir, help="configured project folder with the DOL (default: this one)")
    parser.add_argument("--repo", default=REPO, help="repository to build, only with --dry-run (default: %(default)s)")
    parser.add_argument("--dry-run", action="store_true", help="build and check, but don't upload")
    args = parser.parse_args()

    if args.repo != REPO and not args.dry_run:
        parser.error("--repo needs --dry-run: only published commits are uploaded")
    token = read_token()
    if not token and not args.dry_run:
        sys.exit(f"No upload token: set BYTEMATCH_TOKEN or save it in {TOKEN_FILE}.")

    with tempfile.TemporaryDirectory(prefix="bytematch-") as tree:
        run(tree, "git", "init", "--quiet")
        run(tree, "git", "fetch", "--quiet", "--depth=1", args.repo, args.commit)
        run(tree, "git", "checkout", "--quiet", "--detach", "FETCH_HEAD")
        commit, timestamp, message = run(tree, "git", "log", "-1", "--format=%H%n%cI%n%s").split("\n", 2)
        data = build_report(tree, os.path.abspath(args.root), args.version)
    measures = json.loads(data).get("measures", {})

    query = urllib.parse.urlencode(
        {"version": args.version, "commit": commit, "commit_message": message, "commit_timestamp": timestamp}
    )
    url = f"{SITE}/api/v1/projects/{PROJECT}/reports?{query}"
    print(
        f"{commit[:9]} {args.version}: code {measures.get('matched_code_percent', 0):.2f}%, "
        f"data {measures.get('matched_data_percent', 0):.2f}% matched"
    )
    if args.dry_run:
        print(f"Dry run, not uploading to {url.split('?')[0]}")
        return 0

    request = urllib.request.Request(
        url,
        data=gzip.compress(data),
        method="POST",
        headers={
            "Authorization": f"Bearer {token}",
            "Content-Type": "application/json",
            "Content-Encoding": "gzip",
            # The site refuses Python's default "Python-urllib" client name (HTTP 403, error 1010).
            "User-Agent": "upload-report/1.0",
        },
    )
    try:
        with urllib.request.urlopen(request, timeout=300) as response:
            print(response.read().decode())
    except urllib.error.HTTPError as e:
        sys.exit(f"Upload failed: HTTP {e.code}: {e.read().decode(errors='replace')}")
    except urllib.error.URLError as e:
        sys.exit(f"Upload failed: {e.reason}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

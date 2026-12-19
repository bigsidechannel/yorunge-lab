#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
repo=bigsidechannel/yorunge-lab
git status --short --branch
git log -4 --oneline
cat docs/DURUM.md docs/BEKLEYEN.md
printf '\nGitHub üzerindeki açık işler\n'
if ! command -v gh >/dev/null || ! gh issue list --repo "$repo" --state open --limit 100 --json number,title,labels --jq '.[] | "#\(.number) [\(.labels | map(.name) | join(", "))] \(.title)"'; then
  printf 'Canlı liste alınamadı. https://github.com/%s/issues\n' "$repo" >&2
fi

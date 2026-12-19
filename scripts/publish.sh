#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
repo=bigsidechannel/yorunge-lab
[[ $(git remote get-url --push origin) == "https://github.com/$repo.git" ]] || { echo "origin adresi beklenenden farklı."; exit 1; }
gh api user --jq .login
if ! gh repo view "$repo" --json name >/dev/null 2>&1; then
  gh repo create "$repo" --private --description "Yörünge Lab | Paraboller, geometri ve veri analizi üzerine 11. sınıf matematik oyunu (C23, SDL3, Vulkan)"
fi
[[ $(gh repo view "$repo" --json visibility --jq .visibility) == PRIVATE ]] || { echo "Depo özel değil. Gönderim durdu."; exit 1; }
git -c credential.helper= -c 'credential.helper=!gh auth git-credential' push -u origin main

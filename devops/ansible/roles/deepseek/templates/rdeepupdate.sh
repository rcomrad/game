#!/usr/bin/bash
set -exu

cd {{ harness_dir | quote }}

restart=false
if systemctl is-active --quiet deepseek.service; then
    sudo systemctl stop deepseek.service
    restart=true
fi

git fetch --depth=1 origin HEAD
git reset --hard FETCH_HEAD

if [[ -x node_modules/.bin/tsx ]]; then
    pnpm clean
fi

pnpm install --frozen-lockfile
pnpm run build

if "$restart"; then
    sudo systemctl start deepseek.service
fi

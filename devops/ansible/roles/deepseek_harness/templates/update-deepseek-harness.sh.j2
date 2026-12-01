#!/usr/bin/env bash
set -euo pipefail

export PATH={{ node_bin | quote }}:"$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin"
export XDG_RUNTIME_DIR="${XDG_RUNTIME_DIR:-/run/user/$(id -u)}"
export DBUS_SESSION_BUS_ADDRESS="${DBUS_SESSION_BUS_ADDRESS:-unix:path=$XDG_RUNTIME_DIR/bus}"

repo={{ harness_dir | quote }}
service=deepseek-harness.service

# Prevent simultaneous manual and Ansible updates.
exec 9>"$XDG_RUNTIME_DIR/$service.update.lock"
flock -n 9

systemctl --user daemon-reload
systemctl --user stop "$service"

if [[ ! -d "$repo/.git" ]]; then
    git clone --depth 1 https://github.com/deepseek-ai/deepseek-harness.git "$repo"
else
    git -C "$repo" pull --ff-only
fi

cd "$repo"
if [[ -x node_modules/.bin/tsx ]]; then
    pnpm clean
fi
pnpm install --frozen-lockfile
pnpm run build

systemctl --user enable --now "$service"

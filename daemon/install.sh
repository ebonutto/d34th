#!/bin/bash

set -eu

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
D34TH_DIR="$(dirname "$SCRIPT_DIR")"
D34TH_BIN="$D34TH_DIR/d34th"

SERVICE_DIR="$HOME/.config/systemd/user"
SERVICE_FILE="$SERVICE_DIR/d34th.service"

# Make sure the binary exists and is executable before creating the service
if [ ! -x "$D34TH_BIN" ]; then
	echo "Error: $D34TH_BIN not found or not executable" >&2
	exit 1
fi

mkdir -p "$SERVICE_DIR"

# Generate the systemd user unit
cat > "$SERVICE_FILE" <<EOF
[Unit]
Description=d34th

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=$D34TH_BIN

[Install]
WantedBy=default.target
EOF

systemctl --user daemon-reload
systemctl --user enable d34th.service

# Confirm the service is enabled (it will start on next user session start)
if systemctl --user is-enabled --quiet d34th.service; then
	echo "d34th.service installed, will start on next session start"
else
	echo "Failed: check systemctl --user status d34th.service" >&2
	exit 1
fi

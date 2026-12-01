#!/bin/bash

set -eu

SERVICE_DIR="$HOME/.config/systemd/user"
SERVICE_FILE="$SERVICE_DIR/d34th.service"

# Only try to stop/disable if the unit is actually known to systemd
if systemctl --user list-unit-files d34th.service &>/dev/null; then
	systemctl --user disable --now d34th.service 2>/dev/null || true
fi

# Remove the unit file itself
if [ -f "$SERVICE_FILE" ]; then
	rm "$SERVICE_FILE"
fi

systemctl --user daemon-reload
systemctl --user reset-failed

# Confirm the unit is fully gone
if ! systemctl --user list-unit-files d34th.service &>/dev/null; then
	echo "d34th.service uninstalled"
else
	echo "Failed: d34th.service still present" >&2
	exit 1
fi

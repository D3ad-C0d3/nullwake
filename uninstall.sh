#!/bin/bash

sudo systemctl disable --now systemd-wpdev.service

sudo pacman -Rns systemd-wpdev

sudo systemctl daemon-reload
sudo systemctl reset-failed systemd-wpdev.service 2>/dev/null
pacman -Qs systemd-wpdev
which systemd-wpdev
ls /usr/lib/systemd/system/systemd-wpdev.service
systemctl status systemd-wpdev.service
sudo find /etc/systemd /usr/lib/systemd -name '*wpdev*'
pgrep -a systemd-wpdev

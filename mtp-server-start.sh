#!/bin/sh
# Unique-path launcher for S98usbdevice's BusyBox start-stop-daemon.
# Using /bin/bash as --startas fails whenever any bash process is already
# running ("/bin/bash is already running").  This path is never a running
# process, and execs the MTP wrapper which in turn starts the real mtp-server.
exec /userdisk/mtp_fix/mtp-server-wrapper > /tmp/mtp.log 2>&1

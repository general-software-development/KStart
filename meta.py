#!/usr/bin/env python3
import sys
import os
import shutil
import subprocess

if sys.argv[1] == "menuconfig":
    if shutil.which("ccmake"):
        subprocess.run(["ccmake", "-S", ".", "-B", "build"])
    else:
        print("Install ccmake. On Debian, this can be done with sudo apt install cmake-curses-gui", file=sys.stderr)
        sys.exit(1)

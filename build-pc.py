#!/usr/bin/env python3
import os
import shutil
import sys
from pathlib import Path

os.makedirs("build-pc", exist_ok=True)

FILES = [
	'main.c',
	'util.c',
	'pc_loader.c',
	'yiploader.c',
	'linear_allocator.c'
]

assert(os.system(f'clang -m32 -o build-pc/yiploader {" ".join([f"jni/yip/" + f for f in FILES])}') == 0)

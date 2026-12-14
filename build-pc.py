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

os.system(f'clang -rdynamic -m32 -g -o build-pc/yiploader {" ".join([f"jni/yip/" + f for f in FILES])}')

CSM_FILES = [
	'main.c',
	'shims.c',
	'asset_manager.c',
	'hooks.c',
	'ctype.c',
	'window.c',
	'vendor/gles2.c'
]

os.system(f'clang -fpic -shared -m32 -g -Ijni/yip -o build-pc/libcompat.so {" ".join([f"csm/" + f for f in CSM_FILES])} -Lpc-static-libraries -lm -ldl -lpthread -lglfw3 -latomic')

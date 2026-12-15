#!/usr/bin/env python3
import os
import shutil
import sys
from pathlib import Path

WINDOWS = True
CSM = False

YIPLOADER_BASE_NAME = "YipLoader"

os.makedirs("build-pc", exist_ok=True)

FILES = [
	'main.c',
	'util.c',
	'pc_loader.c',
	'yiploader.c',
	'linear_allocator.c',
	'module.c'
]

print("\n### LINUX LOADER ###\n")
os.system(f'clang -rdynamic -m32 -g -Wall -Wpedantic -o build-pc/{YIPLOADER_BASE_NAME}32 {" ".join([f"jni/yip/" + f for f in FILES])}')

if WINDOWS:
	print("\n### WINDOWS LOADER ###\n")
	os.system(f'i686-w64-mingw32-gcc -m32 -g -DLEAF_INCLUDE_ELF_HEADER -o build-pc/{YIPLOADER_BASE_NAME}32.exe {" ".join([f"jni/yip/" + f for f in FILES])}')

CSM_FILES = [
	'main.c',
	'shims.c',
	'asset_manager.c',
	'hooks.c',
	'ctype.c',
	'window.c',
	'vendor/gles2.c'
]

if CSM:
	print("\n### LINUX CSM ###\n")
	
	os.system(f'clang -fpic -shared -m32 -g -Ijni/yip -o build-pc/libcompat.so {" ".join([f"csm/" + f for f in CSM_FILES])} -Lpc-static-libraries -lm -ldl -lpthread -lglfw3 -latomic')

#!/usr/bin/env python3
import os
import shutil
import sys
import traceback
from pathlib import Path

LINUX = True
WINDOWS = True

LOADER = True
CSM = True

YIPLOADER_BASE_NAME = "YipLoader"

os.makedirs("build-pc", exist_ok=True)

FILES = [
	'main.c',
	'util.c',
	'pc_loader.c',
	'yiploader.c',
	'linear_allocator.c',
	'module.c',
	'mods.c',
	'args.c',
]

def build_windows_resources():
	rel = Path('RELEASE').read_text().strip()
	info = Path('jni/yip/pc/info.rctemplate').read_text()
	
	version = ','.join(rel.split('.') + ['0'])
	
	Path('obj/info.rc').write_text(info.replace("<VERSION>", version).replace("<VERSION-RAW>", rel))
	
	os.system(f"i686-w64-mingw32-windres -O coff obj/info.rc obj/info.res")
	os.system(f"i686-w64-mingw32-windres -O coff jni/yip/pc/icon.rc obj/icon.res")

try:
	build_windows_resources()
except:
	traceback.print_exc()
	sys.exit()

failed = 0

#-Wl,-z,stack-size=1048576
#-Wl,--stack,16777216
# clang -mstackrealign
# -mstack-alignment=16

GCC_STACK = "-mpreferred-stack-boundary=4 -mincoming-stack-boundary=2 -Xlinker --stack -Xlinker 0x100000,0x100000"

if LOADER:
	if LINUX:
		print("\n### LINUX LOADER ###\n")
		if os.system(f'clang -rdynamic -m32 -g -Wall -Wpedantic -o build-pc/{YIPLOADER_BASE_NAME}32 {" ".join([f"jni/yip/" + f for f in FILES])}'):
			failed += 1
	
	if WINDOWS:
		RES = set()
		
		for f in os.listdir('obj'):
			if f.endswith('.res'):
				RES.add(f)
		
		print("\n### WINDOWS LOADER ###\n")
		if os.system(f'i686-w64-mingw32-gcc {GCC_STACK} -m32 -mwindows -g -DLEAF_INCLUDE_ELF_HEADER -o build-pc/{YIPLOADER_BASE_NAME}32.exe {" ".join([f"jni/yip/" + f for f in FILES])} {" ".join([f"obj/" + f for f in RES])}'):
			failed += 1

CSM_FILES = [
	'util.c',
	'main.c',
	'shims.c',
	'asset_manager.c',
	'hooks.c',
	'ctype.c',
	'window.c',
	'module.c',
	'config.c',
	'keymap.c',
	'vendor/gles2.c',
	'setjmp-x86.S'
]

if CSM:
	if LINUX:
		print("\n### LINUX CSM ###\n")
		if os.system(f'clang -fpic -shared -mstack-alignment=16 -m32 -g -Ijni/yip -Ipc-static-libraries/include -o build-pc/libCompat32.so {" ".join([f"csm/" + f for f in CSM_FILES])} -Lpc-static-libraries -lm -ldl -lpthread -lglfw3 -latomic'):
			failed += 1
	
	if WINDOWS:
		print("\n### WINDOWS CSM ###\n")
		if os.system(f'i686-w64-mingw32-gcc -fpic -shared {GCC_STACK} -m32 -g -Ijni/yip -Ipc-static-libraries/include -o build-pc/Compat32.dll {" ".join([f"csm/" + f for f in CSM_FILES])} -Lpc-static-libraries -lpthread -lglfw3win32 -lgdi32 -lopengl32'):
			failed += 1

if failed:
	print(f"{failed} builds failed")

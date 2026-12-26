#!/usr/bin/env python3
import os
import shutil
import sys
import traceback
from pathlib import Path
from argparse import ArgumentParser
from zipfile import ZipFile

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
	'debug.c',
]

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
	'setjmp-x86.S',
]

#-Wl,-z,stack-size=1048576
#-Wl,--stack,16777216
# clang -mstackrealign
# -mstack-alignment=16

def build_windows_resources():
	rel = Path('RELEASE').read_text().strip()
	info = Path('jni/yip/pc/info.rctemplate').read_text()
	
	version = ','.join(rel.split('.') + ['0'])
	
	Path('obj/info.rc').write_text(info.replace("<VERSION>", version).replace("<VERSION-RAW>", rel))
	
	os.system(f"i686-w64-mingw32-windres -O coff obj/info.rc obj/info.res")
	os.system(f"i686-w64-mingw32-windres -O coff jni/yip/pc/icon.rc obj/icon.res")

def build(components=None):
	GCC_STACK = "-mpreferred-stack-boundary=4 -mincoming-stack-boundary=2 -Xlinker --stack -Xlinker 0x100000,0x100000"
	failed = 0
	
	def should_build(name): return (not components) or (name in components)
	
	if should_build("linux-loader-x86"):
		print("\n### LINUX LOADER ###\n")
		if os.system(f'clang -m32 -g -Wall -Wpedantic -o build-pc/{YIPLOADER_BASE_NAME}32 {" ".join([f"jni/yip/" + f for f in FILES])}'):
			failed += 1
	
	if should_build("win32-loader-x86"):
		try:
			build_windows_resources()
		except:
			traceback.print_exc()
			sys.exit()
		
		RES = set()
		
		for f in os.listdir('obj'):
			if f.endswith('.res'):
				RES.add(f)
		
		print("\n### WINDOWS LOADER ###\n")
		if os.system(f'i686-w64-mingw32-gcc {GCC_STACK} -m32 -mwindows -g -DLEAF_INCLUDE_ELF_HEADER -o build-pc/{YIPLOADER_BASE_NAME}32.exe {" ".join([f"jni/yip/" + f for f in FILES])} {" ".join([f"obj/" + f for f in RES])}'):
			failed += 1
	
	if should_build("linux-csm-x86"):
		print("\n### LINUX CSM ###\n")
		if os.system(f'clang -fpic -shared -mstack-alignment=16 -m32 -g -Ijni/yip -Ipc-static-libraries/include -o build-pc/libCompat32.so {" ".join([f"csm/" + f for f in CSM_FILES])} -Lpc-static-libraries -lm -ldl -lpthread -lglfw3 -latomic'):
			failed += 1
	
	if should_build("win32-csm-x86"):
		print("\n### WINDOWS CSM ###\n")
		if os.system(f'i686-w64-mingw32-gcc -fpic -shared {GCC_STACK} -m32 -g -Ijni/yip -Ipc-static-libraries/include -o build-pc/Compat32.dll {" ".join([f"csm/" + f for f in CSM_FILES])} -Lpc-static-libraries -lpthread -lglfw3win32 -lgdi32 -lopengl32'):
			failed += 1
	
	if failed:
		print(f"{failed} builds failed")

def package():
	release = Path("RELEASE").read_text().strip()
	
	with ZipFile(f'YipLoader-PC-{release}.zip', 'w') as z:
		for filename in os.listdir('build-pc'):
			z.write(f'build-pc/{filename}', f'YipLoader/{filename}')
		
		z.write('docs/third_party_licenses.rst', 'YipLoader/LICENSES.txt')

if __name__ == "__main__":
	args = ArgumentParser(description="Build the PC version of YipLoader")
	args.add_argument("-c", "--component", required=False, nargs='*')
	args.add_argument("-p", "--package", action="store_true")
	args.add_argument("-n", "--no-build", action="store_true")
	args = args.parse_args()
	
	if not args.no_build:
		build(args.component)
	
	if args.package:
		package()

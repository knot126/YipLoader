#!/usr/bin/env python3
import os
import re
from pathlib import Path
from sys import argv

# DECL_REGEX = r"^.*?FUNC\s+\([^;]*?\)[^;]*;"

COMMENT_REGEX = re.compile(r"/\*.*?\*/", flags=re.DOTALL)
DECL_REGEX = r"^[\w\d\s*(),]+\W+FUNC\s*\([^;]*?\)[^;]*;"

def parse_imports_txt(filename="imports.txt"):
	needed = set()
	
	with open(filename, 'r') as f:
		for line in f:
			needed.add(line.strip())
	
	return needed

def extract_decls(filename, needed):
	header = Path(filename).read_text()
	header = COMMENT_REGEX.sub('', header)
	
	for sym in needed.copy():
		if sym in header:
			m = re.search(DECL_REGEX.replace("FUNC", sym), header, flags=re.MULTILINE)
			if m:
				print(pp(m[0]) + "\n// --------\n")
				needed.remove(sym)

def pp(s):
	s = s.replace('GL_APICALL', '')
	s = s.replace('GL_APIENTRY', '')
	s = s.replace('__BEGIN_DECLS', '')
	s = s.replace('extern', '')
	s = s.replace('__socketcall', '')
	s = s.replace('EGLAPIENTRY', '')
	s = s.replace('EGLAPI', '')
	s = s.replace('__NDK_FPABI__', '')
	s = s.replace('__restrict', '')
	s = s.replace('__purefunc', '')
	s = s.replace('__LIBC_ABI_PUBLIC__', '')
	s = s.replace('__pure2', '')
	s = s.replace('__NDK_FPABI_MATH__', '')
	s = s.replace('__noreturn', '')
	s = s.replace('__dead', '')
	s = s.replace('__mallocfunc', '')
	s = s.replace('__wur', '')
	s = s.replace('\n', '')
	s = s.replace('__warnattr("tmpnam possibly used unsafely', '')
	s = re.sub(r'\s+', ' ', s)
	s = re.sub(r'#if.*#endif', '', s)
	s = re.sub(r'__[a-z]+like\(.*\)', '', s)
	s = re.sub(r'__nonnull\(\(.*\)\)', '', s)
	s = re.sub(r'__attribute__\s*\(\(.*\)\)', '', s)
	s = s.strip()
	
	m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*\((.*)\)", s)
	name = m[1]
	args = m[2].split(',')
	callargs = ""
	
	should_return = (s[:m.start()].strip() != "void")
	
	if m[2].strip() != "" and m[2].strip() != "void":
		has_arg_names = True
		
		for arg in args:
			if len(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", arg.replace("const", "").replace("struct", ""))) < 2:
				has_arg_names = False
				break
		
		if not has_arg_names:
			for i in range(len(args)):
				args[i] += f" param{i}"
			callargs = ", ".join([f"param{i}" for i in range(len(args))])
			s = s.replace(f'({m[2]})', '(' + (', '.join(args)) + ')')
		else:
			callargs = ", ".join([re.findall(r"[A-Za-z_][A-Za-z0-9_]*", arg)[-1] for arg in args])
	
	s = re.sub(f'{name}\\s*\\(', f'PREFIX({name})(', s)
	
	s = "ANDROID_ABI " + s[:-1] + f" {{\n\t{'return ' if should_return else ''}{name}({callargs});\n}}"
	
	return s

def main():
	needed = parse_imports_txt()
	needed_count_start = len(needed)
	
	for dirpath, dirnames, filenames in os.walk(argv[1]):
		for filename in filenames:
			full_name = os.path.join(dirpath, filename)
			# print(full_name)
			extract_decls(full_name, needed)
	
	print(f"// Still needed: {needed} ({len(needed)} of {needed_count_start})")

if __name__ == "__main__":
	main()

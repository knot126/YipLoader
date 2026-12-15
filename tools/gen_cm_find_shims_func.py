#!/usr/bin/env python3
import os
import re
from pathlib import Path
from sys import argv

def parse_imports_txt(filename="imports.txt"):
	needed = list()
	
	with open(filename, 'r') as f:
		for line in f:
			needed.append(line.strip())
	
	return needed

def gen(symbols):
	print("void *cm_find_shim(const char *name) {")
	
	for i in range(len(symbols)):
		first = (i == 0)
		name = symbols[i]
		
		print(f"""\t{'' if first else 'else '}if (!strcmp(name, "{name}")) {{
		return &cm_shim_{name};
	}}""")
	
	print("\n\treturn NULL;\n}")

def main():
	gen(parse_imports_txt())

if __name__ == "__main__":
	main()

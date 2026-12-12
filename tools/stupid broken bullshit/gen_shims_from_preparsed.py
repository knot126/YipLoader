#!/usr/bin/env python3
import os
import pycparser
import re
from pycparser.c_ast import NodeVisitor, Decl, PtrDecl, FuncDecl, EllipsisParam
from pycparser.c_generator import CGenerator
from sys import argv
from pathlib import Path

OUTPUT = open("shims.c", 'w')

def printcall(node):
	for arg in node.type.args:
		if type(arg) == EllipsisParam:
			OUTPUT.write("	// WARNING: Call has ellipsis, not automatically generating stub!\n")
			return
	
	arg_names = [arg.name for arg in node.type.args if hasattr(arg, "name")]
	args = ', '.join(arg_names) if arg_names and arg_names[0] != None else ''
	
	have_ret = node.type.type.type.names[0] != 'void' if type(node.type.type) != PtrDecl else True
	
	OUTPUT.write(f"\t{'return ' if have_ret else ''}{node.name}({args});\n")

class FunctionVisitor(NodeVisitor):
	def visit_Decl(self, node):
		global SUCCESSES
		
		if type(node.type) == FuncDecl:
			base_name = node.name
			
			if base_name not in NEEDED:
				return
			
			node.storage = []
			if type(node.type.type) == PtrDecl:
				node.type.type.type.declname = "cm_shim_" + node.type.type.type.declname
			else:
				node.type.type.declname = "cm_shim_" + node.type.type.declname
			OUTPUT.write("ANDROID_ABI " + CGenerator().visit(node) + "{\n")
			
			printcall(node)
			OUTPUT.write("}\n\n")
			
			SUCCESSES += 1
			NEEDED.remove(base_name)

def parse_header(filename):
	ast = pycparser.parse_file(
		filename,
		use_cpp=True,
		cpp_args=['-E', '-I/home/knot/Development/Hack/fake_libc_include']
	)
	
	FunctionVisitor().visit(ast)

def main():
	parse_header(argv[1])
	
	OUTPUT.close()

if __name__ == "__main__":
	main()
